#include "DxLib.h"
#include "Config.h"
#include "Game.h"
#include "Buttons.h"
#include "Screens.h"
#include "UI.h"
#include "Input.h"      // パッド入力

// =========================================================================
// 【定数定義】マジックナンバーの排除 (No.17)
// =========================================================================
namespace {
    constexpr int GRAPH_COLOR_BIT_DEPTH = 32; // グラフィックのビット深度
    constexpr int DX_SUCCESS = 0;             // DxLib_Init 成功時の戻り値
    constexpr int DX_ERROR = -1;            // DxLib_Init 失敗時の戻り値
}

// =========================================================================
// エントリーポイント
// =========================================================================
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    // ウィンドウモードに設定
    ChangeWindowMode(TRUE);

    // 画面サイズとカラーモードを設定
    SetGraphMode(static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H),
        GRAPH_COLOR_BIT_DEPTH);

    // DxLib の初期化
    if (DxLib_Init() == DX_ERROR)
    {
        return DX_ERROR;
    }

    // 裏画面への描画設定
    SetDrawScreen(DX_SCREEN_BACK);

    // 背景画像の読み込み
    if (!Game::background.Init("Data/Background/bg.png"))
    {
        MessageBox(NULL, "bg.png の読み込みに失敗しました", "Error", MB_OK);
        DxLib_End();
        return DX_ERROR;
    }

    Game::Init();

    // UI ボタンの初期化
    Buttons::Init();

    // =====================================================================
    // メインループ
    // =====================================================================
    while (ProcessMessage() == 0 && !Game::quitGame)
    {
        // 画面のクリア
        ClearDrawScreen();

        // マウス入力・パッド入力の更新
        UI::UpdateMouse();
        Input::Update();

        // 現在のゲーム状態に応じて Update と Draw を呼び分ける
        switch (Game::gameState)
        {
        case STATE_TITLE:
            Screens::UpdateMainMenu();
            Screens::DrawMainMenu();
            break;
        case STATE_LEVEL_SELECT:
            Screens::UpdateLevelSelect();
            Screens::DrawLevelSelect();
            break;
        case STATE_PLAY:
            Screens::UpdatePlaying();
            Screens::DrawGameWorld();
            break;
        case STATE_PAUSE:
            Screens::UpdatePause();
            Screens::DrawPause();
            break;
        case STATE_CLEAR:
            Screens::UpdateClear();
            Screens::DrawClear();
            break;
        case STATE_OVER:
            Screens::UpdateOver();
            Screens::DrawOver();
            break;
        }

        // 裏画面を表画面に反映
        ScreenFlip();
    }

    // DxLib の終了処理
    DxLib_End();
    return 0;
}