#include "Input.h"
#include "UI.h"      // g_mouseClicked を使うため

// ============================================================
// ファイル内定数（外部に公開しない）
// ============================================================


// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
int   Input::s_prevPad = 0;
int   Input::s_currPad = 0;

float Input::s_axisX = 0.0f;
float Input::s_axisY = 0.0f;

bool Input::s_upTrig = false;
bool Input::s_downTrig = false;
bool Input::s_leftTrig = false;
bool Input::s_rightTrig = false;
bool Input::s_escTrig = false;

bool Input::s_prevUp = false;
bool Input::s_prevDown = false;
bool Input::s_prevLeft = false;
bool Input::s_prevRight = false;
bool Input::s_prevEsc = false;
bool Input::s_confirmTrig = false;
bool Input::s_prevConfirmKey = false;
bool Input::s_jumpHeld = false;
bool Input::s_jumpTrig = false;
bool Input::s_retryHeld = false;
bool Input::s_retryTrig = false;

// ============================================================
// 内部ヘルパー：十字キー or スティックの押下状態
// ============================================================
bool Input::IsUpHeld(void)
{
    return ((s_currPad & PAD_INPUT_UP) != 0) || (s_axisY < -AXIS_THRESHOLD) ||
        (CheckHitKey(KEY_INPUT_UP) != 0) || (CheckHitKey(KEY_INPUT_W) != 0);
}

bool Input::IsDownHeld(void)
{
    return ((s_currPad & PAD_INPUT_DOWN) != 0) || (s_axisY > AXIS_THRESHOLD) ||
        (CheckHitKey(KEY_INPUT_DOWN) != 0) || (CheckHitKey(KEY_INPUT_S) != 0);
}

bool Input::IsLeftHeld(void)
{
    return ((s_currPad & PAD_INPUT_LEFT) != 0) || (s_axisX < -AXIS_THRESHOLD) ||
        (CheckHitKey(KEY_INPUT_LEFT) != 0) || (CheckHitKey(KEY_INPUT_A) != 0);
}

bool Input::IsRightHeld(void)
{
    return ((s_currPad & PAD_INPUT_RIGHT) != 0) || (s_axisX > AXIS_THRESHOLD) ||
        (CheckHitKey(KEY_INPUT_RIGHT) != 0) || (CheckHitKey(KEY_INPUT_D) != 0);
}

// ============================================================
// 毎フレームの更新
// ここで全 trigger を一度だけ計算する。
// 以降の MenuXxx / PauseTriggered はこの結果を返すだけ。
// ============================================================
void Input::Update(void)
{
    // パッドのボタン状態を更新
    s_prevPad = s_currPad;
    s_currPad = GetJoypadInputState(DX_INPUT_PAD1);

    // スティック値の取得（-1000～1000）
    int rawX = 0;
    int rawY = 0;
    GetJoypadAnalogInput(&rawX, &rawY, DX_INPUT_PAD1);

    // デッドゾーン適用
    if (rawX > -DEADZONE && rawX < DEADZONE) rawX = 0;
    if (rawY > -DEADZONE && rawY < DEADZONE) rawY = 0;

    // 正規化
    s_axisX = static_cast<float>(rawX) * AXIS_SCALE;
    s_axisY = static_cast<float>(rawY) * AXIS_SCALE;

    // ---- 方向の trigger 計算 ----
    const bool up = IsUpHeld();
    const bool down = IsDownHeld();
    const bool left = IsLeftHeld();
    const bool right = IsRightHeld();

    s_upTrig = up && !s_prevUp;
    s_downTrig = down && !s_prevDown;
    s_leftTrig = left && !s_prevLeft;
    s_rightTrig = right && !s_prevRight;

    s_prevUp = up;
    s_prevDown = down;
    s_prevLeft = left;
    s_prevRight = right;

    // ---- Escape の trigger 計算 ----
    const bool esc = (CheckHitKey(KEY_INPUT_ESCAPE) != 0);
    s_escTrig = esc && !s_prevEsc;
    s_prevEsc = esc;

    // Enter / Space（メニューの決定キー）
    const bool confirmKey = (CheckHitKey(KEY_INPUT_RETURN) != 0) ||
        (CheckHitKey(KEY_INPUT_SPACE) != 0);
    s_confirmTrig = confirmKey && !s_prevConfirmKey;
    s_prevConfirmKey = confirmKey;

    // ジャンプ（Space / W / ↑ / パッド A）
    const bool jump = (CheckHitKey(KEY_INPUT_SPACE) != 0) ||
        (CheckHitKey(KEY_INPUT_W) != 0) ||
        (CheckHitKey(KEY_INPUT_UP) != 0) ||
        ((s_currPad & PAD_INPUT_A) != 0);
    s_jumpTrig = jump && !s_jumpHeld;
    s_jumpHeld = jump;

    // やり直し（R / パッド X）
    const bool retry = (CheckHitKey(KEY_INPUT_R) != 0) || ((s_currPad & PAD_INPUT_C) != 0);
    s_retryTrig = retry && !s_retryHeld;
    s_retryHeld = retry;
}

// ============================================================
// パッド接続チェック
// ============================================================
bool Input::IsPadConnected(void)
{
    return GetJoypadNum() > 0;
}

// ============================================================
// 生のパッド入力
// ============================================================
bool Input::IsPadPressed(int button)
{
    return (s_currPad & button) != 0;
}

bool Input::IsPadTriggered(int button)
{
    return ((s_currPad & button) != 0) && ((s_prevPad & button) == 0);
}

float Input::GetPadAxisX(void) { return s_axisX; }
float Input::GetPadAxisY(void) { return s_axisY; }

// ============================================================
// メニュー用抽象入力
// Update で計算済みの値を返すだけ（副作用なし）
// ============================================================
bool Input::MenuUp(void) { return s_upTrig; }
bool Input::MenuDown(void) { return s_downTrig; }
bool Input::MenuLeft(void) { return s_leftTrig; }
bool Input::MenuRight(void) { return s_rightTrig; }

// 確認：A ボタン（押した瞬間） or マウス左クリック（押した瞬間）
bool Input::MenuConfirm(void)
{
    return IsPadTriggered(PAD_INPUT_A) || UI::IsMouseClicked();
}

// フォーカス中ボタンの決定：A ボタン / Enter / Space（押した瞬間）
bool Input::FocusConfirm(void)
{
    return IsPadTriggered(PAD_INPUT_A) || s_confirmTrig;
}

// キャンセル：B ボタン（押した瞬間） or Escape（押した瞬間）
bool Input::MenuCancel(void)
{
    return IsPadTriggered(PAD_INPUT_B) || s_escTrig;
}

// ポーズ：START（押した瞬間） or Escape（押した瞬間）
bool Input::PauseTriggered(void)
{
    return IsPadTriggered(PAD_INPUT_START) || s_escTrig;
}

// ジャンプ
bool Input::JumpHeld(void) { return s_jumpHeld; }
bool Input::JumpTriggered(void) { return s_jumpTrig; }
bool Input::RetryTriggered(void) { return s_retryTrig; }
