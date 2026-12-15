#pragma once
#include "DxLib.h"
#include "Config.h"
#include "Buttons.h"

// ============================================================
// Screens クラス
// 各画面の Update / Draw を管理する（全 static）。
// ============================================================
class Screens
{
public:
    // ---- 定数：タイマー ----
    static constexpr float FRAME_TIME = 1.0f / 60.0f;

    // ---- 定数：文字列バッファサイズ ----
    static constexpr int MAX_STRING_BUFFER = 128;
    static constexpr int MAX_SHORT_BUFFER = 32;

    // ---- 定数：メインメニュー ----
    static constexpr float MENU_CIRCLE_X = 0.5f;
    static constexpr float MENU_CIRCLE_Y = 380.0f;
    static constexpr float MENU_CIRCLE_RADIUS = 280.0f;
    static constexpr int   MENU_CIRCLE_DIV = 64;
    static constexpr int   MENU_TITLE_Y = 180;
    static constexpr int   MENU_TITLE_SIZE = 72;
    static constexpr int   MENU_VER_X = 20;
    static constexpr int   MENU_VER_Y_OFFSET = 30;

    // ---- 定数：終了確認ポップアップ ----
    static constexpr int DIALOG_PANEL_WIDTH = 250;
    static constexpr int DIALOG_PANEL_Y1 = 300;
    static constexpr int DIALOG_PANEL_Y2 = 500;
    static constexpr int DIALOG_TEXT_Y_OFF = 40;
    static constexpr int DIALOG_TEXT_SIZE = 32;

    // ---- 定数：レベル選択 ----
    static constexpr int LEVEL_TOP_BAR_H = 100;
    static constexpr int LEVEL_BACK_ARROW_X = 70;
    static constexpr int LEVEL_BACK_ARROW_Y = 50;
    static constexpr int LEVEL_BACK_ARROW_R = 30;
    static constexpr int LEVEL_TITLE_Y = 25;
    static constexpr int LEVEL_TITLE_SIZE = 44;
    static constexpr int LEVEL_TEXT_Y_OFF = 25;
    static constexpr int LEVEL_TEXT_SIZE = 52;
    static constexpr int LEVEL_STAR_Y_OFF = 35;
    static constexpr int LEVEL_STAR_SPACING = 45;
    static constexpr int LEVEL_STAR_CENTER = 45;
    static constexpr int LEVEL_STAR_RADIUS = 15;
    static constexpr int LEVEL_STAR_SPIKES = 7;
    static constexpr int LEVEL_LOCK_Y_OFF = 35;
    static constexpr int LEVEL_LOCK_RADIUS = 34;
    static constexpr int LEVEL_GRID_COLS = 3;

    // ---- 定数：ゲーム中 ----
    static constexpr int GAME_LEVEL_TEXT_X = 20;
    static constexpr int GAME_LEVEL_TEXT_Y = 20;

    // ---- 定数：カウントダウン ----
    static constexpr int COUNTDOWN_Y = 240;
    static constexpr int COUNTDOWN_SIZE = 180;

    // ---- 定数：クリア画面 ----
    static constexpr int CLEAR_TITLE_Y = 90;
    static constexpr int CLEAR_TITLE_SIZE = 72;
    static constexpr int CLEAR_STAR_Y = 250;
    static constexpr int CLEAR_STAR_CENTER = 130;
    static constexpr int CLEAR_STAR_SPACING = 130;
    static constexpr int CLEAR_STAR_RADIUS = 48;
    static constexpr int CLEAR_STAR_SPIKES = 22;
    static constexpr int CLEAR_DATA_Y = 400;
    static constexpr int CLEAR_DATA_SIZE = 28;

    // ---- 定数：横位置の比率 ----
    static constexpr float POS_RATIO_LEFT = 0.28f;
    static constexpr float POS_RATIO_CENTER = 0.5f;
    static constexpr float POS_RATIO_RIGHT = 0.72f;
    static constexpr float POS_RATIO_MID_LEFT = 0.4f;
    static constexpr float POS_RATIO_MID_RIGHT = 0.6f;

    // ---- 定数：ゲームオーバー画面 ----
    static constexpr int   OVER_TITLE_Y = 90;
    static constexpr int   OVER_TITLE_SIZE = 72;
    static constexpr int   OVER_SUBTITLE_Y = 220;
    static constexpr int   OVER_SUBTITLE_SIZE = 28;
    static constexpr float OVER_ICON_X_RATIO = 0.5f;
    static constexpr int   OVER_ICON_Y = 300;
    static constexpr int   OVER_ICON_LINE_W = 3;
    static constexpr int   OVER_ICON_CIRCLE_X = 30;
    static constexpr int   OVER_ICON_CIRCLE_R1 = 10;
    static constexpr int   OVER_ICON_CIRCLE_R2 = 20;

    // ---- メインメニュー ----
    static void UpdateMainMenu(void);
    static void DrawMainMenu(void);

    // ---- レベル選択 ----
    static void UpdateLevelSelect(void);
    static void DrawLevelSelect(void);

    // ---- ゲーム中 ----
    static void UpdatePlaying(void);
    static void DrawGameWorld(void);

    // ---- ポーズ ----
    static void UpdatePause(void);
    static void DrawPause(void);

    // ---- クリア ----
    static void UpdateClear(void);
    static void DrawClear(void);

    // ---- ゲームオーバー ----
    static void UpdateOver(void);
    static void DrawOver(void);

private:
    // ---- ポップアップの開閉状態 ----
    static bool s_exitConfirmOpen;
};