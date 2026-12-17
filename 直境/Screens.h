#pragma once
#include "DxLib.h"
#include "Config.h"
#include "Buttons.h"

// ============================================================
// Screens クラス
// 各画面の Update / Draw を管理する（全 static）。
// 位置・サイズの定数は 720p 基準の値を Config::UI_SCALE で拡大している。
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
    static constexpr int MENU_TITLE_Y = static_cast<int>(130 * Config::UI_SCALE);
    static constexpr int MENU_TITLE_SIZE = static_cast<int>(96 * Config::UI_SCALE);
    static constexpr int MENU_SUBTITLE_Y = static_cast<int>(245 * Config::UI_SCALE);
    static constexpr int MENU_SUBTITLE_SIZE = static_cast<int>(20 * Config::UI_SCALE);
    static constexpr int MENU_VER_X = static_cast<int>(20 * Config::UI_SCALE);
    static constexpr int MENU_VER_Y_OFFSET = static_cast<int>(30 * Config::UI_SCALE);
    static constexpr int MENU_HINT_SIZE = static_cast<int>(15 * Config::UI_SCALE);
    static constexpr int MENU_BG_DARKEN = 110;   // 背景の街を暗くする強さ（0～255）

    // ---- 定数：タイトル画面右下の猫（ショーケース） ----
    static constexpr float TITLE_CAT_SCREEN_X = Config::SCREEN_W - 210.0f * Config::UI_SCALE; // 画面上の中心X
    static constexpr float TITLE_CAT_SCREEN_Y = Config::SCREEN_H - 235.0f * Config::UI_SCALE; // 画面上の中心Y
    static constexpr float TITLE_CAT_WORLD_X = -100000.0f; // 街と重ならない、離れた場所に置く
    static constexpr float TITLE_CAT_CAM_DIST = 480.0f;    // カメラまでの距離（小さいほど大きく映る）
    static constexpr float TITLE_CAT_CAM_HEIGHT = 70.0f;   // カメラの高さ（ボールの中心から）
    static constexpr float SETTINGS_CAT_SCREEN_X = Config::SCREEN_W - 150.0f * Config::UI_SCALE; // 設定画面のプレビュー位置X
    static constexpr float SETTINGS_CAT_SCREEN_Y = Config::SCREEN_H - 140.0f * Config::UI_SCALE; // 設定画面のプレビュー位置Y
    static constexpr float TITLE_CAT_FOV = 30.0f;          // 視野角（度）
    static constexpr float TITLE_CAT_SWAY = 0.45f;         // カメラが左右に回り込む角度（ラジアン）
    static constexpr float TITLE_CAT_ROLL_SPEED = 1.6f;    // ボールがその場で転がる速さ（ラジアン/秒）

    // ---- 定数：終了確認ポップアップ ----
    static constexpr int DIALOG_PANEL_WIDTH = static_cast<int>(250 * Config::UI_SCALE);
    static constexpr int DIALOG_PANEL_Y1 = static_cast<int>(300 * Config::UI_SCALE);
    static constexpr int DIALOG_PANEL_Y2 = static_cast<int>(500 * Config::UI_SCALE);
    static constexpr int DIALOG_TEXT_Y_OFF = static_cast<int>(40 * Config::UI_SCALE);
    static constexpr int DIALOG_TEXT_SIZE = static_cast<int>(32 * Config::UI_SCALE);

    // ---- 定数：レベル選択 ----
    static constexpr int LEVEL_TOP_BAR_H = static_cast<int>(100 * Config::UI_SCALE);
    static constexpr int LEVEL_BACK_ARROW_X = static_cast<int>(70 * Config::UI_SCALE);
    static constexpr int LEVEL_BACK_ARROW_Y = static_cast<int>(50 * Config::UI_SCALE);
    static constexpr int LEVEL_BACK_ARROW_R = static_cast<int>(30 * Config::UI_SCALE);
    static constexpr int LEVEL_TITLE_Y = static_cast<int>(25 * Config::UI_SCALE);
    static constexpr int LEVEL_TITLE_SIZE = static_cast<int>(44 * Config::UI_SCALE);
    static constexpr int LEVEL_TEXT_Y_OFF = static_cast<int>(14 * Config::UI_SCALE);
    static constexpr int LEVEL_TEXT_SIZE = static_cast<int>(44 * Config::UI_SCALE);
    static constexpr int LEVEL_STAR_Y_OFF = static_cast<int>(25 * Config::UI_SCALE);
    static constexpr int LEVEL_STAR_SPACING = static_cast<int>(40 * Config::UI_SCALE);
    static constexpr int LEVEL_STAR_CENTER = static_cast<int>(40 * Config::UI_SCALE);
    static constexpr int LEVEL_STAR_RADIUS = static_cast<int>(14 * Config::UI_SCALE);
    static constexpr int LEVEL_STAR_SPIKES = static_cast<int>(6 * Config::UI_SCALE);
    static constexpr int LEVEL_LOCK_Y_OFF = static_cast<int>(30 * Config::UI_SCALE);
    static constexpr int LEVEL_LOCK_RADIUS = static_cast<int>(30 * Config::UI_SCALE);
    static constexpr int LEVEL_INFO_Y1 = static_cast<int>(560 * Config::UI_SCALE);
    static constexpr int LEVEL_INFO_Y2 = static_cast<int>(680 * Config::UI_SCALE);
    static constexpr int LEVEL_INFO_HALF_W = static_cast<int>(330 * Config::UI_SCALE);
    static constexpr int LEVEL_INFO_NAME_SIZE = static_cast<int>(26 * Config::UI_SCALE);
    static constexpr int LEVEL_INFO_TEXT_SIZE = static_cast<int>(18 * Config::UI_SCALE);

    // ---- 定数：カウントダウン ----
    static constexpr int COUNTDOWN_Y = static_cast<int>(200 * Config::UI_SCALE);
    static constexpr int COUNTDOWN_SIZE = static_cast<int>(150 * Config::UI_SCALE);
    static constexpr float GO_DISPLAY_TIME = 0.6f; // 「GO!」を表示する秒数

    // ---- 定数：クリア画面 ----
    static constexpr int CLEAR_TITLE_Y = static_cast<int>(60 * Config::UI_SCALE);
    static constexpr int CLEAR_TITLE_SIZE = static_cast<int>(72 * Config::UI_SCALE);
    static constexpr int CLEAR_STAR_Y = static_cast<int>(200 * Config::UI_SCALE);
    static constexpr int CLEAR_STAR_CENTER = static_cast<int>(110 * Config::UI_SCALE);
    static constexpr int CLEAR_STAR_SPACING = static_cast<int>(110 * Config::UI_SCALE);
    static constexpr int CLEAR_STAR_RADIUS = static_cast<int>(42 * Config::UI_SCALE);
    static constexpr int CLEAR_STAR_SPIKES = static_cast<int>(19 * Config::UI_SCALE);
    static constexpr int CLEAR_ROW_Y = static_cast<int>(285 * Config::UI_SCALE);
    static constexpr int CLEAR_ROW_GAP = static_cast<int>(42 * Config::UI_SCALE);
    static constexpr int CLEAR_ROW_HALF_W = static_cast<int>(260 * Config::UI_SCALE);
    static constexpr int CLEAR_DATA_SIZE = static_cast<int>(24 * Config::UI_SCALE);
    static constexpr int CLEAR_BADGE_SIZE = static_cast<int>(20 * Config::UI_SCALE);
    static constexpr float CLEAR_ROWS_APPEAR_TIME = 1.0f;    // 条件の行が出るまでの秒数
    static constexpr float CLEAR_BUTTONS_APPEAR_TIME = 1.4f; // ボタンが出るまでの秒数

    // ---- 定数：横位置の比率 ----
    static constexpr float POS_RATIO_CENTER = 0.5f;

    // ---- 定数：ゲームオーバー画面 ----
    static constexpr int OVER_TITLE_Y = static_cast<int>(110 * Config::UI_SCALE);
    static constexpr int OVER_TITLE_SIZE = static_cast<int>(72 * Config::UI_SCALE);
    static constexpr int OVER_CAUSE_Y = static_cast<int>(230 * Config::UI_SCALE);
    static constexpr int OVER_CAUSE_SIZE = static_cast<int>(30 * Config::UI_SCALE);
    static constexpr int OVER_TIP_Y = static_cast<int>(300 * Config::UI_SCALE);
    static constexpr int OVER_TIP_SIZE = static_cast<int>(20 * Config::UI_SCALE);

    // ---- 定数：ポーズ画面 ----
    static constexpr int PAUSE_TITLE_Y = static_cast<int>(140 * Config::UI_SCALE);
    static constexpr int PAUSE_HELP_Y = static_cast<int>(560 * Config::UI_SCALE);
    static constexpr int HELP_TEXT_SIZE = static_cast<int>(17 * Config::UI_SCALE);

    // ---- 定数：設定画面 ----
    static constexpr int SETTINGS_TITLE_Y = static_cast<int>(50 * Config::UI_SCALE);
    static constexpr int SETTINGS_TITLE_SIZE = static_cast<int>(52 * Config::UI_SCALE);
    static constexpr int SETTINGS_TEXT_SIZE = static_cast<int>(24 * Config::UI_SCALE);
    static constexpr int SETTINGS_HINT_Y = static_cast<int>(600 * Config::UI_SCALE);
    static constexpr int SETTINGS_PAD = static_cast<int>(22 * Config::UI_SCALE);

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

    // ---- 設定 ----
    static void UpdateSettings(void);
    static void DrawSettings(void);

    // 画面が切り替わった直後に 1 回呼ぶ（最初に選ばれているボタンを決める）
    static void OnStateEnter(GameState state);

private:
    // ---- ポップアップの開閉状態 ----
    static bool s_exitConfirmOpen;

    // ---- メニュー背景のアニメーション用の経過時間（秒） ----
    static float s_menuTime;

    // ---- 「GO!」表示の残り時間 ----
    static float s_goTimer;

    // ---- 内部ヘルパー ----
    static void DrawMenuBackground(void);  // 動く街の背景（タイトル・レベル選択）
    // 右下の猫（その場で転がるボール）。screenX/Y は画面上の中心
    static void DrawTitleCat(bool facingCamera, float screenX = TITLE_CAT_SCREEN_X, float screenY = TITLE_CAT_SCREEN_Y);
    static void ChangeSetting(int row, int delta); // 設定項目の値を変える（delta = -1 / +1）
    static void StartLevel(int index);     // ステージを読み込んでゲーム開始
    static void StartDeath(int cause);     // ミス演出の開始
    static void StartClear(void);          // クリア処理
};
