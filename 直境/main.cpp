#include "DxLib.h"
#include "Config.h"
#include "Game.h"
#include "Buttons.h"
#include "Screens.h"
#include "UI.h"
#include "Input.h"      // パッド入力
#include "Effects.h"    // 画面演出
#include "Settings.h"   // 設定（画面モード・音量など）
#include <cstdio>       // snprintf（スクショのファイル名）
#include "Capture.h"    // 録画（紹介動画用）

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

        const GameState before = Game::gameState;

        switch (Game::gameState)
        {
        case STATE_TITLE:        Screens::UpdateMainMenu();    break;
        case STATE_LEVEL_SELECT: Screens::UpdateLevelSelect(); break;
        case STATE_PLAY:         Screens::UpdatePlaying();     break;
        case STATE_PAUSE:        Screens::UpdatePause();       break;
        case STATE_CLEAR:        Screens::UpdateClear();       break;
        case STATE_OVER:         Screens::UpdateOver();        break;
        case STATE_SETTINGS:     Screens::UpdateSettings();    break;
        }

        // 画面が切り替わったら、新しい画面で最初に選ばれるボタンを決める
        if (Game::gameState != before)
        {
            Screens::OnStateEnter(Game::gameState);
        }
    }

    // 現在のゲーム状態の Draw を呼ぶ
    // ---- スクリーンショット ----
    // F11       : その瞬間の画面を保存する
    // Shift+F11 : 1 秒後の画面を保存する（Z の減速中など、両手がふさがる場面を撮る用）
    // 保存先は実行フォルダの Screenshot/shot_時刻_番号.png（作品紹介の資料づくりなどに使う）
    // ※ F12 は Visual Studio のデバッグ中に「中断」キーになるので使わない
    constexpr int SCREENSHOT_TIMER_MS = 1000; // Shift+F11 で撮るまでの時間

    void SaveScreenshot()
    {
        static int s_shotCount = 0;
        CreateDirectoryA("Screenshot", nullptr); // すでにある時は何もしない
        char path[64];
        snprintf(path, sizeof(path), "Screenshot/shot_%d_%02d.png", GetNowCount(), s_shotCount++);
        SaveDrawScreenToPNG(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H), path);
    }

    void SaveScreenshotIfRequested()
    {
        static bool s_prevDown = false;
        static int  s_timerEnd = -1; // タイマー撮影の予定時刻（-1 = 予定なし）

        const bool down = CheckHitKey(KEY_INPUT_F11) != 0;
        if (down && !s_prevDown)
        {
            const bool shift = CheckHitKey(KEY_INPUT_LSHIFT) != 0 || CheckHitKey(KEY_INPUT_RSHIFT) != 0;
            if (shift) s_timerEnd = GetNowCount() + SCREENSHOT_TIMER_MS;
            else       SaveScreenshot();
        }
        s_prevDown = down;

        if (s_timerEnd >= 0 && GetNowCount() >= s_timerEnd)
        {
            s_timerEnd = -1;
            SaveScreenshot();
        }
    }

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
        case STATE_SETTINGS:     Screens::DrawSettings();    break;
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
    // ウィンドウのタイトル（ウィンドウモードの時に表示される）
    SetMainWindowText("直境 - NEON RUNNER");

    // 設定ファイルを読み込み、フルスクリーン / ウィンドウを決める
    Settings::Load();
    Settings::ApplyDisplayMode(true);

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

    // 設定画面で選んだ音量を反映する
    Settings::ApplyVolume();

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

        // F9 で録画の開始／停止
        Recorder::ToggleIfRequested();

        if (Recorder::IsRecording())
        {
            // 録画中は 1 回更新するごとに必ず 1 回描いて保存する（コマ落ちさせない）
            UpdateCurrentState();
            accumulator = 0;
        }
        else
        {
            while (accumulator >= UPDATE_INTERVAL_US && !Game::quitGame)
            {
                UpdateCurrentState();
                accumulator -= UPDATE_INTERVAL_US;
            }
        }

        // 画面のクリアと描画
        ClearDrawScreen();
        DrawCurrentState();

        // 全画面共通の走査線とビネット（サイバー風の質感）
        Effects::DrawScanlines();

        // F11 でスクリーンショット（Screenshot フォルダに PNG で保存）
        SaveScreenshotIfRequested();

        // 録画中なら、この画面を保存する
        Recorder::CaptureFrame();

        // 裏画面を表画面に反映
        ScreenFlip();
    }

    // DxLib の終了処理
    DxLib_End();
    return 0;
}