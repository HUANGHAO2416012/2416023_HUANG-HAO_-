#include <cstdio>
#include <cmath> 
#include <algorithm>
#include "DxLib.h"
#include "Config.h"     // ★追加：Config:: の定数を参照するため
#include "Screens.h"
#include "Game.h"
#include "Buttons.h"
#include "UI.h"
#include "Input.h"

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
bool Screens::s_exitConfirmOpen = false;
int  Screens::s_menuFocus = 0;
int  Screens::s_dialogFocus = 0;
int  Screens::s_levelSelectFocus = 0;
int  Screens::s_pauseFocus = 0;
int  Screens::s_clearFocus = 0;
int  Screens::s_overFocus = 0;

// ============================================================
//  メインメニュー
// ============================================================
void Screens::UpdateMainMenu(void)
{
    if (s_exitConfirmOpen)
    {
        if (Input::MenuRight()) s_dialogFocus = 1;
        if (Input::MenuLeft())  s_dialogFocus = 0;

        Buttons::btnExitConfirm.focused = (s_dialogFocus == 0);
        Buttons::btnExitCancel.focused = (s_dialogFocus == 1);

        UI::UpdateButton(Buttons::btnExitConfirm);
        UI::UpdateButton(Buttons::btnExitCancel);

        if (Buttons::btnExitConfirm.clicked)
        {
            Game::quitGame = true;
        }
        if (Buttons::btnExitCancel.clicked)
        {
            s_exitConfirmOpen = false;
        }
        if (Input::MenuCancel())
        {
            s_exitConfirmOpen = false;
        }
        return;
    }

    if (Input::MenuDown()) s_menuFocus = (s_menuFocus + 1) % 3;
    if (Input::MenuUp())   s_menuFocus = (s_menuFocus + 2) % 3;

    Buttons::btnStart.focused = (s_menuFocus == 0);
    Buttons::btnLevelSelect.focused = (s_menuFocus == 1);
    Buttons::btnSettings.focused = (s_menuFocus == 2);

    UI::UpdateButton(Buttons::btnStart);
    UI::UpdateButton(Buttons::btnLevelSelect);
    UI::UpdateButton(Buttons::btnSettings);

    if (Buttons::btnStart.clicked)
    {
        Game::currentLevel = 0;
        Game::LoadLevel(Game::currentLevel);
        Game::gameState = STATE_PLAY;
    }

    if (Buttons::btnLevelSelect.clicked)
    {
        Game::gameState = STATE_LEVEL_SELECT;
    }

    if (Buttons::btnSettings.clicked)
    {
        s_exitConfirmOpen = true;
        s_dialogFocus = 0;
    }

    //  メニューBGMを再生
    Game::soundManager.PlayBgm(Game::bgmMenuHandle); 
}

void Screens::DrawMainMenu(void)
{
    // 背景とグリッド
    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H),
        Config::COL_BG(), TRUE);
    UI::DrawTechLines();

    // 装飾円
    SetDrawBlendMode(DX_BLENDMODE_ADD, 25);
    DrawCircleAA(Config::SCREEN_W * MENU_CIRCLE_X, MENU_CIRCLE_Y, MENU_CIRCLE_RADIUS,
        MENU_CIRCLE_DIV, Config::COL_CYAN_DIM(), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    // タイトル
    UI::DrawCenteredGlowText("直 境", MENU_TITLE_Y, Config::COL_CYAN(), MENU_TITLE_SIZE);

    // メニューボタン
    UI::DrawButton(Buttons::btnStart);
    UI::DrawButton(Buttons::btnLevelSelect);
    UI::DrawButton(Buttons::btnSettings);

    // バージョン表記
    DrawString(MENU_VER_X, static_cast<int>(Config::SCREEN_H) - MENU_VER_Y_OFFSET,
        "SYS.VER 0.1.4 // CONNECTED", Config::COL_GRAY());

    // 終了確認ポップアップ
    if (s_exitConfirmOpen)
    {
        UI::DrawOverlay(180);

        int px1 = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER) - DIALOG_PANEL_WIDTH;
        int px2 = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER) + DIALOG_PANEL_WIDTH;
        int py1 = DIALOG_PANEL_Y1;
        int py2 = DIALOG_PANEL_Y2;

        DrawBox(px1, py1, px2, py2, Config::COL_PANEL(), TRUE);
        DrawBox(px1, py1, px2, py2, Config::COL_CYAN(), FALSE);

        UI::DrawCenteredGlowText("ゲームを終了しますか？",
            py1 + DIALOG_TEXT_Y_OFF, Config::COL_WHITE(), DIALOG_TEXT_SIZE);

        UI::DrawButton(Buttons::btnExitConfirm);
        UI::DrawButton(Buttons::btnExitCancel);
    }
}

// ============================================================
//  レベル選択
// ============================================================
void Screens::UpdateLevelSelect(void)
{
    if (Input::MenuRight())
        s_levelSelectFocus = (s_levelSelectFocus + 1) % Config::LEVEL_COUNT;
    if (Input::MenuLeft())
        s_levelSelectFocus = (s_levelSelectFocus + Config::LEVEL_COUNT - 1) % Config::LEVEL_COUNT;
    if (Input::MenuDown())
        s_levelSelectFocus = (s_levelSelectFocus + LEVEL_GRID_COLS) % Config::LEVEL_COUNT;
    if (Input::MenuUp())
        s_levelSelectFocus = (s_levelSelectFocus + Config::LEVEL_COUNT - LEVEL_GRID_COLS) % Config::LEVEL_COUNT;

    if (Input::MenuCancel())
    {
        Game::gameState = STATE_TITLE;
        return;
    }

    UI::UpdateButton(Buttons::btnBack);
    if (Buttons::btnBack.clicked)
    {
        Game::gameState = STATE_TITLE;
        return;
    }

    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        Buttons::btnLevels[i].enabled = Config::LEVEL_UNLOCKED[i];
        Buttons::btnLevels[i].focused = (i == s_levelSelectFocus);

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
    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H),
        Config::COL_BG(), TRUE);
    UI::DrawTechLines();

    // タイトルバー
    DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), LEVEL_TOP_BAR_H, Config::COL_PANEL(), TRUE);
    DrawLine(0, LEVEL_TOP_BAR_H, static_cast<int>(Config::SCREEN_W), LEVEL_TOP_BAR_H,
        Config::COL_CYAN(), 2);

    // 戻る矢印＋枠
    UI::DrawBackArrow(LEVEL_BACK_ARROW_X, LEVEL_BACK_ARROW_Y, LEVEL_BACK_ARROW_R, Config::COL_CYAN());
    DrawBox(static_cast<int>(Buttons::btnBack.x), static_cast<int>(Buttons::btnBack.y),
        static_cast<int>(Buttons::btnBack.x + Buttons::btnBack.w),
        static_cast<int>(Buttons::btnBack.y + Buttons::btnBack.h),
        Config::COL_CYAN(), FALSE);

    UI::DrawCenteredGlowText("Level Selection", LEVEL_TITLE_Y, Config::COL_CYAN(), LEVEL_TITLE_SIZE);

    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        const Button& b = Buttons::btnLevels[i];

        int x1 = static_cast<int>(b.x);
        int y1 = static_cast<int>(b.y);
        int x2 = static_cast<int>(b.x + b.w);
        int y2 = static_cast<int>(b.y + b.h);
        int cx = (x1 + x2) / 2;

        unsigned int boxColor = b.enabled ? Config::COL_CYAN() : Config::COL_GRAY();

        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 60);
        DrawBox(x1, y1, x2, y2, Config::COL_PANEL(), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        unsigned int borderColor = b.focused ? Config::COL_WHITE() : boxColor;
        DrawBox(x1, y1, x2, y2, borderColor, FALSE);

        UI::DrawCenteredGlowText(Buttons::GetLevelLabel(i), y1 + LEVEL_TEXT_Y_OFF,
            Config::COL_WHITE(), LEVEL_TEXT_SIZE, cx);

        if (b.enabled)
        {
            int starY = y2 - LEVEL_STAR_Y_OFF;
            for (int s = 0; s < 3; s++)
            {
                int sx = cx - LEVEL_STAR_CENTER + s * LEVEL_STAR_SPACING;
                bool filled = (s < Config::LEVEL_STARS[i]);
                unsigned int c = filled ? Config::COL_CYAN() : Config::COL_STAR_OFF();
                UI::DrawStar(sx, starY, LEVEL_STAR_RADIUS, LEVEL_STAR_SPIKES, c, filled);
            }
        }
        else
        {
            UI::DrawLock(cx, y2 - LEVEL_LOCK_Y_OFF, LEVEL_LOCK_RADIUS, Config::COL_GRAY());
        }
        // 选中されたときの背景の強調
        if (b.focused && b.enabled)
        {
            SetDrawBlendMode(DX_BLENDMODE_ADD, 40);
            DrawBox(x1, y1, x2, y2, Config::COL_CYAN(), TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
        else
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 60);
            DrawBox(x1, y1, x2, y2, Config::COL_PANEL(), TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
        }
    }
}

// ============================================================
//  ゲーム中
// ============================================================
void Screens::DrawGameWorld(void)
{
    Game::background.Draw();
    Game::portal.Draw(Game::cameraX);

    for (auto& t : Game::traps)
    {
        t.Draw(Game::cameraX);
    }

    Game::player.Draw(
        Game::player.GetX() - Game::cameraX,
        Game::player.GetY(), 0.0f, false);

    // 照準ガイドラインの描画
    if (Game::player.IsAiming())
    {
        const float px = Game::player.GetX() - Game::cameraX;
        const float py = Game::player.GetY();
        const float rad = Game::player.GetAimAngle() * (Player::PI / 180.0f);

        // 点線の描画（発射方向を示すネオン状のガイドライン）
        constexpr float LINE_LEN = 200.0f;
        for (float d = 30.0f; d < LINE_LEN; d += 20.0f)
        {
            const float sx = px + cosf(rad) * d;
            const float sy = py + sinf(rad) * d;
            const float ex = px + cosf(rad) * (d + 10.0f);
            const float ey = py + sinf(rad) * (d + 10.0f);

            DrawLineAA(sx, sy, ex, ey, Config::COL_CYAN(), 3.0f);
        }
    }


    Game::hud.Draw();
    UI::DrawButton(Buttons::btnPauseTop);

    char buf[MAX_SHORT_BUFFER];
    sprintf_s(buf, "LEVEL %d", Game::currentLevel + 1);
    DrawString(GAME_LEVEL_TEXT_X, GAME_LEVEL_TEXT_Y, buf, Config::COL_WHITE());

    // ---- カウントダウン表示 ----
    if (Game::countdownTimer > 0.0f)
    {
        // 3.0 → 3, 2.99 → 3, 2.0 → 2, 0.01 → 1 となるよう切り上げ
        int number = static_cast<int>(std::ceil(Game::countdownTimer));

        // 範囲を 1 ～ 3 にクランプ
        if (number < 1) number = 1;
        if (number > 3) number = 3;

        char countBuf[8];
        sprintf_s(countBuf, "%d", number);

        UI::DrawCenteredGlowText(countBuf, COUNTDOWN_Y,
            Config::COL_CYAN(), COUNTDOWN_SIZE);
    }
}

void Screens::UpdatePlaying(void)
{
    // ---- ポーズ（START / Escape）----
    if (Input::PauseTriggered())
    {
        Game::gameState = STATE_PAUSE;
        return;
    }

    // ポーズボタン（マウス用）
    UI::UpdateButton(Buttons::btnPauseTop);
    if (Buttons::btnPauseTop.clicked)
    {
        Game::gameState = STATE_PAUSE;
        return;
    }

    // ---- カウントダウン中はゲーム進行を止める ----
    if (Game::countdownTimer > 0.0f)
    {
        Game::countdownTimer -= FRAME_TIME;
        return;
    }

    Game::levelTimer += FRAME_TIME;

    // ========================================================
    // 時間倍率の決定（照準中は極限までスローにする）
    // ========================================================
    float ts = Game::hud.GetTimeScale();

    if (Game::player.IsAiming())
    {
        ts = 0.05f; // 照準中は超スローモーション（弾丸時間）
    }

    // ========================================================
    // 照準と発射のロジック
    // ========================================================
    bool spacePressed = (CheckHitKey(KEY_INPUT_SPACE) != 0);

    if (Game::player.IsAiming())
    {
        // 上下キーで照準を調整（1フレームあたり2度）
        if (CheckHitKey(KEY_INPUT_UP))   Game::player.AddAimAngle(-2.0f);
        if (CheckHitKey(KEY_INPUT_DOWN)) Game::player.AddAimAngle(2.0f);

        // スペースキーで発射！
        if (spacePressed)
        {
            Game::player.SetAiming(false); // 照準解除

            // 角度（度）をラジアンに変換し、初速度を設定
            const float rad = Game::player.GetAimAngle() * (Player::PI / 180.0f);
            constexpr float LAUNCH_SPEED = 15.0f;

            Game::player.SetVelocity(cosf(rad) * LAUNCH_SPEED, sinf(rad) * LAUNCH_SPEED);
        }
    }
    else
    {
        // 移動中はプレイヤーの物理演算を実行
        bool hitWall = Game::UpdatePlayer(ts);

        // 壁に当たった、または停止したら照準モードに戻す
        if (hitWall)
        {
            Game::player.Stop();
            Game::player.SetAiming(true);
        }
    }

    // ========================================================
    // 共通の更新処理
    // ========================================================
    Game::UpdateCamera();
    Game::background.Update(ts, Game::cameraX);
    Game::player.Update();

    for (auto& t : Game::traps)
    {
        t.Update(ts);
    }

    Game::soundManager.PlayBgm(Game::bgmGameHandle);
    Game::UpdateBgmPitch(ts);

    // ---- クリア判定 ----
    float cx = Game::portal.GetX() + Config::COLLISION_OFFSET_X;
    float cw = Game::portal.GetWidth() * Config::PORTAL_COLLISION_SCALE;
    float ch = Game::portal.GetHeight() * Config::PORTAL_COLLISION_SCALE;

    if (Game::CheckCircleRect(
        Game::player.GetX(), Game::player.GetY(), Game::player.GetRadius(),
        cx, Game::portal.GetY(), cw, ch))
    {
        // ... 这里保留你原来写的计分和算星逻辑 ...
        Game::finalTime = Game::levelTimer;
        Game::currentScore = Game::SCORE_BASE - static_cast<int>(Game::levelTimer) * Game::SCORE_PENALTY_PER_SEC;
        if (Game::currentScore < 0) Game::currentScore = 0;
        if (Game::levelTimer < Game::bestTime) Game::bestTime = Game::levelTimer;

        int stars = 1;
        if (Game::levelTimer <= Game::STAR_3_TIME)      stars = 3;
        else if (Game::levelTimer <= Game::STAR_2_TIME) stars = 2;

        if (stars > Config::LEVEL_STARS[Game::currentLevel])
            Config::LEVEL_STARS[Game::currentLevel] = stars;

        if (Game::currentLevel + 1 < Config::LEVEL_COUNT)
            Config::LEVEL_UNLOCKED[Game::currentLevel + 1] = true;

        Game::clearAnimTimer = 0.0f;
        Game::gameState = STATE_CLEAR;
        return;
    }

    // ---- ゲームオーバー判定 ----
    for (auto& t : Game::traps)
    {
        if (t.CheckHit(Game::player.GetX(), Game::player.GetY(), Game::player.GetRadius()))
        {
            Game::currentScore = Game::SCORE_OVER;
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
    if (Input::MenuDown()) s_pauseFocus = (s_pauseFocus + 1) % 3;
    if (Input::MenuUp())   s_pauseFocus = (s_pauseFocus + 2) % 3;

    Buttons::btnResume.focused = (s_pauseFocus == 0);
    Buttons::btnRestart.focused = (s_pauseFocus == 1);
    Buttons::btnMenuPause.focused = (s_pauseFocus == 2);

    if (Input::MenuCancel())
    {
        Game::gameState = STATE_PLAY;
        return;
    }

    UI::UpdateButton(Buttons::btnResume);
    UI::UpdateButton(Buttons::btnRestart);
    UI::UpdateButton(Buttons::btnMenuPause);

    if (Buttons::btnResume.clicked)
    {
        Game::gameState = STATE_PLAY;
    }
    if (Buttons::btnRestart.clicked)
    {
        Game::LoadLevel(Game::currentLevel);
        Game::gameState = STATE_PLAY;
    }
    if (Buttons::btnMenuPause.clicked)
    {
        Game::gameState = STATE_TITLE;
    }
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
    const bool hasNext =
        (Game::currentLevel + 1 < Config::LEVEL_COUNT) &&
        Config::LEVEL_UNLOCKED[Game::currentLevel + 1];

    if (hasNext)
    {
        if (Input::MenuRight()) s_clearFocus = 1;
        if (Input::MenuLeft())  s_clearFocus = 0;
        if (Input::MenuDown())  s_clearFocus = (s_clearFocus + 1) % 2;
        if (Input::MenuUp())    s_clearFocus = (s_clearFocus + 1) % 2;
    }
    else
    {
        s_clearFocus = 0;
    }

    Buttons::btnClearRetry.focused = (s_clearFocus == 0);
    Buttons::btnNext.focused = hasNext && (s_clearFocus == 1);

    UI::UpdateButton(Buttons::btnClearRetry);
    if (Buttons::btnClearRetry.clicked)
    {
        Game::LoadLevel(Game::currentLevel);
        Game::gameState = STATE_PLAY;
        return;
    }

    if (hasNext)
    {
        UI::UpdateButton(Buttons::btnNext);
        if (Buttons::btnNext.clicked)
        {
            Game::currentLevel++;
            Game::LoadLevel(Game::currentLevel);
            Game::gameState = STATE_PLAY;
            return;
        }
    }

    // アニメーションタイマーを進める
    Game::clearAnimTimer += 1.0f / 60.0f;
}

void Screens::DrawClear(void)
{
    DrawGameWorld();
    UI::DrawOverlay(190);

    // タイトル
    UI::DrawCenteredGlowText("LEVEL CLEAR", CLEAR_TITLE_Y, Config::COL_CYAN(), CLEAR_TITLE_SIZE);

    // ---- 星の描画（アニメーション付き）----
    int starY = CLEAR_STAR_Y;
    for (int s = 0; s < 3; s++)
    {
        // 星ごとに出現タイミングをずらす（例：0.3秒ごと）
        float appearTime = 0.3f + s * 0.3f;

        // まだ時間が来ていなければ描画しない
        if (Game::clearAnimTimer < appearTime)
        {
            continue;
        }

        int sx = static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER)
            - CLEAR_STAR_CENTER + s * CLEAR_STAR_SPACING;

        bool filled = (s < Config::LEVEL_STARS[Game::currentLevel]);
        unsigned int c = filled ? Config::COL_CYAN() : Config::COL_STAR_OFF();

        // 出現直後の拡大率を計算（0.2秒かけて 1.5倍 から 1.0倍 に戻す）
        float timeSinceAppear = Game::clearAnimTimer - appearTime;
        float scale = 1.0f;
        if (timeSinceAppear < 0.2f)
        {
            scale = 1.0f + (0.2f - timeSinceAppear) * 2.5f;
        }

        UI::DrawStar(sx, starY,
            static_cast<int>(CLEAR_STAR_RADIUS * scale),
            static_cast<int>(CLEAR_STAR_SPIKES * scale),
            c, filled);
    }

    // ---- テキストとボタンの描画（星がすべて出た後）----
    // 1.3秒経過するまではテキストとボタンを表示しない
    if (Game::clearAnimTimer > 1.3f)
    {
        int dataY = CLEAR_DATA_Y;
        char buf[MAX_STRING_BUFFER];

        sprintf_s(buf, "TIME:  %02d:%02d",
            static_cast<int>(Game::finalTime) / 60,
            static_cast<int>(Game::finalTime) % 60);
        UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE,
            static_cast<int>(Config::SCREEN_W * POS_RATIO_LEFT));

        sprintf_s(buf, "BEST:  %02d:%02d",
            static_cast<int>(Game::bestTime) / 60,
            static_cast<int>(Game::bestTime) % 60);
        UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE,
            static_cast<int>(Config::SCREEN_W * POS_RATIO_CENTER));

        sprintf_s(buf, "SCORE: %d", Game::currentScore);
        UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE,
            static_cast<int>(Config::SCREEN_W * POS_RATIO_RIGHT));

        UI::DrawButton(Buttons::btnClearRetry);
        if (Game::currentLevel + 1 < Config::LEVEL_COUNT &&
            Config::LEVEL_UNLOCKED[Game::currentLevel + 1])
        {
            UI::DrawButton(Buttons::btnNext);
        }
    }
}

// ============================================================
//  ゲームオーバー
// ============================================================
void Screens::UpdateOver(void)
{
    if (Input::MenuRight()) s_overFocus = 1;
    if (Input::MenuLeft())  s_overFocus = 0;
    if (Input::MenuDown())  s_overFocus = (s_overFocus + 1) % 2;
    if (Input::MenuUp())    s_overFocus = (s_overFocus + 1) % 2;

    Buttons::btnOverRetry.focused = (s_overFocus == 0);
    Buttons::btnOverMenu.focused = (s_overFocus == 1);

    UI::UpdateButton(Buttons::btnOverRetry);
    UI::UpdateButton(Buttons::btnOverMenu);

    if (Buttons::btnOverRetry.clicked)
    {
        Game::LoadLevel(Game::currentLevel);
        Game::gameState = STATE_PLAY;
    }
    if (Buttons::btnOverMenu.clicked)
    {
        Game::gameState = STATE_TITLE;
    }
}

void Screens::DrawOver(void)
{
    DrawGameWorld();
    UI::DrawOverlay(190);

    UI::DrawCenteredGlowText("MISSION FAILED", OVER_TITLE_Y, Config::COL_RED(), OVER_TITLE_SIZE);
    UI::DrawCenteredText("SIGNAL LOST", OVER_SUBTITLE_Y, Config::COL_WHITE(), OVER_SUBTITLE_SIZE);

    // ---- 警告アイコン ----
    {
        // C4244 対策：AA 描画用に float へ変換
        const float fix = static_cast<float>(static_cast<int>(Config::SCREEN_W * OVER_ICON_X_RATIO));
        const float fiy = static_cast<float>(OVER_ICON_Y);
        const float thickF = static_cast<float>(OVER_ICON_LINE_W);

        DrawLineAA(fix - 12.0f, fiy - 30.0f, fix + 4.0f, fiy - 4.0f,
            Config::COL_WHITE(), thickF);
        DrawLineAA(fix + 4.0f, fiy - 4.0f, fix - 4.0f, fiy + 4.0f,
            Config::COL_WHITE(), thickF);
        DrawLineAA(fix - 4.0f, fiy + 4.0f, fix + 12.0f, fiy - 22.0f,
            Config::COL_WHITE(), thickF);

        const int icx = static_cast<int>(fix) + OVER_ICON_CIRCLE_X;
        const int icy = static_cast<int>(fiy);
        DrawCircle(icx, icy, OVER_ICON_CIRCLE_R1, Config::COL_WHITE(), FALSE);
        DrawCircle(icx, icy, OVER_ICON_CIRCLE_R2, Config::COL_WHITE(), FALSE);
    }

    int dataY = CLEAR_DATA_Y;
    char buf[MAX_STRING_BUFFER];

    sprintf_s(buf, "SCORE: %d", Game::currentScore);
    UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE,
        static_cast<int>(Config::SCREEN_W * POS_RATIO_MID_LEFT));

    sprintf_s(buf, "BEST: %d", Game::bestScore);
    UI::DrawCenteredText(buf, dataY, Config::COL_WHITE(), CLEAR_DATA_SIZE,
        static_cast<int>(Config::SCREEN_W * POS_RATIO_MID_RIGHT));

    UI::DrawButton(Buttons::btnOverRetry);
    UI::DrawButton(Buttons::btnOverMenu);
}