#include "DxLib.h"
#include "Config.h"
#include "Game.h"
#include "Buttons.h"
#include "Screens.h"
#include "UI.h"
#include "Input.h"      // パッド入力
#include "Effects.h"    // 画面演出

// =========================================================================
// 【定数定義】マジックナンバーの排除 (No.17) QAQ
// =========================================================================
namespace {
    constexpr int GRAPH_COLOR_BIT_DEPTH = 32; // グラフィックのビット深度
    constexpr int DX_SUCCESS = 0;             // DxLib_Init 成功時の戻り値
    constexpr int DX_ERROR = -1;            // DxLib_Init 失敗時の戻り値

    // ---- 固定タイムステップ ----
    // ゲームロジックはモニターのリフレッシュレート（60/144Hz など）に関係なく
    // 常に 1 秒間に 60 回更新する。描画は毎フレーム行う。
    constexpr LONGLONG UPDATE_INTERVAL_US = 1000000 / 60; // 1 回の更新間隔（マイクロ秒）
    constexpr int      MAX_UPDATES_PER_FRAME = 5;          // 処理落ち時に一度に追いつく最大回数

    // 現在のゲーム状態の Update を 1 回呼ぶ
    void UpdateCurrentState()
    {
        // マウス入力・パッド入力の更新（押した瞬間の判定は更新ごとに行う）
        UI::UpdateMouse();
        Input::Update();

        switch (Game::gameState)
        {
        case STATE_TITLE:        Screens::UpdateMainMenu();    break;
        case STATE_LEVEL_SELECT: Screens::UpdateLevelSelect(); break;
        case STATE_PLAY:         Screens::UpdatePlaying();     break;
        case STATE_PAUSE:        Screens::UpdatePause();       break;
        case STATE_CLEAR:        Screens::UpdateClear();       break;
        case STATE_OVER:         Screens::UpdateOver();        break;
        }
    }

    // 現在のゲーム状態の Draw を呼ぶ
    void DrawCurrentState()
    {
        switch (Game::gameState)
        {
        case STATE_TITLE:        Screens::DrawMainMenu();    break;
        case STATE_LEVEL_SELECT: Screens::DrawLevelSelect(); break;
        case STATE_PLAY:         Screens::DrawGameWorld();   break;
        case STATE_PAUSE:        Screens::DrawPause();       break;
        case STATE_CLEAR:        Screens::DrawClear();       break;
        case STATE_OVER:         Screens::DrawOver();        break;
        }
    }
}

// =========================================================================
// エントリーポイント
// =========================================================================
// 引数の SAL 注釈（_In_ など）は Windows SDK（WinBase.h）の宣言と合わせる
// （合わせないと警告 C28251「注釈が一致しません」が出る）
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
    // フルスクリーンモードに設定
    ChangeWindowMode(FALSE);

    // モニターの解像度が 1920x1080 以外でも、デスクトップ解像度のまま
    // ゲーム画面を拡大縮小して表示する（アスペクト比は維持される）
    SetFullScreenResolutionMode(DX_FSRESOLUTIONMODE_DESKTOP);
    SetFullScreenScalingMode(DX_FSSCALINGMODE_BILINEAR);

    // 画面サイズとカラーモードを設定
    SetGraphMode(static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H),
        GRAPH_COLOR_BIT_DEPTH);

    // DxLib の初期化
    if (DxLib_Init() == DX_ERROR)
    {
        return DX_ERROR;
    }

    // フルスクリーンでもマウスカーソルを表示する
    // （DxLib はフルスクリーン時にカーソルを非表示にするため）
    SetMouseDispFlag(TRUE);

    // DrawString で使う標準フォントの大きさ（720p 基準の 16 を画面サイズに合わせて拡大）
    SetFontSize(static_cast<int>(16 * Config::UI_SCALE));

    // 裏画面への描画設定
    SetDrawScreen(DX_SCREEN_BACK);

    // ゲーム全体の初期化（画像・音声・セーブデータ）
    Game::Init();

    // UI ボタンの初期化
    Buttons::Init();

    // =====================================================================
    // メインループ（固定タイムステップ）
    // 経過時間を貯めておき、1/60 秒たまるごとに Update を 1 回実行する。
    // これにより 144Hz のモニターでもゲーム速度は 60Hz と同じになる。
    // =====================================================================
    LONGLONG prevTime = GetNowHiPerformanceCount();
    LONGLONG accumulator = UPDATE_INTERVAL_US; // 最初のフレームで必ず 1 回更新する

    while (ProcessMessage() == 0 && !Game::quitGame)
    {
        const LONGLONG now = GetNowHiPerformanceCount();
        accumulator += now - prevTime;
        prevTime = now;

        // 処理落ちで大きく遅れた場合は追いつく回数を制限する
        if (accumulator > UPDATE_INTERVAL_US * MAX_UPDATES_PER_FRAME)
        {
            accumulator = UPDATE_INTERVAL_US * MAX_UPDATES_PER_FRAME;
        }

        while (accumulator >= UPDATE_INTERVAL_US && !Game::quitGame)
        {
            UpdateCurrentState();
            accumulator -= UPDATE_INTERVAL_US;
        }

        // 画面のクリアと描画
        ClearDrawScreen();
        DrawCurrentState();

        // 全画面共通の走査線とビネット（サイバー風の質感）
        Effects::DrawScanlines();

        // 裏画面を表画面に反映
        ScreenFlip();
    }

    // DxLib の終了処理
    DxLib_End();
    return 0;
}