#include <cstdio>
#include <cmath>
#include "DxLib.h"
#include "Config.h"
#include "Screens.h"
#include "Game.h"
#include "Buttons.h"
#include "UI.h"
#include "Input.h"
#include "Stage.h"
#include "Effects.h"
#include "CatBall.h"

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
bool  Screens::s_exitConfirmOpen = false;
float Screens::s_menuTime = 0.0f;
float Screens::s_goTimer = 0.0f;

// ============================================================
// 内部定数・ヘルパー
// ============================================================
namespace {
    constexpr float S = Config::UI_SCALE;

    // ---- 描画用 ----
    constexpr float SHADOW_FADE_HEIGHT = 300.0f;   // この高さまで跳ぶと影が最小になる
    constexpr float SHADOW_MIN_SCALE = 0.4f;       // 影の最小倍率
    constexpr float SHADOW_DEPTH_RATIO = 0.8f;     // 影の奥行き方向の比率
    constexpr int   SHADOW_DIV = 24;               // 影の楕円の分割数
    constexpr int   SHADOW_ALPHA = 140;            // 影の濃さ
    constexpr float MENU_RUN_SPEED = 300.0f;       // メニュー背景でカメラが進む速さ（/秒）

    // ---- ミス演出 ----
    constexpr float DEATH_SHAKE = 28.0f;
    constexpr float DEATH_GLITCH = 0.7f;

    // メニュー背景用の空の罠リスト
    const std::vector<Trap> kNoTraps;

    // ---- キーボード / パッドによるメニュー操作 ----
    // 各画面ごとのフォーカス位置（-1 = フォーカスなし＝マウス操作中）
    int s_menuFocus = -1;
    int s_exitFocus = -1;
    int s_levelFocus = -1;
    int s_pauseFocus = -1;
    int s_clearFocus = -1;
    int s_overFocus = -1;

    // list の中でフォーカスを移動し、各ボタンの focused を設定する。
    // columns: 1 行に並ぶボタン数（上下キーはこの数だけ、左右キーは 1 つ移動する）
    // 無効（ロック中）のボタンは飛ばす。マウスを動かすとフォーカスは解除される。
    void NavigateFocus(Button* const list[], int count, int& focus, int columns)
    {
        static int s_prevMouseX = -1;
        static int s_prevMouseY = -1;
        int mx = 0, my = 0;
        GetMousePoint(&mx, &my);
        if (mx != s_prevMouseX || my != s_prevMouseY)
        {
            focus = -1;
        }
        s_prevMouseX = mx;
        s_prevMouseY = my;

        if (focus >= count) focus = -1;

        int step = 0;
        if (Input::MenuDown())       step = columns;
        else if (Input::MenuUp())    step = -columns;
        else if (Input::MenuRight()) step = 1;
        else if (Input::MenuLeft())  step = -1;

        const int before = focus;
        if (step != 0)
        {
            if (focus < 0)
            {
                // 最初の操作では先頭の有効なボタンを選ぶ
                for (int i = 0; i < count; i++)
                {
                    if (list[i]->enabled) { focus = i; break; }
                }
            }
            else
            {
                int next = focus + step;
                while (next >= 0 && next < count && !list[next]->enabled) next += step;
                if (next >= 0 && next < count) focus = next;
            }
        }
        if (focus != before && focus >= 0)
        {
            Game::soundManager.PlaySe(SE_SELECT);
        }

        for (int i = 0; i < count; i++)
        {
            list[i]->focused = (i == focus);
        }
    }

    // ボタンが押されたら決定音を鳴らして true を返す
    bool Pressed(const Button& b)
    {
        if (b.clicked)
        {
            Game::soundManager.PlaySe(SE_CONFIRM);
            return true;
        }
        return false;
    }

    // 床（Y=0）の上に半透明の黒い楕円を描く
    void DrawGroundShadow(float x, float radiusX, float radiusZ)
    {
        const float TWO_PI = 6.28318530718f;
        const float y = 1.5f; // 床より少しだけ上（床と重なってちらつかないように）
        const VECTOR center = VGet(x, y, 0.0f);
        const unsigned int black = GetColor(0, 0, 0);

        SetWriteZBuffer3D(FALSE);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, SHADOW_ALPHA);
        for (int i = 0; i < SHADOW_DIV; i++)
        {
            const float a0 = TWO_PI * i / SHADOW_DIV;
            const float a1 = TWO_PI * (i + 1) / SHADOW_DIV;
            DrawTriangle3D(
                center,
                VGet(x + cosf(a0) * radiusX, y, sinf(a0) * radiusZ),
                VGet(x + cosf(a1) * radiusX, y, sinf(a1) * radiusZ),
                black, TRUE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        SetWriteZBuffer3D(TRUE);
    }

    // ミスの原因の文章とヒント
    const char* DeathCauseText(Game::DeathCause cause)
    {
        switch (cause)
        {
        case Game::DEATH_PENDULUM: return "STRUCK BY PENDULUM";
        case Game::DEATH_LASER:    return "SLICED BY LASER GATE";
        case Game::DEATH_SWEEPER:  return "SWEPT OFF THE TRACK";
        case Game::DEATH_FALL:     return "FELL INTO THE VOID";
        default:                   return "SIGNAL LOST";
        }
    }

    const char* DeathTipText(Game::DeathCause cause)
    {
        switch (cause)
        {
        case Game::DEATH_PENDULUM: return "TIP: 振り子が横に振れた瞬間を狙おう。Z で時間を遅くできる";
        case Game::DEATH_LASER:    return "TIP: ビームが高い時は下をくぐれる。低い時はジャンプで越えよう";
        case Game::DEATH_SWEEPER:  return "TIP: 黄色いバーは跳び越えられる。ボタンを長押しで高く跳ぶ";
        case Game::DEATH_FALL:     return "TIP: 赤いラインの手前でジャンプ。長押しで遠くまで跳べる";
        default:                   return "TIP: R キーですぐにやり直せる";
        }
    }

    // 操作説明（ポーズ画面・タイトル画面）
    const char* const HELP_TEXT =
        "JUMP: SPACE / W / ↑ / 左クリック / A     SLOW: Z / 右クリック / B     RETRY: R     PAUSE: ESC";
}

// ============================================================
//  共通：動く街の背景（タイトル・レベル選択）
// ============================================================
void Screens::DrawMenuBackground(void)
{
    const float focusX = s_menuTime * MENU_RUN_SPEED;

    Stage::DrawSky();
    Stage::SetupCamera(focusX, 0.0f, VGet(0.0f, 0.0f, 0.0f));
    Stage::BeginWorld();
    Stage::DrawSolid(focusX, s_menuTime, kNoTraps);
    Effects::BeginGlow();
    Stage::DrawGlow(focusX, s_menuTime, kNoTraps);
    Effects::EndGlow();
    Stage::EndWorld();

    // 文字を読みやすくするため、少し暗くする
    UI::DrawOverlay(MENU_BG_DARKEN);
}

// ============================================================
//  タイトル画面右下の猫（ショーケース）
//  ・街から遠く離れた場所に猫のボールを置き、専用のカメラで映す
//  ・SetCameraScreenCenter で、映る位置を画面の右下にずらす
//  ・ボールはその場で転がり（中の猫は走っているように弾む）、
//    カメラはゆっくり左右に回り込む
// ============================================================
void Screens::DrawTitleCat(void)
{
    const float r = Game::PLAYER_RADIUS;
    const VECTOR center = VGet(TITLE_CAT_WORLD_X, r, 0.0f);
    const float t = static_cast<float>(GetNowCount()) / 1000.0f;

    // ---- 専用カメラ（猫は -X を向いているので、-X 側から少し斜めに映す） ----
    const float yaw = sinf(t * 0.5f) * TITLE_CAT_SWAY;
    const VECTOR camPos = VAdd(center, VGet(-cosf(yaw) * TITLE_CAT_CAM_DIST, TITLE_CAT_CAM_HEIGHT,
        sinf(yaw) * TITLE_CAT_CAM_DIST));
    SetCameraNearFar(10.0f, 3000.0f);
    SetupCamera_Perspective(TITLE_CAT_FOV * DX_PI_F / 180.0f);
    SetCameraScreenCenter(TITLE_CAT_SCREEN_X, TITLE_CAT_SCREEN_Y);
    SetCameraPositionAndTarget_UpVecY(camPos, center);

    // ---- 3D 描画の準備（メニューの UI の上に重ねるので Z バッファを消す） ----
    ClearDrawScreenZBuffer();
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);
    SetFogEnable(FALSE);
    Effects::SetGlowFade(1.0e9f, 2.0e9f); // 遠くを薄くする処理を無効にする

    CatBall::Pose pose;
    pose.center = center;
    pose.radius = r;
    pose.roll = t * TITLE_CAT_ROLL_SPEED;
    pose.time = t;
    pose.vy = 0.0f;
    pose.grounded = true;

    // 猫
    CatBall::DrawCat(pose);

    // 足元のネオンの台座（回るシアンの光の輪 + マゼンタの光だまり）
    Effects::BeginGlow();
    Effects::Glow(VGet(center.x, 2.0f, 0.0f), r * 2.4f, 255, 43, 214, 70);
    for (int i = 0; i < 18; i++)
    {
        const float a = t * 0.8f + i * (6.2831853f / 18.0f);
        Effects::Glow(VGet(center.x + cosf(a) * r * 0.95f, 2.0f, sinf(a) * r * 0.95f), r * 0.22f, 0, 229, 255, 150);
    }
    Effects::EndGlow();

    // ガラス球
    CatBall::DrawGlass(pose);

    // ---- 後片付け（ほかの画面のカメラに影響しないように戻す） ----
    SetCameraScreenCenter(Config::SCREEN_W * 0.5f, Config::SCREEN_H * 0.5f);
    SetUseZBuffer3D(FALSE);
}

// ============================================================
//  メインメニュー
// ============================================================
void Screens::UpdateMainMenu(void)
{
    s_menuTime += FRAME_TIME;
    Game::soundManager.PlayBgm(Game::bgmMenuHandle);
    Game::soundManager.SetBgmPitch(Game::NORMAL_BGM_PITCH);

    if (s_exitConfirmOpen)
    {
        Button* const dialog[] = { &Buttons::btnExitConfirm, &Buttons::btnExitCancel };
        NavigateFocus(dialog, 2, s_exitFocus, 2);

        UI::UpdateButton(Buttons::btnExitConfirm);
        UI::UpdateButton(Buttons::btnExitCancel);

        if (Pressed(Buttons::btnExitConfirm)) Game::quitGame = true;
        if (Pressed(Buttons::btnExitCancel))  s_exitConfirmOpen = false;
        if (Input::MenuCancel())              s_exitConfirmOpen = false;
        return;
    }

    Button* const menu[] = { &Buttons::btnStart, &Buttons::btnLevelSelect, &Buttons::btnSettings };
    NavigateFocus(menu, 3, s_menuFocus, 1);

    UI::UpdateButton(Buttons::btnStart);
    UI::UpdateButton(Buttons::btnLevelSelect);
    UI::UpdateButton(Buttons::btnSettings);

    if (Pressed(Buttons::btnStart))
    {
        // 「ゲーム開始」は、まだ★3 を取っていない最初の解放済みステージから
        int level = 0;
        for (int i = 0; i < Config::LEVEL_COUNT; i++)
        {
            if (Config::LEVEL_UNLOCKED[i]) level = i;
            if (Config::LEVEL_UNLOCKED[i] && Config::LEVEL_STARS[i] == 0) { level = i; break; }
        }
        StartLevel(level);
        return;
    }
    if (Pressed(Buttons::btnLevelSelect)) Game::gameState = STATE_LEVEL_SELECT;
    if (Pressed(Buttons::btnSettings))    s_exitConfirmOpen = true;
}

void Screens::DrawMainMenu(void)
{
    DrawMenuBackground();

    // タイトル
    UI::DrawGlitchTitle("直 境", MENU_TITLE_Y, MENU_TITLE_SIZE, s_menuTime);
    UI::DrawCenteredText("N E O N   R U N N E R", MENU_SUBTITLE_Y, Config::COL_MAGENTA(), MENU_SUBTITLE_SIZE);

    UI::DrawButton(Buttons::btnStart);
    UI::DrawButton(Buttons::btnLevelSelect);
    UI::DrawButton(Buttons::btnSettings);

    // 右下の猫
    DrawTitleCat();

    // バージョンと操作説明
    UI::DrawTextAt(MENU_VER_X, static_cast<int>(Config::SCREEN_H) - MENU_VER_Y_OFFSET,
        "SYS.VER 0.2.0 // NEON LINK ESTABLISHED", Config::COL_GRAY(), MENU_HINT_SIZE);
    UI::DrawCenteredText(HELP_TEXT, static_cast<int>(Config::SCREEN_H) - MENU_VER_Y_OFFSET * 2,
        Config::COL_GRAY(), MENU_HINT_SIZE);

    if (s_exitConfirmOpen)
    {
        UI::DrawOverlay(180);
        const int cx = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER);
        UI::DrawPanel(cx - DIALOG_PANEL_WIDTH, DIALOG_PANEL_Y1, cx + DIALOG_PANEL_WIDTH, DIALOG_PANEL_Y2,
            Config::COL_CYAN());
        UI::DrawCenteredGlowText("ゲームを終了しますか？", DIALOG_PANEL_Y1 + DIALOG_TEXT_Y_OFF,
            Config::COL_WHITE(), DIALOG_TEXT_SIZE);
        UI::DrawButton(Buttons::btnExitConfirm);
        UI::DrawButton(Buttons::btnExitCancel);
    }
}

// ============================================================
//  レベル選択
// ============================================================
void Screens::UpdateLevelSelect(void)
{
    s_menuTime += FRAME_TIME;

    if (Input::MenuCancel()) { Game::gameState = STATE_TITLE; return; }

    UI::UpdateButton(Buttons::btnBack);
    if (Pressed(Buttons::btnBack)) { Game::gameState = STATE_TITLE; return; }

    Button* levelList[Config::LEVEL_COUNT];
    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        Buttons::btnLevels[i].enabled = Config::LEVEL_UNLOCKED[i];
        levelList[i] = &Buttons::btnLevels[i];
    }
    NavigateFocus(levelList, Config::LEVEL_COUNT, s_levelFocus, Buttons::GRID_COLS);

    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        UI::UpdateButton(Buttons::btnLevels[i]);
        if (Buttons::btnLevels[i].enabled && Pressed(Buttons::btnLevels[i]))
        {
            StartLevel(i);
            return;
        }
    }
}

void Screens::DrawLevelSelect(void)
{
    DrawMenuBackground();

    // 上部のバー
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 200);
    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), LEVEL_TOP_BAR_H, Config::COL_PANEL(), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    DrawLine(0, LEVEL_TOP_BAR_H, static_cast<int>(Config::SCREEN_W), LEVEL_TOP_BAR_H, Config::COL_CYAN(), 2);

    UI::DrawBackArrow(LEVEL_BACK_ARROW_X, LEVEL_BACK_ARROW_Y, LEVEL_BACK_ARROW_R, Config::COL_CYAN());
    DrawBox(static_cast<int>(Buttons::btnBack.x), static_cast<int>(Buttons::btnBack.y),
        static_cast<int>(Buttons::btnBack.x + Buttons::btnBack.w), static_cast<int>(Buttons::btnBack.y + Buttons::btnBack.h),
        Buttons::btnBack.hovered ? Config::COL_WHITE() : Config::COL_CYAN(), FALSE);

    UI::DrawCenteredGlowText("SELECT  LEVEL", LEVEL_TITLE_Y, Config::COL_CYAN(), LEVEL_TITLE_SIZE);

    // 合計の★
    int totalStars = 0;
    for (int i = 0; i < Config::LEVEL_COUNT; i++) totalStars += Config::LEVEL_STARS[i];
    char buf[MAX_STRING_BUFFER];
    sprintf_s(buf, "★ %d / %d", totalStars, Config::LEVEL_COUNT * 3);
    const int starTextW = UI::GetTextWidth(buf, LEVEL_INFO_NAME_SIZE);
    UI::DrawTextAt(static_cast<int>(Config::SCREEN_W) - starTextW - LEVEL_BACK_ARROW_X, LEVEL_TITLE_Y + static_cast<int>(6 * S),
        buf, Config::COL_YELLOW(), LEVEL_INFO_NAME_SIZE);

    int selected = -1; // マウスが乗っている / フォーカス中のステージ
    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        const Button& b = Buttons::btnLevels[i];
        const int x1 = static_cast<int>(b.x), y1 = static_cast<int>(b.y);
        const int x2 = static_cast<int>(b.x + b.w), y2 = static_cast<int>(b.y + b.h);
        const int cx = (x1 + x2) / 2;

        const bool isHighlighted = b.hovered && b.enabled;
        if (isHighlighted) selected = i;

        unsigned int borderColor = b.enabled ? Config::COL_CYAN_DIM() : Config::COL_GRAY();
        unsigned int textColor = b.enabled ? GetColor(150, 160, 200) : Config::COL_GRAY();
        if (isHighlighted) { borderColor = Config::COL_WHITE(); textColor = Config::COL_WHITE(); }

        UI::DrawPanel(x1, y1, x2, y2, borderColor);
        if (isHighlighted)
        {
            SetDrawBlendMode(DX_BLENDMODE_ADD, 50);
            DrawBox(x1, y1, x2, y2, Config::COL_CYAN(), TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }

        sprintf_s(buf, "%02d", i + 1);
        UI::DrawCenteredGlowText(buf, y1 + LEVEL_TEXT_Y_OFF, textColor, LEVEL_TEXT_SIZE, cx);

        if (b.enabled)
        {
            const int starY = y2 - LEVEL_STAR_Y_OFF;
            for (int s = 0; s < 3; s++)
            {
                const int sx = cx - LEVEL_STAR_CENTER + s * LEVEL_STAR_SPACING;
                const bool filled = (s < Config::LEVEL_STARS[i]);
                const unsigned int c = filled ? Config::COL_YELLOW() : Config::COL_STAR_OFF();
                UI::DrawStar(sx, starY, LEVEL_STAR_RADIUS, LEVEL_STAR_SPIKES, c, filled);
            }
        }
        else
        {
            UI::DrawLock(cx, y2 - LEVEL_LOCK_Y_OFF, LEVEL_LOCK_RADIUS, Config::COL_GRAY());
        }
    }

    // 選択中のステージの情報（名前と★条件）
    const int cx = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER);
    UI::DrawPanel(cx - LEVEL_INFO_HALF_W, LEVEL_INFO_Y1, cx + LEVEL_INFO_HALF_W, LEVEL_INFO_Y2,
        selected >= 0 ? Config::COL_CYAN() : Config::COL_CYAN_DIM());
    const int pad = static_cast<int>(12 * S);
    if (selected >= 0)
    {
        const LevelData& lv = Config::LEVELS[selected];
        sprintf_s(buf, "LV.%02d  %s", selected + 1, lv.name);
        UI::DrawCenteredText(buf, LEVEL_INFO_Y1 + pad, Config::COL_WHITE(), LEVEL_INFO_NAME_SIZE);
        sprintf_s(buf, "★ CLEAR      ★ SLOW ≦ %.1fs      ★ JUMP ≦ %d", lv.parSlow, lv.parJumps);
        UI::DrawCenteredText(buf, LEVEL_INFO_Y1 + pad * 2 + LEVEL_INFO_NAME_SIZE, Config::COL_YELLOW(), LEVEL_INFO_TEXT_SIZE);
    }
    else
    {
        UI::DrawCenteredText("ステージを選んでください", LEVEL_INFO_Y1 + pad, Config::COL_GRAY(), LEVEL_INFO_NAME_SIZE);
        UI::DrawCenteredText("★ はクリア・減速を控える・ジャンプを控える の 3 つ",
            LEVEL_INFO_Y1 + pad * 2 + LEVEL_INFO_NAME_SIZE, Config::COL_GRAY(), LEVEL_INFO_TEXT_SIZE);
    }
}

// ============================================================
//  ゲーム開始・ミス・クリア
// ============================================================
void Screens::StartLevel(int index)
{
    Game::currentLevel = index;
    Game::LoadLevel(index);
    Game::gameState = STATE_PLAY;
    s_goTimer = 0.0f;
    Game::soundManager.PlaySe(SE_COUNT); // 「3」
}

void Screens::StartDeath(int cause)
{
    Game::deathCause = static_cast<Game::DeathCause>(cause);
    Game::deathTimer = Game::DEATH_DURATION;
    Game::soundManager.PlaySe(SE_DEATH);

    Effects::Shake(DEATH_SHAKE);
    Effects::Flash(255, 30, 90, 0.5f);
    Effects::Glitch(DEATH_GLITCH);

    const VECTOR pos = Game::player.GetPos3D();
    if (cause == Game::DEATH_FALL)
    {
        // 落下：そのまま落ちていくのを見せる
        Effects::Burst(pos, 20, 0, 200, 255, 5.0f, 40.0f, 0.5f, false);
    }
    else
    {
        // 罠に当たった：球が砕け散る
        Game::player.SetVisible(false);
        Effects::Burst(pos, 70, 255, 43, 214, 14.0f, 55.0f, 1.0f, true);
        Effects::Burst(pos, 50, 0, 229, 255, 10.0f, 45.0f, 0.8f, true);
        Effects::Burst(pos, 12, 255, 255, 255, 6.0f, 90.0f, 0.3f, false);
    }
}

void Screens::StartClear(void)
{
    const int level = Game::currentLevel;

    Game::finalTime = Game::levelTimer;
    Game::finalSlowUsed = Game::hud.GetSlowUsed();
    Game::finalJumps = Game::jumpCount;
    Game::finalStars = Game::CalcStars(level, Game::finalSlowUsed, Game::finalJumps);

    Game::newBest = Game::finalStars > Config::LEVEL_STARS[level];
    if (Game::newBest) Config::LEVEL_STARS[level] = Game::finalStars;
    if (level + 1 < Config::LEVEL_COUNT) Config::LEVEL_UNLOCKED[level + 1] = true;
    Game::SaveProgress();

    // 演出：ゲートに飛び込んで光が弾ける
    Game::soundManager.PlaySe(SE_CLEAR);
    Game::soundManager.SetBgmPitch(Game::NORMAL_BGM_PITCH);
    Effects::Flash(200, 240, 255, 0.8f);
    const VECTOR gate = VGet(Game::portal.GetX(), 140.0f, 0.0f);
    Effects::Burst(gate, 80, 0, 229, 255, 12.0f, 50.0f, 1.2f, false);
    Effects::Burst(gate, 60, 255, 43, 214, 9.0f, 45.0f, 1.0f, false);
    Game::player.SetVisible(false);

    Game::clearAnimTimer = 0.0f;
    Game::gameState = STATE_CLEAR;
}

// ============================================================
//  ゲーム中
// ============================================================
void Screens::UpdatePlaying(void)
{
    Game::soundManager.PlayBgm(Game::bgmGameHandle);

    // ---- ミス演出中 ----
    if (Game::deathTimer > 0.0f)
    {
        Game::deathTimer -= FRAME_TIME;
        if (Game::deathCause == Game::DEATH_FALL) Game::UpdateFallingBody();
        for (auto& t : Game::traps) t.Update(0.3f);
        Game::worldTime += FRAME_TIME * 0.3f;
        Effects::Update(1.0f);
        if (Game::deathTimer <= 0.0f)
        {
            Game::gameState = STATE_OVER;
        }
        return;
    }

    // ---- ポーズ・やり直し ----
    if (Input::PauseTriggered()) { Game::gameState = STATE_PAUSE; return; }
    UI::UpdateButton(Buttons::btnPauseTop);
    if (Pressed(Buttons::btnPauseTop)) { Game::gameState = STATE_PAUSE; return; }
    if (Input::RetryTriggered()) { StartLevel(Game::currentLevel); return; }

    // ---- カウントダウン ----
    if (Game::countdownTimer > 0.0f)
    {
        const int before = static_cast<int>(std::ceil(Game::countdownTimer));
        Game::countdownTimer -= FRAME_TIME;
        const int after = static_cast<int>(std::ceil(Game::countdownTimer));
        if (Game::countdownTimer <= 0.0f)
        {
            Game::soundManager.PlaySe(SE_GO);
            s_goTimer = GO_DISPLAY_TIME;
        }
        else if (after != before)
        {
            Game::soundManager.PlaySe(SE_COUNT);
        }
        Game::worldTime += FRAME_TIME;
        Effects::Update(1.0f);
        return;
    }
    if (s_goTimer > 0.0f) s_goTimer -= FRAME_TIME;

    Game::levelTimer += FRAME_TIME;

    // ---- 時間減速 ----
    Game::hud.Update();
    const float ts = Game::hud.GetTimeScale();
    if (Game::hud.JustStarted()) Game::soundManager.PlaySe(SE_SLOW_ON);
    if (Game::hud.JustEnded())   Game::soundManager.PlaySe(SE_SLOW_OFF);
    Game::UpdateBgmPitch(ts);

    // ---- ジャンプ入力（マウス左は、減速ボタン・ポーズボタンの上では無視） ----
    const bool mouseOnUi = Hud::IsMouseOnButton() || Buttons::btnPauseTop.hovered;
    const bool mouseTrig = UI::IsMouseClicked() && !mouseOnUi;
    const bool mouseHeld = ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0) && !mouseOnUi;
    const bool jumpTrig = Input::JumpTriggered() || mouseTrig;
    const bool jumpHeld = Input::JumpHeld() || mouseHeld;

    // ---- プレイヤー（時間減速の影響を受けない） ----
    const int events = Game::UpdatePlayer(jumpTrig, jumpHeld);
    const VECTOR feet = VGet(Game::player.GetX(), 4.0f, 0.0f);
    if (events & Game::EVENT_JUMP)
    {
        Game::soundManager.PlaySe(SE_JUMP);
        Effects::Burst(feet, 14, 0, 229, 255, 4.0f, 30.0f, 0.4f, false);
    }
    if (events & Game::EVENT_LAND)
    {
        Game::soundManager.PlaySe(SE_LAND);
        Effects::Burst(feet, 10, 255, 43, 214, 3.0f, 26.0f, 0.3f, false);
    }

    // ---- 世界（罠・演出）は時間減速の影響を受ける ----
    for (auto& t : Game::traps) t.Update(ts);
    Game::worldTime += FRAME_TIME * ts;
    Effects::Update(ts);
    // 軌跡はボールの下の方（転がった跡のように見える高さ）に残す
    Effects::PushTrail(VGet(Game::player.GetX(), Game::player.GetY() - Game::player.GetRadius() * 0.6f, 0.0f));

    // ---- ミス判定 ----
    if (events & Game::EVENT_FELL)
    {
        StartDeath(Game::DEATH_FALL);
        return;
    }
    const Game::DeathCause cause = Game::CheckTrapHit();
    if (cause != Game::DEATH_NONE)
    {
        StartDeath(cause);
        return;
    }

    // ---- クリア判定（ゲートの X 座標に到達） ----
    if (Game::player.GetX() >= Game::portal.GetX())
    {
        StartClear();
    }
}

void Screens::DrawGameWorld(void)
{
    const float focusX = Game::player.GetX();
    const float slow = Game::hud.GetSlowAmount();

    // --------------------------------------------------------
    // 1. 空（2D）
    // --------------------------------------------------------
    Stage::DrawSky();

    // --------------------------------------------------------
    // 2. 3D：不透明な物体（コース・街・罠・ゲート）
    // --------------------------------------------------------
    Stage::SetupCamera(focusX, slow, Effects::GetShakeOffset());
    Stage::BeginWorld();
    Stage::DrawSolid(focusX, Game::worldTime, Game::traps);
    for (const auto& t : Game::traps) t.DrawSolid(Game::worldTime);
    Game::portal.DrawSolid(Game::worldTime);

    // プレイヤーの影（穴の上・高く跳んだ時は小さく）
    const float px = Game::player.GetX();
    const float py = Game::player.GetY();
    const float pr = Game::player.GetRadius();
    if (Game::player.IsVisible() && !Game::IsOverGap(px) && py > 0.0f)
    {
        float shadowScale = 1.0f - (py - pr) / SHADOW_FADE_HEIGHT;
        if (shadowScale < SHADOW_MIN_SCALE) shadowScale = SHADOW_MIN_SCALE;
        DrawGroundShadow(px, pr * shadowScale, pr * SHADOW_DEPTH_RATIO * shadowScale);
    }

    // プレイヤー（猫の入ったボール）の姿勢
    CatBall::Pose pose;
    pose.center = Game::player.GetPos3D();
    pose.radius = pr;
    pose.roll = Game::player.GetRollAngle();
    pose.time = static_cast<float>(GetNowCount()) / 1000.0f; // 猫の動きは実時間（減速の影響を受けない）
    pose.vy = Game::player.GetVY();
    pose.grounded = Game::IsGrounded() && Game::countdownTimer <= 0.0f;

    // 猫（不透明）
    if (Game::player.IsVisible())
    {
        CatBall::DrawCat(pose);
    }

    // --------------------------------------------------------
    // 3. 3D：発光（加算合成）
    // --------------------------------------------------------
    Effects::BeginGlow();
    Stage::DrawGlow(focusX, Game::worldTime, Game::traps);
    for (const auto& t : Game::traps) t.DrawGlow(Game::worldTime);
    Game::portal.DrawGlow(Game::worldTime);
    Effects::DrawParticlesAndTrail();
    Effects::EndGlow();

    // --------------------------------------------------------
    // 4. プレイヤーのガラス球（半透明。猫の上に重ねる）
    // --------------------------------------------------------
    if (Game::player.IsVisible())
    {
        CatBall::DrawGlass(pose);
    }
    Stage::EndWorld();

    // --------------------------------------------------------
    // 5. 画面演出（減速中の色調・グリッチ・フラッシュ）
    // --------------------------------------------------------
    Effects::DrawScreenEffects(slow);

    // --------------------------------------------------------
    // 6. HUD
    // --------------------------------------------------------
    const LevelData& level = Config::LEVELS[Game::currentLevel];
    Hud::TopInfo info;
    info.levelIndex = Game::currentLevel;
    info.name = level.name;
    info.progress = Game::GetProgress();
    info.jumps = Game::jumpCount;
    info.parJumps = level.parJumps;
    info.parSlow = level.parSlow;
    Game::hud.DrawTop(info);
    Game::hud.DrawGauge();
    UI::DrawButton(Buttons::btnPauseTop);

    // カウントダウン（3, 2, 1）と GO!
    if (Game::countdownTimer > 0.0f)
    {
        int number = static_cast<int>(std::ceil(Game::countdownTimer));
        if (number < 1) number = 1;
        char countBuf[8];
        sprintf_s(countBuf, "%d", number);
        UI::DrawCenteredGlowText(countBuf, COUNTDOWN_Y, Config::COL_CYAN(), COUNTDOWN_SIZE);
    }
    else if (s_goTimer > 0.0f)
    {
        UI::DrawCenteredGlowText("GO!", COUNTDOWN_Y, Config::COL_MAGENTA(), COUNTDOWN_SIZE);
    }
}

// ============================================================
//  ポーズ
// ============================================================
void Screens::UpdatePause(void)
{
    Button* const pauseList[] = { &Buttons::btnResume, &Buttons::btnRestart, &Buttons::btnMenuPause };
    NavigateFocus(pauseList, 3, s_pauseFocus, 1);

    if (Input::MenuCancel()) { Game::gameState = STATE_PLAY; return; }
    if (Input::RetryTriggered()) { StartLevel(Game::currentLevel); return; }

    UI::UpdateButton(Buttons::btnResume);
    UI::UpdateButton(Buttons::btnRestart);
    UI::UpdateButton(Buttons::btnMenuPause);

    if (Pressed(Buttons::btnResume))    Game::gameState = STATE_PLAY;
    if (Pressed(Buttons::btnRestart))   StartLevel(Game::currentLevel);
    if (Pressed(Buttons::btnMenuPause)) Game::gameState = STATE_TITLE;
}

void Screens::DrawPause(void)
{
    DrawGameWorld();
    UI::DrawOverlay(180);
    UI::DrawCenteredGlowText("PAUSED", PAUSE_TITLE_Y, Config::COL_WHITE(), CLEAR_TITLE_SIZE);
    UI::DrawButton(Buttons::btnResume);
    UI::DrawButton(Buttons::btnRestart);
    UI::DrawButton(Buttons::btnMenuPause);
    UI::DrawCenteredText(HELP_TEXT, PAUSE_HELP_Y, Config::COL_GRAY(), HELP_TEXT_SIZE);
}

// ============================================================
//  クリア
// ============================================================
void Screens::UpdateClear(void)
{
    Game::clearAnimTimer += FRAME_TIME;
    Game::worldTime += FRAME_TIME;
    for (auto& t : Game::traps) t.Update(1.0f);
    Effects::Update(1.0f);

    // ボタンは結果の演出が終わって表示されてから操作できるようにする
    if (Game::clearAnimTimer <= CLEAR_BUTTONS_APPEAR_TIME) return;

    if (Input::RetryTriggered()) { StartLevel(Game::currentLevel); return; }

    const bool hasNext = (Game::currentLevel + 1 < Config::LEVEL_COUNT) && Config::LEVEL_UNLOCKED[Game::currentLevel + 1];

    // 横に並んだボタン（「次のステージ」は解放されている時だけ）
    Buttons::btnNext.focused = false;
    Button* clearList[3];
    int clearCount = 0;
    clearList[clearCount++] = &Buttons::btnClearRetry;
    if (hasNext) clearList[clearCount++] = &Buttons::btnNext;
    clearList[clearCount++] = &Buttons::btnClearMenu;
    NavigateFocus(clearList, clearCount, s_clearFocus, clearCount);

    UI::UpdateButton(Buttons::btnClearRetry);
    UI::UpdateButton(Buttons::btnClearMenu);
    if (hasNext) UI::UpdateButton(Buttons::btnNext);

    if (Pressed(Buttons::btnClearRetry)) { StartLevel(Game::currentLevel); return; }
    if (hasNext && Pressed(Buttons::btnNext)) { StartLevel(Game::currentLevel + 1); return; }
    if (Pressed(Buttons::btnClearMenu)) { Game::gameState = STATE_TITLE; return; }
}

void Screens::DrawClear(void)
{
    DrawGameWorld();
    UI::DrawOverlay(170);

    const int cx = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER);
    UI::DrawCenteredGlowText("LEVEL CLEAR", CLEAR_TITLE_Y, Config::COL_CYAN(), CLEAR_TITLE_SIZE);

    // ★（1 つずつ弾むように出る）
    for (int s = 0; s < 3; s++)
    {
        const float appearTime = 0.3f + s * 0.25f;
        if (Game::clearAnimTimer < appearTime) continue;
        const int sx = cx - CLEAR_STAR_CENTER + s * CLEAR_STAR_SPACING;
        const bool filled = (s < Game::finalStars);
        const unsigned int c = filled ? Config::COL_YELLOW() : Config::COL_STAR_OFF();
        const float t = Game::clearAnimTimer - appearTime;
        const float scale = (t < 0.2f) ? 1.0f + (0.2f - t) * 2.5f : 1.0f;
        UI::DrawStar(sx, CLEAR_STAR_Y, static_cast<int>(CLEAR_STAR_RADIUS * scale),
            static_cast<int>(CLEAR_STAR_SPIKES * scale), c, filled);
    }

    // ★の条件ごとの結果
    if (Game::clearAnimTimer > CLEAR_ROWS_APPEAR_TIME)
    {
        const LevelData& level = Config::LEVELS[Game::currentLevel];
        const bool slowOk = Game::finalSlowUsed <= level.parSlow + 0.001f;
        const bool jumpOk = Game::finalJumps <= level.parJumps;

        char buf[MAX_STRING_BUFFER];
        const int left = cx - CLEAR_ROW_HALF_W;
        const int badgeX = left + CLEAR_BADGE_SIZE / 2;
        const int textX = left + CLEAR_BADGE_SIZE * 2;
        const int rowCenter = CLEAR_DATA_SIZE / 2;

        struct Row { bool ok; const char* label; char value[48]; };
        Row rows[3];
        rows[0].ok = true;
        rows[0].label = "CLEAR";
        sprintf_s(rows[0].value, "%05.2fs", Game::finalTime);
        rows[1].ok = slowOk;
        rows[1].label = "TIME DILATION";
        sprintf_s(rows[1].value, "%.1fs / %.1fs", Game::finalSlowUsed, level.parSlow);
        rows[2].ok = jumpOk;
        rows[2].label = "JUMPS";
        sprintf_s(rows[2].value, "%d / %d", Game::finalJumps, level.parJumps);

        for (int i = 0; i < 3; i++)
        {
            const int y = CLEAR_ROW_Y + i * CLEAR_ROW_GAP;
            const unsigned int col = rows[i].ok ? Config::COL_GREEN() : Config::COL_RED();
            if (rows[i].ok) UI::DrawCheck(badgeX, y + rowCenter, CLEAR_BADGE_SIZE, col);
            else            UI::DrawCross(badgeX, y + rowCenter, CLEAR_BADGE_SIZE, col);
            UI::DrawTextAt(textX, y, rows[i].label, Config::COL_WHITE(), CLEAR_DATA_SIZE);
            sprintf_s(buf, "%s", rows[i].value);
            const int vw = UI::GetTextWidth(buf, CLEAR_DATA_SIZE);
            UI::DrawTextAt(cx + CLEAR_ROW_HALF_W - vw, y, buf, col, CLEAR_DATA_SIZE);
        }

        if (Game::newBest)
        {
            UI::DrawCenteredText("NEW RECORD", CLEAR_ROW_Y + 3 * CLEAR_ROW_GAP + static_cast<int>(6 * S),
                Config::COL_MAGENTA(), CLEAR_DATA_SIZE);
        }
    }

    if (Game::clearAnimTimer > CLEAR_BUTTONS_APPEAR_TIME)
    {
        UI::DrawButton(Buttons::btnClearRetry);
        if (Game::currentLevel + 1 < Config::LEVEL_COUNT && Config::LEVEL_UNLOCKED[Game::currentLevel + 1])
        {
            UI::DrawButton(Buttons::btnNext);
        }
        UI::DrawButton(Buttons::btnClearMenu);
    }
}

// ============================================================
//  ゲームオーバー
// ============================================================
void Screens::UpdateOver(void)
{
    Game::worldTime += FRAME_TIME * 0.3f;
    for (auto& t : Game::traps) t.Update(0.3f);
    Effects::Update(1.0f);

    if (Input::RetryTriggered()) { StartLevel(Game::currentLevel); return; }

    Button* const overList[] = { &Buttons::btnOverRetry, &Buttons::btnOverMenu };
    NavigateFocus(overList, 2, s_overFocus, 2);

    UI::UpdateButton(Buttons::btnOverRetry);
    UI::UpdateButton(Buttons::btnOverMenu);

    if (Pressed(Buttons::btnOverRetry)) { StartLevel(Game::currentLevel); return; }
    if (Pressed(Buttons::btnOverMenu)) Game::gameState = STATE_TITLE;
}

void Screens::DrawOver(void)
{
    DrawGameWorld();
    UI::DrawOverlay(170);

    UI::DrawCenteredGlowText("MISSION FAILED", OVER_TITLE_Y, Config::COL_RED(), OVER_TITLE_SIZE);
    UI::DrawCenteredText(DeathCauseText(Game::deathCause), OVER_CAUSE_Y, Config::COL_WHITE(), OVER_CAUSE_SIZE);
    UI::DrawCenteredText(DeathTipText(Game::deathCause), OVER_TIP_Y, Config::COL_CYAN(), OVER_TIP_SIZE);
    UI::DrawCenteredText("R キーですぐにリトライ", OVER_TIP_Y + OVER_TIP_SIZE * 2, Config::COL_GRAY(), OVER_TIP_SIZE);

    UI::DrawButton(Buttons::btnOverRetry);
    UI::DrawButton(Buttons::btnOverMenu);
}
