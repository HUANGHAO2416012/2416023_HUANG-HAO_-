#include <cstdio>
#include <cmath> 
#include <algorithm>
#include <vector>
#include "DxLib.h"
#include "Config.h"
#include "Screens.h"
#include "Game.h"
#include "Buttons.h"
#include "UI.h"
#include "Input.h"

// ============================================================
// 内部定数
// ============================================================
namespace {
    constexpr float AIM_SPEED = 1.5f; // 照準の回転速度（360度対応）

    // 2.5D奥行きスケールの定数（画面上部: 0.8倍 ～ 画面下部: 1.2倍）
    constexpr float SCALE_MIN = 0.8f;
    constexpr float SCALE_MAX = 1.2f;
}

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
bool Screens::s_exitConfirmOpen = false;
int  Screens::s_levelSelectFocus = -1;
int  Screens::s_pauseFocus = -1;
int  Screens::s_clearFocus = -1;
int  Screens::s_overFocus = -1;

// ============================================================
//  メインメニュー
// ============================================================
void Screens::UpdateMainMenu(void)
{
    if (s_exitConfirmOpen)
    {
        Buttons::btnExitConfirm.focused = false;
        Buttons::btnExitCancel.focused = false;

        UI::UpdateButton(Buttons::btnExitConfirm);
        UI::UpdateButton(Buttons::btnExitCancel);

        if (Buttons::btnExitConfirm.clicked) Game::quitGame = true;
        if (Buttons::btnExitCancel.clicked)  s_exitConfirmOpen = false;
        if (Input::MenuCancel())             s_exitConfirmOpen = false;
        return;
    }

    Buttons::btnStart.focused = false;
    Buttons::btnLevelSelect.focused = false;
    Buttons::btnSettings.focused = false;

    UI::UpdateButton(Buttons::btnStart);
    UI::UpdateButton(Buttons::btnLevelSelect);
    UI::UpdateButton(Buttons::btnSettings);

    if (Buttons::btnStart.clicked)
    {
        Game::currentLevel = 0;
        Game::LoadLevel(Game::currentLevel);
        Game::gameState = STATE_PLAY;
    }

    if (Buttons::btnLevelSelect.clicked) Game::gameState = STATE_LEVEL_SELECT;
    if (Buttons::btnSettings.clicked)    s_exitConfirmOpen = true;

    Game::soundManager.PlayBgm(Game::bgmMenuHandle);
}

void Screens::DrawMainMenu(void)
{
    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H), Config::COL_BG(), TRUE);
    UI::DrawTechLines();

    SetDrawBlendMode(DX_BLENDMODE_ADD, 25);
    DrawCircleAA(Config::SCREEN_W * MENU_CIRCLE_X, MENU_CIRCLE_Y, MENU_CIRCLE_RADIUS, MENU_CIRCLE_DIV, Config::COL_CYAN_DIM(), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    UI::DrawCenteredGlowText("直 境", MENU_TITLE_Y, Config::COL_CYAN(), MENU_TITLE_SIZE);

    UI::DrawButton(Buttons::btnStart);
    UI::DrawButton(Buttons::btnLevelSelect);
    UI::DrawButton(Buttons::btnSettings);

    DrawString(MENU_VER_X, static_cast<int>(Config::SCREEN_H) - MENU_VER_Y_OFFSET, "SYS.VER 0.1.4 // CONNECTED", Config::COL_GRAY());

    if (s_exitConfirmOpen)
    {
        UI::DrawOverlay(180);
        int px1 = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER) - DIALOG_PANEL_WIDTH;
        int px2 = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER) + DIALOG_PANEL_WIDTH;
        int py1 = DIALOG_PANEL_Y1;
        int py2 = DIALOG_PANEL_Y2;

        DrawBox(px1, py1, px2, py2, Config::COL_PANEL(), TRUE);
        DrawBox(px1, py1, px2, py2, Config::COL_CYAN(), FALSE);
        UI::DrawCenteredGlowText("ゲームを終了しますか？", py1 + DIALOG_TEXT_Y_OFF, Config::COL_WHITE(), DIALOG_TEXT_SIZE);

        UI::DrawButton(Buttons::btnExitConfirm);
        UI::DrawButton(Buttons::btnExitCancel);
    }
}

// ============================================================
//  レベル選択
// ============================================================
void Screens::UpdateLevelSelect(void)
{
    if (Input::MenuCancel()) { Game::gameState = STATE_TITLE; return; }

    UI::UpdateButton(Buttons::btnBack);
    if (Buttons::btnBack.clicked) { Game::gameState = STATE_TITLE; return; }

    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        Buttons::btnLevels[i].enabled = Config::LEVEL_UNLOCKED[i];
        Buttons::btnLevels[i].focused = false;
        UI::UpdateButton(Buttons::btnLevels[i]);

        if (Buttons::btnLevels[i].clicked && Buttons::btnLevels[i].enabled)
        {
            Game::currentLevel = i;
            Game::LoadLevel(Game::currentLevel);
            Game::gameState = STATE_PLAY;
            return;
        }
    }
}

void Screens::DrawLevelSelect(void)
{
    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H), Config::COL_BG(), TRUE);
    UI::DrawTechLines();

    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), LEVEL_TOP_BAR_H, Config::COL_PANEL(), TRUE);
    DrawLine(0, LEVEL_TOP_BAR_H, static_cast<int>(Config::SCREEN_W), LEVEL_TOP_BAR_H, Config::COL_CYAN(), 2);

    UI::DrawBackArrow(LEVEL_BACK_ARROW_X, LEVEL_BACK_ARROW_Y, LEVEL_BACK_ARROW_R, Config::COL_CYAN());
    DrawBox(static_cast<int>(Buttons::btnBack.x), static_cast<int>(Buttons::btnBack.y),
        static_cast<int>(Buttons::btnBack.x + Buttons::btnBack.w), static_cast<int>(Buttons::btnBack.y + Buttons::btnBack.h),
        Config::COL_CYAN(), FALSE);

    UI::DrawCenteredGlowText("Level Selection", LEVEL_TITLE_Y, Config::COL_CYAN(), LEVEL_TITLE_SIZE);

    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        const Button& b = Buttons::btnLevels[i];
        int x1 = static_cast<int>(b.x), y1 = static_cast<int>(b.y);
        int x2 = static_cast<int>(b.x + b.w), y2 = static_cast<int>(b.y + b.h);
        int cx = (x1 + x2) / 2;

        bool isHighlighted = b.hovered && b.enabled;
        unsigned int borderColor = b.enabled ? Config::COL_CYAN_DIM() : Config::COL_GRAY();
        unsigned int textColor = b.enabled ? GetColor(120, 130, 150) : Config::COL_GRAY();

        if (isHighlighted) { borderColor = Config::COL_WHITE(); textColor = Config::COL_WHITE(); }

        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 60);
        DrawBox(x1, y1, x2, y2, Config::COL_PANEL(), TRUE);
        if (isHighlighted) {
            SetDrawBlendMode(DX_BLENDMODE_ADD, 40);
            DrawBox(x1, y1, x2, y2, Config::COL_CYAN(), TRUE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        DrawBox(x1, y1, x2, y2, borderColor, FALSE);
        UI::DrawCenteredGlowText(Buttons::GetLevelLabel(i), y1 + LEVEL_TEXT_Y_OFF, textColor, LEVEL_TEXT_SIZE, cx);

        if (b.enabled) {
            int starY = y2 - LEVEL_STAR_Y_OFF;
            for (int s = 0; s < 3; s++) {
                int sx = cx - LEVEL_STAR_CENTER + s * LEVEL_STAR_SPACING;
                bool filled = (s < Config::LEVEL_STARS[i]);
                unsigned int c = filled ? (isHighlighted ? Config::COL_CYAN() : Config::COL_CYAN_DIM()) : Config::COL_STAR_OFF();
                UI::DrawStar(sx, starY, LEVEL_STAR_RADIUS, LEVEL_STAR_SPIKES, c, filled);
            }
        }
        else {
            UI::DrawLock(cx, y2 - LEVEL_LOCK_Y_OFF, LEVEL_LOCK_RADIUS, Config::COL_GRAY());
        }
    }
}

// ============================================================
//  ゲーム中（2.5D レンダリングコア）
// ============================================================
void Screens::DrawGameWorld(void)
{
    // 台球卓の背景
    Game::background.Draw();

    // ポータル（穴）は地面の最下層に描画
    Game::portal.Draw(0.0f);

    // Y軸ソート用のリスト
    struct RenderObj {
        float y;
        int type; // 0: Trap, 1: Player
        int index;
    };
    std::vector<RenderObj> renderList;

    for (int i = 0; i < Game::traps.size(); i++) {
        renderList.push_back({ Game::traps[i].GetY(), 0, i });
    }
    renderList.push_back({ Game::player.GetY(), 1, -1 });

    // Y座標の昇順でソート（奥から手前へ：上のオブジェクトから先に描画）
    std::sort(renderList.begin(), renderList.end(), [](const RenderObj& a, const RenderObj& b) {
        return a.y < b.y;
        });

    // ソート順に描画
    for (const auto& obj : renderList)
    {
        // Y座標に基づいた 2.5D の奥行きスケールを計算
        // 画面上部(Y=0)で 0.8倍、画面下部(Y=720)で 1.2倍の大きさになる
        float depthScale = SCALE_MIN + (obj.y / Config::SCREEN_H) * (SCALE_MAX - SCALE_MIN);

        if (obj.type == 0) {
            // トラップの描画（内部で影と本体の高さを処理）
            Game::traps[obj.index].Draw(depthScale);
        }
        else {
            // プレイヤーの描画（内部で影と本体の高さを処理）
            Game::player.Draw(Game::player.GetX(), Game::player.GetY(), depthScale);
        }
    }

    // ========================================================
    // 照準ガイドラインの描画（2.5D 360度対応版）
    // ========================================================
    if (Game::player.IsAiming())
    {
        const float px = Game::player.GetX();
        const float py = Game::player.GetY();
        const float rad = Game::player.GetAimAngle() * (Player::PI / 180.0f);

        float dx = cosf(rad);
        float dy = sinf(rad);
        float sx = px;
        float sy = py;

        constexpr float LEFT_BOUND = 0.0f;
        constexpr float RIGHT_BOUND = Config::SCREEN_W;
        constexpr float TOP_BOUND = 0.0f;
        constexpr float BOTTOM_BOUND = Config::SCREEN_H;

        // 最大4回の反射まで予測
        for (int bounce = 0; bounce < 2; bounce++)
        {
            float tX = 99999.0f;
            float tY = 99999.0f;

            if (dx > 0.001f) tX = (RIGHT_BOUND - sx) / dx;
            else if (dx < -0.001f) tX = (LEFT_BOUND - sx) / dx;

            if (dy > 0.001f) tY = (BOTTOM_BOUND - sy) / dy;
            else if (dy < -0.001f) tY = (TOP_BOUND - sy) / dy;

            float t = (tX < tY) ? tX : tY;
            float ex = sx + dx * t;
            float ey = sy + dy * t;

            constexpr float SEG_LEN = 15.0f;
            float totalDist = std::sqrt((ex - sx) * (ex - sx) + (ey - sy) * (ey - sy));

            for (float d = 20.0f; d < totalDist; d += SEG_LEN * 2.0f)
            {
                float lx1 = sx + dx * d;
                float ly1 = sy + dy * d;
                float lx2 = sx + dx * (d + SEG_LEN);
                float ly2 = sy + dy * (d + SEG_LEN);

                DrawLineAA(lx1, ly1, lx2, ly2, Config::COL_CYAN(), 3.0f);
            }

            sx = ex;
            sy = ey;

            // 四面の壁で反射
            if (t == tX) dx = -dx;
            if (t == tY) dy = -dy;
        }
    }

    Game::hud.Draw();
    UI::DrawButton(Buttons::btnPauseTop);

    char buf[MAX_SHORT_BUFFER];
    sprintf_s(buf, "LEVEL %d", Game::currentLevel + 1);
    DrawString(GAME_LEVEL_TEXT_X, GAME_LEVEL_TEXT_Y, buf, Config::COL_WHITE());

    if (Game::countdownTimer > 0.0f)
    {
        int number = static_cast<int>(std::ceil(Game::countdownTimer));
        if (number < 1) number = 1;
        if (number > 3) number = 3;
        char countBuf[8];
        sprintf_s(countBuf, "%d", number);
        UI::DrawCenteredGlowText(countBuf, COUNTDOWN_Y, Config::COL_CYAN(), COUNTDOWN_SIZE);
    }
}

void Screens::UpdatePlaying(void)
{
    if (Input::PauseTriggered()) { Game::gameState = STATE_PAUSE; return; }

    UI::UpdateButton(Buttons::btnPauseTop);
    if (Buttons::btnPauseTop.clicked) { Game::gameState = STATE_PAUSE; return; }

    if (Game::countdownTimer > 0.0f) { Game::countdownTimer -= FRAME_TIME; return; }

    Game::levelTimer += FRAME_TIME;

    bool spacePressed = (CheckHitKey(KEY_INPUT_SPACE) != 0);

    Game::hud.Update();
    float ts = Game::hud.GetTimeScale();

    if (Game::player.IsAiming() || spacePressed) ts = 0.05f;

    if (Game::player.IsAiming())
    {
        // 上下左右キーで360度全方位に照準を合わせる
        if (CheckHitKey(KEY_INPUT_UP) || CheckHitKey(KEY_INPUT_LEFT))     Game::player.AddAimAngle(-AIM_SPEED);
        if (CheckHitKey(KEY_INPUT_DOWN) || CheckHitKey(KEY_INPUT_RIGHT)) Game::player.AddAimAngle(AIM_SPEED);

        if (spacePressed)
        {
            Game::player.SetAiming(false);
            const float rad = Game::player.GetAimAngle() * (Player::PI / 180.0f);
            Game::player.SetVelocity(cosf(rad) * Config::LAUNCH_SPEED, sinf(rad) * Config::LAUNCH_SPEED);
        }
    }
    else
    {
        // 物理演算（台球の摩擦・壁反射・停止判定）
        bool isDead = Game::UpdatePlayer(1.0f);
        if (isDead)
        {
            Game::gameState = STATE_OVER;
            return;
        }
    }

    Game::UpdateCamera();
    Game::background.Update(ts, Game::cameraX);
    Game::player.Update();

    for (auto& t : Game::traps) t.Update(ts);

    Game::soundManager.PlayBgm(Game::bgmGameHandle);
    Game::UpdateBgmPitch(ts);

    // 当たり判定（台球の穴）
    float cx = Game::portal.GetX();
    float cw = Game::portal.GetWidth() * Config::PORTAL_COLLISION_SCALE;
    float ch = Game::portal.GetHeight() * Config::PORTAL_COLLISION_SCALE;

    if (Game::CheckCircleRect(Game::player.GetX(), Game::player.GetY(), Game::player.GetRadius(), cx, Game::portal.GetY(), cw, ch))
    {
        Game::finalTime = Game::levelTimer;
        if (Game::levelTimer < Game::bestTime) Game::bestTime = Game::levelTimer;

        int stars = 1;
        if (Game::levelTimer <= Game::STAR_3_TIME) stars = 3;
        else if (Game::levelTimer <= Game::STAR_2_TIME) stars = 2;

        if (stars > Config::LEVEL_STARS[Game::currentLevel]) Config::LEVEL_STARS[Game::currentLevel] = stars;
        if (Game::currentLevel + 1 < Config::LEVEL_COUNT) Config::LEVEL_UNLOCKED[Game::currentLevel + 1] = true;

        Game::clearAnimTimer = 0.0f;
        Game::gameState = STATE_CLEAR;
        return;
    }

    for (auto& t : Game::traps)
    {
        if (t.CheckHit(Game::player.GetX(), Game::player.GetY(), Game::player.GetRadius()))
        {
            Game::gameState = STATE_OVER;
            return;
        }
    }
}

// ============================================================
//  ポーズ
// ============================================================
void Screens::UpdatePause(void)
{
    Buttons::btnResume.focused = false;
    Buttons::btnRestart.focused = false;
    Buttons::btnMenuPause.focused = false;

    if (Input::MenuCancel()) { Game::gameState = STATE_PLAY; return; }

    UI::UpdateButton(Buttons::btnResume);
    UI::UpdateButton(Buttons::btnRestart);
    UI::UpdateButton(Buttons::btnMenuPause);

    if (Buttons::btnResume.clicked)  Game::gameState = STATE_PLAY;
    if (Buttons::btnRestart.clicked) { Game::LoadLevel(Game::currentLevel); Game::gameState = STATE_PLAY; }
    if (Buttons::btnMenuPause.clicked) Game::gameState = STATE_TITLE;
}

void Screens::DrawPause(void)
{
    DrawGameWorld();
    UI::DrawOverlay(180);
    UI::DrawCenteredGlowText("PAUSED", CLEAR_TITLE_Y + 50, Config::COL_WHITE(), CLEAR_TITLE_SIZE);
    UI::DrawButton(Buttons::btnResume);
    UI::DrawButton(Buttons::btnRestart);
    UI::DrawButton(Buttons::btnMenuPause);
}

// ============================================================
//  クリア
// ============================================================
void Screens::UpdateClear(void)
{
    Buttons::btnClearRetry.focused = false;
    Buttons::btnNext.focused = false;
    Buttons::btnClearMenu.focused = false;

    UI::UpdateButton(Buttons::btnClearRetry);
    UI::UpdateButton(Buttons::btnClearMenu);

    const bool hasNext = (Game::currentLevel + 1 < Config::LEVEL_COUNT) && Config::LEVEL_UNLOCKED[Game::currentLevel + 1];
    if (hasNext) UI::UpdateButton(Buttons::btnNext);

    if (Buttons::btnClearRetry.clicked) { Game::LoadLevel(Game::currentLevel); Game::gameState = STATE_PLAY; return; }
    if (hasNext && Buttons::btnNext.clicked) { Game::currentLevel++; Game::LoadLevel(Game::currentLevel); Game::gameState = STATE_PLAY; return; }
    if (Buttons::btnClearMenu.clicked) { Game::gameState = STATE_TITLE; return; }

    Game::clearAnimTimer += 1.0f / 60.0f;
}

void Screens::DrawClear(void)
{
    DrawGameWorld();
    UI::DrawOverlay(190);

    UI::DrawCenteredGlowText("LEVEL CLEAR", CLEAR_TITLE_Y, Config::COL_CYAN(), CLEAR_TITLE_SIZE);

    int starY = CLEAR_STAR_Y;
    for (int s = 0; s < 3; s++)
    {
        float appearTime = 0.3f + s * 0.3f;
        if (Game::clearAnimTimer < appearTime) continue;

        int sx = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER) - CLEAR_STAR_CENTER + s * CLEAR_STAR_SPACING;
        bool filled = (s < Config::LEVEL_STARS[Game::currentLevel]);
        unsigned int c = filled ? Config::COL_CYAN() : Config::COL_STAR_OFF();

        float timeSinceAppear = Game::clearAnimTimer - appearTime;
        float scale = (timeSinceAppear < 0.2f) ? 1.0f + (0.2f - timeSinceAppear) * 2.5f : 1.0f;

        UI::DrawStar(sx, starY, static_cast<int>(CLEAR_STAR_RADIUS * scale), static_cast<int>(CLEAR_STAR_SPIKES * scale), c, filled);
    }

    if (Game::clearAnimTimer > 1.3f)
    {
        int dataY = CLEAR_DATA_Y;
        char buf[MAX_STRING_BUFFER];

        sprintf_s(buf, "TIME:  %02d:%02d", static_cast<int>(Game::finalTime) / 60, static_cast<int>(Game::finalTime) % 60);
        UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE, static_cast<int>(Config::SCREEN_W * 0.35f));

        sprintf_s(buf, "BEST:  %02d:%02d", static_cast<int>(Game::bestTime) / 60, static_cast<int>(Game::bestTime) % 60);
        UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE, static_cast<int>(Config::SCREEN_W * 0.65f));

        UI::DrawButton(Buttons::btnClearRetry);
        if (Game::currentLevel + 1 < Config::LEVEL_COUNT && Config::LEVEL_UNLOCKED[Game::currentLevel + 1])
            UI::DrawButton(Buttons::btnNext);
        UI::DrawButton(Buttons::btnClearMenu);
    }
}

// ============================================================
//  ゲームオーバー
// ============================================================
void Screens::UpdateOver(void)
{
    Buttons::btnOverRetry.focused = false;
    Buttons::btnOverMenu.focused = false;

    UI::UpdateButton(Buttons::btnOverRetry);
    UI::UpdateButton(Buttons::btnOverMenu);

    if (Buttons::btnOverRetry.clicked) { Game::LoadLevel(Game::currentLevel); Game::gameState = STATE_PLAY; }
    if (Buttons::btnOverMenu.clicked) Game::gameState = STATE_TITLE;
}

void Screens::DrawOver(void)
{
    DrawGameWorld();
    UI::DrawOverlay(190);

    UI::DrawCenteredGlowText("MISSION FAILED", OVER_TITLE_Y, Config::COL_RED(), OVER_TITLE_SIZE);
    UI::DrawCenteredText("SIGNAL LOST", OVER_SUBTITLE_Y, Config::COL_WHITE(), OVER_SUBTITLE_SIZE);

    {
        const float fix = static_cast<float>(static_cast<int>(Config::SCREEN_W * OVER_ICON_X_RATIO));
        const float fiy = static_cast<float>(OVER_ICON_Y);
        const float thickF = static_cast<float>(OVER_ICON_LINE_W);

        DrawLineAA(fix - 12.0f, fiy - 30.0f, fix + 4.0f, fiy - 4.0f, Config::COL_WHITE(), thickF);
        DrawLineAA(fix + 4.0f, fiy - 4.0f, fix - 4.0f, fiy + 4.0f, Config::COL_WHITE(), thickF);
        DrawLineAA(fix - 4.0f, fiy + 4.0f, fix + 12.0f, fiy - 22.0f, Config::COL_WHITE(), thickF);

        const int icx = static_cast<int>(fix) + OVER_ICON_CIRCLE_X;
        const int icy = static_cast<int>(fiy);
        DrawCircle(icx, icy, OVER_ICON_CIRCLE_R1, Config::COL_WHITE(), FALSE);
        DrawCircle(icx, icy, OVER_ICON_CIRCLE_R2, Config::COL_WHITE(), FALSE);
    }

    UI::DrawCenteredText("AWAITING REBOOT...", CLEAR_DATA_Y, Config::COL_GRAY(), CLEAR_DATA_SIZE);
    UI::DrawButton(Buttons::btnOverRetry);
    UI::DrawButton(Buttons::btnOverMenu);
}