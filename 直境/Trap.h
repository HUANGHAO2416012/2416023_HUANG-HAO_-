#pragma once
#include "DxLib.h"
#include "Config.h"

// ============================================================
// Trap クラス
// ステージ上のトラップ（障害物）を管理する。
// 2.5D描画に対応するため、地面の影と浮き上がった本体を描画する。
// ============================================================
class Trap
{
public:
    // ---- 定数：角度・共通 ----
    static constexpr float PI = 3.14159265358979323846f;
    static constexpr float TWO_PI = 2.0f * PI;
    static constexpr float HALF_SCALE = 0.5f;

    // ---- 定数：上下移動トラップ ----
    static constexpr float VERTICAL_SPEED_SCALE = 100.0f;
    static constexpr float VERTICAL_LASER_HEIGHT = 20.0f;

    // ---- 定数：回転トラップ ----
    static constexpr int HAMMER_COUNT = 2;

    // ---- 定数：描画 ----
    static constexpr int CENTER_RADIUS = 8;
    static constexpr int ARM_LINE_THICKNESS = 3;
    static constexpr int CIRCLE_DIV = 32;

    // ---- 定数：色 ----
    static constexpr int COLOR_CENTER_R = 80;
    static constexpr int COLOR_CENTER_G = 80;
    static constexpr int COLOR_CENTER_B = 80;
    static constexpr int COLOR_ARM_R = 120;
    static constexpr int COLOR_ARM_G = 120;
    static constexpr int COLOR_ARM_B = 120;
    static constexpr int COLOR_HAMMER_R = 255;
    static constexpr int COLOR_HAMMER_G = 60;
    static constexpr int COLOR_HAMMER_B = 60;
    static constexpr int COLOR_LASER_FILL_R = 255;
    static constexpr int COLOR_LASER_FILL_G = 50;
    static constexpr int COLOR_LASER_FILL_B = 50;
    static constexpr int COLOR_LASER_BORDER_R = 255;
    static constexpr int COLOR_LASER_BORDER_G = 255;
    static constexpr int COLOR_LASER_BORDER_B = 255;

    // 2.5D描画用：Y座標（ワールド座標の底辺 + 上下移動オフセット）
    float GetY() const { return y_ + offsetY_; }

    // ============================================================
    // 構築・破棄
    // ============================================================
    Trap(void);
    ~Trap(void);

    // ============================================================
    // 公開メソッド
    // ============================================================
    bool Init(const TrapData& data);
    void Update(float timeScale);

    // ★ 変更：2.5D描画用（カメラX座標から、奥行きスケールに変更）
    void Draw(float depthScale) const;

    bool CheckHit(float px, float py, float pr);

    // 特殊メンバ関数（コピー禁止、ムーブ許可）
    Trap(const Trap&) = delete;
    Trap& operator=(const Trap&) = delete;
    Trap(Trap&&) = default;
    Trap& operator=(Trap&&) = default;

private:
    int graphHandle_ = -1;
    TrapType type_ = TRAP_ROTATE;

    float x_ = 0.0f;
    float y_ = 0.0f;

    // ★ 追加：2.5D用の地面からの高さ
    float height_ = 40.0f;

    float p1_ = 0.0f;
    float p2_ = 0.0f;
    float p3_ = 0.0f;

    float angle_ = 0.0f;
    float offsetY_ = 0.0f;
};