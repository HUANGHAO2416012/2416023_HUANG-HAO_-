#include "Buttons.h"
#include "Config.h"
#include <cstdio>

#pragma region 静的メンバ変数の実体定義

// ---- メインメニュー ----
Button Buttons::btnStart;
Button Buttons::btnLevelSelect;
Button Buttons::btnOptions;
Button Buttons::btnExit;
// ---- 設定画面 ----
Button Buttons::btnSettingRows[Buttons::SETTING_ROWS];
Button Buttons::btnSettingLeft[Buttons::SETTING_ROWS];
Button Buttons::btnSettingRight[Buttons::SETTING_ROWS];
Button Buttons::btnSettingBack;

// ---- レベル選択 ----
Button Buttons::btnBack;
Button Buttons::btnLevels[Config::LEVEL_COUNT];

// ---- ゲーム中 ----
Button Buttons::btnPauseTop;

// ---- ポーズメニュー ----
Button Buttons::btnResume;
Button Buttons::btnRestart;
Button Buttons::btnMenuPause;

// ---- クリア画面 ----
Button Buttons::btnNext;
Button Buttons::btnClearRetry;
Button Buttons::btnClearMenu;

// ---- ゲームオーバー ----
Button Buttons::btnOverRetry;
Button Buttons::btnOverMenu;

// ---- 終了確認ダイアログ ----
Button Buttons::btnExitConfirm;
Button Buttons::btnExitCancel;

// ---- レベルラベル文字列 ----
char Buttons::s_levelLabels[Config::LEVEL_COUNT][16];

#pragma endregion

// ============================================================
// レベルボタンのラベル文字列を取得
// 範囲外アクセスを防ぐため、範囲チェックを行う。
// ============================================================
const char* Buttons::GetLevelLabel(int index)
{
    // 範囲外なら空文字
    if (index < 0 || index >= Config::LEVEL_COUNT)
    {
        return "";
    }
    return s_levelLabels[index];
}

// ============================================================
// ボタンの初期化
// 全ボタンを生成し、配置・スタイルを設定する。
// ============================================================
// ============================================================
// ボタンの初期化
// 全ボタンを生成し、配置・スタイルを設定する。
// ============================================================
void Buttons::Init(void)
{
    // 画面中央X座標
    const float centerX = Config::SCREEN_W * 0.5f;

    // ---- メインメニュー ----
    btnStart = UI::MakeButton(
        centerX - BTN_WIDTH / 2, MAIN_MENU_START_Y,
        BTN_WIDTH, BTN_HEIGHT, "ゲーム 開始", ButtonStyle::BTN_OUTLINE);

    btnLevelSelect = UI::MakeButton(
        centerX - BTN_WIDTH / 2, MAIN_MENU_START_Y + MAIN_MENU_GAP_Y,
        BTN_WIDTH, BTN_HEIGHT, "レベル 選択", ButtonStyle::BTN_OUTLINE);

    btnOptions = UI::MakeButton(
        centerX - BTN_WIDTH / 2, MAIN_MENU_START_Y + MAIN_MENU_GAP_Y * 2,
        BTN_WIDTH, BTN_HEIGHT, "設定", ButtonStyle::BTN_OUTLINE);
    btnExit = UI::MakeButton(
        centerX - BTN_WIDTH / 2, MAIN_MENU_START_Y + MAIN_MENU_GAP_Y * 3,
        BTN_WIDTH, BTN_HEIGHT, "ゲーム 終了", ButtonStyle::BTN_OUTLINE);

    // ---- 設定画面（行・◀▶・戻る）----
    const float rowX = centerX - SETTING_ROW_W / 2;
    for (int i = 0; i < SETTING_ROWS; i++)
    {
        const float rowY = SETTING_START_Y + SETTING_GAP_Y * i;
        btnSettingRows[i] = UI::MakeButton(rowX, rowY, SETTING_ROW_W, SETTING_ROW_H, "", ButtonStyle::BTN_OUTLINE);
        btnSettingLeft[i] = UI::MakeButton(
            rowX + SETTING_VALUE_X, rowY + SETTING_ARROW_PAD,
            SETTING_ARROW_W, SETTING_ROW_H - SETTING_ARROW_PAD * 2, "", ButtonStyle::BTN_OUTLINE);
        btnSettingRight[i] = UI::MakeButton(
            rowX + SETTING_ROW_W - SETTING_ARROW_W - SETTING_ARROW_PAD, rowY + SETTING_ARROW_PAD,
            SETTING_ARROW_W, SETTING_ROW_H - SETTING_ARROW_PAD * 2, "", ButtonStyle::BTN_OUTLINE);
    }
    btnSettingBack = UI::MakeButton(
        centerX - BTN_WIDTH / 2, SETTING_BACK_Y,
        BTN_WIDTH, BTN_HEIGHT, "戻る", ButtonStyle::BTN_OUTLINE);

    // ---- 終了確認ダイアログ ----
    btnExitConfirm = UI::MakeButton(
        centerX - DIALOG_BTN_WIDTH - DIALOG_BTN_OFFSET, DIALOG_BTN_Y,
        DIALOG_BTN_WIDTH, DIALOG_BTN_HEIGHT, "はい (終了)", ButtonStyle::BTN_DANGER);

    btnExitCancel = UI::MakeButton(
        centerX + DIALOG_BTN_OFFSET, DIALOG_BTN_Y,
        DIALOG_BTN_WIDTH, DIALOG_BTN_HEIGHT, "いいえ", ButtonStyle::BTN_OUTLINE);

    // ---- レベル選択（3×3 グリッド）----
    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        const int row = i / GRID_COLS;
        const int col = i % GRID_COLS;

        sprintf_s(s_levelLabels[i], "%d", i + 1);

        btnLevels[i] = UI::MakeButton(
            GRID_START_X + col * (CELL_WIDTH + CELL_GAP_X),
            GRID_START_Y + row * (CELL_HEIGHT + CELL_GAP_Y),
            CELL_WIDTH, CELL_HEIGHT,
            s_levelLabels[i],
            ButtonStyle::BTN_OUTLINE);

        btnLevels[i].enabled = Config::LEVEL_UNLOCKED[i];
    }

    // ---- 戻るボタン ----
    btnBack = UI::MakeButton(
        BACK_BTN_X, BACK_BTN_Y, BACK_BTN_SIZE, BACK_BTN_SIZE,
        "", ButtonStyle::BTN_OUTLINE);

    // ---- ゲーム中のポーズボタン ----
    // ★ 修正：画面外に出ないように、画面幅から引く
    btnPauseTop = UI::MakeButton(
        Config::SCREEN_W - PAUSE_BTN_WIDTH - PAUSE_BTN_X, PAUSE_BTN_Y,
        PAUSE_BTN_WIDTH, PAUSE_BTN_HEIGHT, "ポーズ", ButtonStyle::BTN_OUTLINE);

    // ---- ポーズメニュー ----
    btnResume = UI::MakeButton(
        centerX - BTN_WIDTH / 2, PAUSE_MENU_START_Y,
        BTN_WIDTH, BTN_HEIGHT, "ゲーム再開", ButtonStyle::BTN_OUTLINE);

    btnRestart = UI::MakeButton(
        centerX - BTN_WIDTH / 2, PAUSE_MENU_START_Y + PAUSE_MENU_GAP_Y,
        BTN_WIDTH, BTN_HEIGHT, "ステージやり直し", ButtonStyle::BTN_OUTLINE);

    btnMenuPause = UI::MakeButton(
        centerX - BTN_WIDTH / 2, PAUSE_MENU_START_Y + PAUSE_MENU_GAP_Y * 2,
        BTN_WIDTH, BTN_HEIGHT, "タイトルへ戻る", ButtonStyle::BTN_OUTLINE);

    // ============================================================
    // ---- クリア画面（3つのボタンを均等配置）----
    // ============================================================
    // 3つのボタンの合計幅と隙間を計算して、中央に配置する
    const float totalWidth = (RESULT_BTN_WIDTH * 3.0f) + (RESULT_BTN_OFFSET * 2.0f);
    const float startX = centerX - (totalWidth / 2.0f);

    btnClearRetry = UI::MakeButton(
        startX, RESULT_BTN_Y,
        RESULT_BTN_WIDTH, BTN_HEIGHT, "もう一度", ButtonStyle::BTN_OUTLINE);

    btnNext = UI::MakeButton(
        startX + RESULT_BTN_WIDTH + RESULT_BTN_OFFSET, RESULT_BTN_Y,
        RESULT_BTN_WIDTH, BTN_HEIGHT, "次のステージ", ButtonStyle::BTN_FILLED);

    btnClearMenu = UI::MakeButton(
        startX + (RESULT_BTN_WIDTH + RESULT_BTN_OFFSET) * 2.0f, RESULT_BTN_Y,
        RESULT_BTN_WIDTH, BTN_HEIGHT, "タイトルへ", ButtonStyle::BTN_OUTLINE);

    // ---- ゲームオーバー画面 ----
    // 2つのボタンを中央に配置
    const float overStartX = centerX - RESULT_BTN_WIDTH - (RESULT_BTN_OFFSET / 2.0f);

    btnOverRetry = UI::MakeButton(
        overStartX, RESULT_BTN_Y,
        RESULT_BTN_WIDTH, BTN_HEIGHT, "リトライ", ButtonStyle::BTN_DANGER);

    btnOverMenu = UI::MakeButton(
        overStartX + RESULT_BTN_WIDTH + RESULT_BTN_OFFSET, RESULT_BTN_Y,
        RESULT_BTN_WIDTH, BTN_HEIGHT, "タイトルへ", ButtonStyle::BTN_OUTLINE);
}