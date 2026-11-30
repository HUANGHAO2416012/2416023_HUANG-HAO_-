#pragma once
#include "DxLib.h"
#include "Config.h"     // ★追加：Config:: の定数を参照するため

// ============================================================
// Hud クラス
// 左下の「TIME DILATION」ボタンと時間倍率を管理する。
//
// ・ボタン入力（マウス / パッド / キーボード）を検出
// ・時間倍率（timeScale_）をなめらかに補間する
// ・ボタンを描画する
//
// 各インスタンスが独立した状態を持つため、
// UI / Game のような全 static クラスではなく通常クラス。
// ============================================================
class Hud
{
public:
    // ---- 定数：テキスト描画オフセット ----
    static constexpr int TEXT_OFFSET_X = 15; // 左からの余白
    static constexpr int TEXT_OFFSET_Y1 = 15; // 1行目の上からの余白
    static constexpr int TEXT_OFFSET_Y2 = 45; // 2行目の上からの余白

    // ---- 定数：文字列バッファサイズ ----
    static constexpr int MAX_TEXT_BUFFER = 64;

    // ---- 定数：ボタンの色（押されている時）----
    static constexpr int BTN_PRESSED_R = 120;
    static constexpr int BTN_PRESSED_G = 180;
    static constexpr int BTN_PRESSED_B = 255;

    // ---- 定数：ボタンの色（通常時）----
    static constexpr int BTN_NORMAL_R = 60;
    static constexpr int BTN_NORMAL_G = 60;
    static constexpr int BTN_NORMAL_B = 90;

    // ---- 定数：枠線・サブテキストの色 ----
    static constexpr int BORDER_R = 200;
    static constexpr int BORDER_G = 200;
    static constexpr int BORDER_B = 200;

    // ============================================================
    // 構築
    // ============================================================

    // コンストラクタ：全メンバを初期化する
    Hud(void);

    // ============================================================
    // 公開メソッド
    // ============================================================

    // 更新：ボタン入力の検出と時間倍率の補間を行う
    void Update(void);

    // 描画：TIME DILATION ボタンを描画する
    void Draw(void);

    // 現在の時間倍率を取得する（1.0 = 通常、0.3 = スロー）
    float GetTimeScale(void) const { return timeScale_; }

private:
    // ============================================================
    // 内部状態
    // ============================================================

    // 時間倍率（初期値：通常の 1.0）
    float timeScale_ = 1.0f;

    // ボタンが押されているか（初期値：false）
    bool isPressed_ = false;
};