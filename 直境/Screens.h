#pragma once
#include "DxLib.h"
#include "Config.h"     // ★追加：Config:: の定数を参照するため
#include "Buttons.h"

// ============================================================
// Screens クラス
// 各画面の Update / Draw を管理する（全 static）。
//
// ・main.cpp からは Screens::UpdateXxx() の形で呼び出す
// ・画面内のフォーカス状態を private static で保持する
// ・描画・レイアウト用の定数をクラス内に集約する
// ============================================================
class Screens
{
public:
    // ---- 定数：タイマー ----
    static constexpr float FRAME_TIME = 1.0f / 60.0f; // 1 フレームあたりの経過秒数

    // ---- 定数：文字列バッファサイズ ----
    static constexpr int MAX_STRING_BUFFER = 128; // 長めの文字列用
    static constexpr int MAX_SHORT_BUFFER = 32;   // 短い文字列用

    // ---- 定数：メインメニュー ----
    static constexpr float MENU_CIRCLE_X = 0.5f;   // 装飾円のX比率
    static constexpr float MENU_CIRCLE_Y = 380.0f; // 装飾円のY
    static constexpr float MENU_CIRCLE_RADIUS = 280.0f; // 装飾円の半径
    static constexpr int   MENU_CIRCLE_DIV = 64;     // 装飾円の分割数
    static constexpr int   MENU_TITLE_Y = 180;    // タイトルのY
    static constexpr int   MENU_TITLE_SIZE = 72;     // タイトルのフォントサイズ
    static constexpr int   MENU_VER_X = 20;     // バージョン表記のX
    static constexpr int   MENU_VER_Y_OFFSET = 30;     // バージョン表記のY（下からのオフセット）

    // ---- 定数：終了確認ポップアップ ----
    static constexpr int DIALOG_PANEL_WIDTH = 250; // パネル幅（中心からの半幅）
    static constexpr int DIALOG_PANEL_Y1 = 300; // パネル上端Y
    static constexpr int DIALOG_PANEL_Y2 = 500; // パネル下端Y
    static constexpr int DIALOG_TEXT_Y_OFF = 40;  // パネル上端から文字までのY
    static constexpr int DIALOG_TEXT_SIZE = 32;  // ダイアログ文字サイズ

    // ---- 定数：レベル選択 ----
    static constexpr int LEVEL_TOP_BAR_H = 100; // タイトルバーの高さ
    static constexpr int LEVEL_BACK_ARROW_X = 70;  // 戻る矢印の中心X
    static constexpr int LEVEL_BACK_ARROW_Y = 50;  // 戻る矢印の中心Y
    static constexpr int LEVEL_BACK_ARROW_R = 30;  // 戻る矢印の半径
    static constexpr int LEVEL_TITLE_Y = 25;  // タイトル文字のY
    static constexpr int LEVEL_TITLE_SIZE = 44;  // タイトルのフォントサイズ
    static constexpr int LEVEL_TEXT_Y_OFF = 25;  // レベル番号のY（セル上端から）
    static constexpr int LEVEL_TEXT_SIZE = 52;  // レベル番号のフォントサイズ
    static constexpr int LEVEL_STAR_Y_OFF = 35;  // 星のY（セル下端から）
    static constexpr int LEVEL_STAR_SPACING = 45;  // 星の間隔
    static constexpr int LEVEL_STAR_CENTER = 45;  // 星の中心（中央からのオフセット）
    static constexpr int LEVEL_STAR_RADIUS = 15;  // 星の外径
    static constexpr int LEVEL_STAR_SPIKES = 7;   // 星の内径
    static constexpr int LEVEL_LOCK_Y_OFF = 35;  // 鍵アイコンのY（セル下端から）
    static constexpr int LEVEL_LOCK_RADIUS = 34;  // 鍵アイコンのサイズ
    static constexpr int LEVEL_GRID_COLS = 3;   // グリッドの列数（パッドナビゲーション用）

    // ---- 定数：ゲーム中 ----
    static constexpr int GAME_LEVEL_TEXT_X = 20; // レベル表記のX
    static constexpr int GAME_LEVEL_TEXT_Y = 20; // レベル表記のY

    // ---- 定数：カウントダウン数字 ----
    static constexpr int COUNTDOWN_Y = 240; // 数字のY座標
    static constexpr int COUNTDOWN_SIZE = 180; // 数字のフォントサイズ

    // ---- 定数：クリア画面 ----
    static constexpr int CLEAR_TITLE_Y = 90;  // タイトルのY
    static constexpr int CLEAR_TITLE_SIZE = 72;  // タイトルのフォントサイズ
    static constexpr int CLEAR_STAR_Y = 250; // 星のY
    static constexpr int CLEAR_STAR_CENTER = 130; // 星の中心（中央からのオフセット）
    static constexpr int CLEAR_STAR_SPACING = 130; // 星の間隔
    static constexpr int CLEAR_STAR_RADIUS = 48;  // 星の外径
    static constexpr int CLEAR_STAR_SPIKES = 22;  // 星の内径
    static constexpr int CLEAR_DATA_Y = 400; // データ表示のY
    static constexpr int CLEAR_DATA_SIZE = 28;  // データ表示のフォントサイズ

    // ---- 定数：画面横位置の比率 ----
    static constexpr float POS_RATIO_LEFT = 0.28f; // 左寄せ
    static constexpr float POS_RATIO_CENTER = 0.5f;  // 中央
    static constexpr float POS_RATIO_RIGHT = 0.72f; // 右寄せ
    static constexpr float POS_RATIO_MID_LEFT = 0.4f;  // やや左
    static constexpr float POS_RATIO_MID_RIGHT = 0.6f;  // やや右

    // ---- 定数：ゲームオーバー画面 ----
    static constexpr int   OVER_TITLE_Y = 90;    // タイトルのY
    static constexpr int   OVER_TITLE_SIZE = 72;    // タイトルのフォントサイズ
    static constexpr int   OVER_SUBTITLE_Y = 220;   // サブタイトルのY
    static constexpr int   OVER_SUBTITLE_SIZE = 28;    // サブタイトルのフォントサイズ
    static constexpr float OVER_ICON_X_RATIO = 0.5f;  // 警告アイコンのX比率
    static constexpr int   OVER_ICON_Y = 300;   // 警告アイコンのY
    static constexpr int   OVER_ICON_LINE_W = 3;     // 警告アイコンの線幅
    static constexpr int   OVER_ICON_CIRCLE_X = 30;    // 警告アイコンの円X
    static constexpr int   OVER_ICON_CIRCLE_R1 = 10;    // 警告アイコンの内側半径
    static constexpr int   OVER_ICON_CIRCLE_R2 = 20;    // 警告アイコンの外側半径

    // ---- メインメニュー（タイトル）----
    static void UpdateMainMenu(void);
    static void DrawMainMenu(void);

    // ---- レベル選択 ----
    static void UpdateLevelSelect(void);
    static void DrawLevelSelect(void);

    // ---- ゲーム中 ----
    static void UpdatePlaying(void);
    static void DrawGameWorld(void);  // ポーズ・クリア・失敗の背景としても使用

    // ---- ポーズ（一時停止）----
    static void UpdatePause(void);
    static void DrawPause(void);

    // ---- ステージクリア ----
    static void UpdateClear(void);
    static void DrawClear(void);

    // ---- ゲームオーバー ----
    static void UpdateOver(void);
    static void DrawOver(void);

private:
    // ---- ポップアップの開閉状態 ----
    static bool s_exitConfirmOpen;

    // ---- 各画面のフォーカス位置 ----
    static int s_menuFocus;        // メインメニュー（0=開始, 1=レベル選択, 2=終了）
    static int s_dialogFocus;      // 終了確認ダイアログ（0=はい, 1=いいえ）
    static int s_levelSelectFocus; // レベル選択（0～Config::LEVEL_COUNT-1）
    static int s_pauseFocus;       // ポーズ（0=再開, 1=やり直し, 2=タイトル）
    static int s_clearFocus;       // クリア（0=もう一度, 1=次のステージ）
    static int s_overFocus;        // ゲームオーバー（0=リトライ, 1=タイトル）
};