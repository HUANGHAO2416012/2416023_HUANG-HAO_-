#include <cstdio>
#include "Hud.h"
#include "Config.h"     // ★変更：config.h → Config.h
#include "Input.h"

// ============================================================
// コンストラクタ
// 全メンバを明示的に初期化する。
// ============================================================
Hud::Hud(void)
    : timeScale_(Config::NORMAL_TIME_SCALE)   // 時間倍率（初期値：通常 1.0）
    , isPressed_(false)                       // ボタン押下状態
{
}

// ============================================================
// 更新
// ボタン入力（マウス / パッド / キーボード）を検出し、
// 時間倍率をなめらかに補間する。
// ============================================================
void Hud::Update(void)
{
    // マウス座標を取得
    int mx, my;
    GetMousePoint(&mx, &my);

    // ---- マウス入力 ----
    // ボタン矩形内で左クリックが押されているか
    const bool mousePressed =
        (mx >= Config::BUTTON_X1 && mx <= Config::BUTTON_X2 &&
            my >= Config::BUTTON_Y1 && my <= Config::BUTTON_Y2) &&
        ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0);

    // ---- パッド入力 ----
    // 左肩ボタン（L）または A ボタンで時間減速
    const bool padPressed =
        Input::IsPadPressed(PAD_INPUT_L) ||
        Input::IsPadPressed(PAD_INPUT_A);

    // ---- キーボード入力 ----
    // スペースキーで時間減速
    const bool keyPressed = (CheckHitKey(KEY_INPUT_SPACE) != 0);

    // いずれかの入力が押されていれば「押下中」
    isPressed_ = mousePressed || keyPressed || padPressed;

    // 時間倍率をなめらかに補間
    const float target = isPressed_ ? Config::SLOW_TIME_SCALE : Config::NORMAL_TIME_SCALE;
    timeScale_ += (target - timeScale_) * Config::TIME_SCALE_LERP;
}

// ============================================================
// 描画
// TIME DILATION ボタンと現在の倍率を描画する。
// ============================================================
void Hud::Draw(void)
{
    // 押されている時は青、通常時は暗いグレー
    const unsigned int color = isPressed_
        ? GetColor(BTN_PRESSED_R, BTN_PRESSED_G, BTN_PRESSED_B)
        : GetColor(BTN_NORMAL_R, BTN_NORMAL_G, BTN_NORMAL_B);

    // ボタン本体（塗りつぶし）
    DrawBox(Config::BUTTON_X1, Config::BUTTON_Y1,
        Config::BUTTON_X2, Config::BUTTON_Y2, color, TRUE);

    // ボタン枠線
    DrawBox(Config::BUTTON_X1, Config::BUTTON_Y1,
        Config::BUTTON_X2, Config::BUTTON_Y2,
        GetColor(BORDER_R, BORDER_G, BORDER_B), FALSE);

    // ラベル（1行目：タイトル）
    DrawString(Config::BUTTON_X1 + TEXT_OFFSET_X,
        Config::BUTTON_Y1 + TEXT_OFFSET_Y1,
        "TIME DILATION",
        isPressed_ ? Config::COL_CYAN() : Config::COL_WHITE());

    // 現在の倍率とヒント（2行目）
    char buf[MAX_TEXT_BUFFER];
    sprintf_s(buf, "[SPACE] x %.2f", timeScale_);
    DrawString(Config::BUTTON_X1 + TEXT_OFFSET_X,
        Config::BUTTON_Y1 + TEXT_OFFSET_Y2,
        buf, GetColor(BORDER_R, BORDER_G, BORDER_B));
}