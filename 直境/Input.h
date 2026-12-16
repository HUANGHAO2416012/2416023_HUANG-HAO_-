#pragma once
#include "DxLib.h"

// ============================================================
// Input クラス
// マウス・キーボード・ゲームパッドの入力を抽象化する。
//
// ・全メンバを static にしているため、
//   Input::Update() / Input::MenuUp() のように
//   インスタンスを生成せずに呼び出せる。
// ・「押した瞬間」を返す関数は副作用なし
//   （同一フレーム内で複数回呼んでも同じ値を返す）
// ・Escape キーも trigger 化し、押しっぱなしで連続発火しない
// ============================================================
class Input
{

public:

    static constexpr int   DEADZONE = 200;              // -1000～1000 のうち無視する範囲
    static constexpr float AXIS_SCALE = 1.0f / 1000.0f;   // -1000～1000 → -1.0～1.0
    static constexpr float AXIS_THRESHOLD = 0.6f;             // 方向入力とみなす閾値

    // 毎フレームの先頭で呼び出す（main loop の UpdateUIMouse の直後）
    static void Update(void);

    // パッドが接続されているか
    static bool IsPadConnected(void);

    // パッドの生ボタン状態（押しっぱなし）
    static bool IsPadPressed(int button);

    // パッドボタンの「押した瞬間」
    static bool IsPadTriggered(int button);

    // 左スティックの傾き（-1.0 ～ 1.0）
    static float GetPadAxisX(void);
    static float GetPadAxisY(void);

    // ---- メニュー用の抽象入力（trigger、副作用なし） ----
    static bool MenuUp(void);
    static bool MenuDown(void);
    static bool MenuLeft(void);
    static bool MenuRight(void);
    static bool MenuConfirm(void);    // A ボタン / マウス左クリック瞬間
    static bool MenuCancel(void);     // B ボタン / Escape（押した瞬間のみ）

    // フォーカス中のボタンを決定する入力（A ボタン / Enter / Space の押した瞬間）
    static bool FocusConfirm(void);

    // ---- ゲーム用（trigger、副作用なし） ----
    static bool PauseTriggered(void); // START ボタン / Escape（押した瞬間のみ）

    // ジャンプ：Space / W / ↑ / パッド A（マウス左ボタンは Screens 側で扱う）
    static bool JumpHeld(void);       // 押している間
    static bool JumpTriggered(void);  // 押した瞬間

    // やり直し：R キー / パッド X（押した瞬間）
    static bool RetryTriggered(void);

private:

    // ---- パッド生状態 ----
    static int s_prevPad;   // 前フレームのボタン状態
    static int s_currPad;   // 今フレームのボタン状態

    // ---- スティック値 ----
    static float s_axisX;
    static float s_axisY;

    // ---- 押した瞬間フラグ（Update で 1 回だけ計算） ----
    static bool s_upTrig;
    static bool s_downTrig;
    static bool s_leftTrig;
    static bool s_rightTrig;
    static bool s_escTrig;
    static bool s_confirmTrig; // Enter / Space の押した瞬間

    // ---- 前フレームの押下状態（trigger 計算用） ----
    static bool s_prevUp;
    static bool s_prevDown;
    static bool s_prevLeft;
    static bool s_prevRight;
    static bool s_prevEsc;
    static bool s_prevConfirmKey;
    static bool s_jumpHeld;
    static bool s_jumpTrig;
    static bool s_retryHeld;
    static bool s_retryTrig;

    // 内部ヘルパー：十字キー・スティックを統合した「押されているか」
    static bool IsUpHeld(void);
    static bool IsDownHeld(void);
    static bool IsLeftHeld(void);
    static bool IsRightHeld(void);
};