#pragma once
#include "UI.h"
#include "Config.h"

// ============================================================
// Buttons クラス
// ゲーム全体で使う UI ボタンを一元管理する（全 static）。
//
// ・全メンバを static にしているため、
//   Buttons::btnStart / Buttons::Init() のように
//   インスタンスを生成せずにアクセスできる。
// ・レイアウト用の定数もここに集約し、マジックナンバーを排除する。
// ============================================================
class Buttons
{
public:

    // ---- 定数：ボタンの基本サイズ ----
    static constexpr float BTN_WIDTH = 360.0f * Config::UI_SCALE; // 標準ボタンの幅
    static constexpr float BTN_HEIGHT = 68.0f * Config::UI_SCALE;  // 標準ボタンの高さ

    // ---- 定数：メインメニュー ----
    static constexpr float MAIN_MENU_START_Y = 300.0f * Config::UI_SCALE; // メニュー開始Y
    static constexpr float MAIN_MENU_GAP_Y = 80.0f * Config::UI_SCALE;  // メニュー行間

    // ---- 定数：終了確認ダイアログ ----
    static constexpr float DIALOG_BTN_WIDTH = 160.0f * Config::UI_SCALE; // ダイアログボタン幅
    static constexpr float DIALOG_BTN_HEIGHT = 60.0f * Config::UI_SCALE;  // ダイアログボタン高さ
    static constexpr float DIALOG_BTN_OFFSET = 20.0f * Config::UI_SCALE;  // 中央からの左右オフセット
    static constexpr float DIALOG_BTN_Y = 400.0f * Config::UI_SCALE; // ダイアログボタンY座標

    // ---- 定数：レベル選択グリッド ----
    static constexpr int   GRID_COLS = 3;       // グリッドの列数
    static constexpr float GRID_START_X = 325.0f * Config::UI_SCALE;  // グリッド開始X
    static constexpr float GRID_START_Y = 150.0f * Config::UI_SCALE;  // グリッド開始Y
    static constexpr float CELL_WIDTH = 170.0f * Config::UI_SCALE;  // セル幅
    static constexpr float CELL_HEIGHT = 110.0f * Config::UI_SCALE;  // セル高さ
    static constexpr float CELL_GAP_X = 60.0f * Config::UI_SCALE;   // セル間隔X
    static constexpr float CELL_GAP_Y = 25.0f * Config::UI_SCALE;   // セル間隔Y

    // ---- 定数：戻るボタン ----
    static constexpr float BACK_BTN_X = 40.0f * Config::UI_SCALE; // 戻るボタンX
    static constexpr float BACK_BTN_Y = 20.0f * Config::UI_SCALE; // 戻るボタンY
    static constexpr float BACK_BTN_SIZE = 60.0f * Config::UI_SCALE; // 戻るボタンサイズ

    // ---- 定数：ゲーム中のポーズボタン ----
    static constexpr float PAUSE_BTN_X = 20.0f * Config::UI_SCALE;   // 画面右端からの余白（負の値だと画面外に出てしまう）
    static constexpr float PAUSE_BTN_Y = 20.0f * Config::UI_SCALE;   // ポーズボタンY
    static constexpr float PAUSE_BTN_WIDTH = 120.0f * Config::UI_SCALE;  // ポーズボタン幅
    static constexpr float PAUSE_BTN_HEIGHT = 50.0f * Config::UI_SCALE;   // ポーズボタン高さ

    // ---- 定数：ポーズメニュー ----
    static constexpr float PAUSE_MENU_START_Y = 260.0f * Config::UI_SCALE; // ポーズメニュー開始Y
    static constexpr float PAUSE_MENU_GAP_Y = 90.0f * Config::UI_SCALE;  // ポーズメニュー行間

    // ---- 定数：設定画面 ----
    static constexpr int   SETTING_ROWS = 4;                                // 設定項目の数
    static constexpr float SETTING_ROW_W = 760.0f * Config::UI_SCALE;       // 1 行の幅
    static constexpr float SETTING_ROW_H = 64.0f * Config::UI_SCALE;        // 1 行の高さ
    static constexpr float SETTING_START_Y = 150.0f * Config::UI_SCALE;     // 最初の行の Y
    static constexpr float SETTING_GAP_Y = 82.0f * Config::UI_SCALE;        // 行の間隔
    static constexpr float SETTING_VALUE_X = 380.0f * Config::UI_SCALE;     // 行の左端から値の欄までの距離
    static constexpr float SETTING_ARROW_W = 56.0f * Config::UI_SCALE;      // ◀ ▶ ボタンの幅
    static constexpr float SETTING_ARROW_PAD = 8.0f * Config::UI_SCALE;     // ◀ ▶ ボタンと行の枠の隙間
    static constexpr float SETTING_BACK_Y = 500.0f * Config::UI_SCALE;      // 「戻る」ボタンの Y

    // ---- 定数：クリア・ゲームオーバー画面 ----
    static constexpr float RESULT_BTN_WIDTH = 220.0f * Config::UI_SCALE; // リザルトボタン幅
    static constexpr float RESULT_BTN_Y = 540.0f * Config::UI_SCALE; // リザルトボタンY
    static constexpr float RESULT_BTN_OFFSET = 20.0f * Config::UI_SCALE;  // 中央からの左右オフセット

    // ---- ボタン実体（メインメニュー）----
    static Button btnStart;       // ゲーム開始
    static Button btnLevelSelect; // レベル選択
    static Button btnOptions;     // 設定
    static Button btnExit;        // ゲーム終了

    // ---- ボタン実体（設定画面）----
    static Button btnSettingRows[SETTING_ROWS];  // 各行（フォーカス・ホバー用）
    static Button btnSettingLeft[SETTING_ROWS];  // ◀（値を減らす）
    static Button btnSettingRight[SETTING_ROWS]; // ▶（値を増やす）
    static Button btnSettingBack;                // 戻る

    // ---- ボタン実体（レベル選択）----
    static Button btnBack;                             // 戻る
    static Button btnLevels[Config::LEVEL_COUNT];      // 各レベル

    // ---- ボタン実体（ゲーム中）----
    static Button btnPauseTop; // ポーズ（右上）

    // ---- ボタン実体（ポーズメニュー）----
    static Button btnResume;    // ゲーム再開
    static Button btnRestart;   // ステージやり直し
    static Button btnMenuPause; // タイトルへ戻る

    // ---- ボタン実体（クリア画面）----
    static Button btnNext;       // 次のステージ
    static Button btnClearRetry; // もう一度
	static Button btnClearMenu;  // タイトルへ戻る

    // ---- ボタン実体（ゲームオーバー）----
    static Button btnOverRetry; // リトライ
    static Button btnOverMenu;  // タイトルへ

    // ---- ボタン実体（終了確認ダイアログ）----
    static Button btnExitConfirm; // はい（終了）
    static Button btnExitCancel;  // いいえ

    // ---- 初期化 ----
    // 全ボタンを生成し、配置・スタイルを設定する。
    static void Init(void);

    // ---- レベルボタンのラベル文字列を取得 ----
    // index : 0 ～ Config::LEVEL_COUNT-1 の範囲。範囲外なら空文字を返す。
    static const char* GetLevelLabel(int index);

private:
    // ---- レベルボタンのラベル文字列保持用 ----
    // sprintf_s で書き込むため、char 配列で保持する。
    static char s_levelLabels[Config::LEVEL_COUNT][16];
};