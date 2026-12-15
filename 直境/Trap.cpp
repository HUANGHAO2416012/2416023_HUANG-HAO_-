#include "Trap.h"
#include <cmath>

// ============================================================
// コンストラクタ
// ============================================================
Trap::Trap(void)
    : graphHandle_(-1)
    , type_(TRAP_ROTATE)
    , x_(0.0f)
    , y_(0.0f)
    , p1_(0.0f)
    , p2_(0.0f)
    , p3_(0.0f)
    , angle_(0.0f)
    , offsetY_(0.0f)
{
}

// ============================================================
// デストラクタ
// ============================================================
Trap::~Trap(void)
{
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
    }
}

// ============================================================
// 初期化
// ============================================================
bool Trap::Init(const TrapData& data)
{
    type_ = static_cast<TrapType>(data.type);
    x_ = data.x;
    y_ = data.y;
    p1_ = data.p1;
    p2_ = data.p2;
    p3_ = data.p3;

    angle_ = 0.0f;
    offsetY_ = 0.0f;

    // 回転トラップの場合のみハンマー画像を読み込む
    if (type_ == TRAP_ROTATE)
    {
        graphHandle_ = LoadGraph("Data/Trap/hammer.png");
    }

    return true;
}

// ============================================================
// 更新
// ============================================================
void Trap::Update(float timeScale)
{
    if (type_ == TRAP_ROTATE)
    {
        // 回転角度を更新（時間倍率を適用）
        angle_ += p2_ * timeScale;

        // 角度を 0 ～ 2π に正規化
        if (angle_ > TWO_PI) angle_ -= TWO_PI;
        else if (angle_ < 0.0f) angle_ += TWO_PI;
    }
    else if (type_ == TRAP_VERTICAL)
    {
        // 上下移動のオフセットを更新
        offsetY_ += p2_ * timeScale * VERTICAL_SPEED_SCALE;

        // 移動範囲を超えたら反転
        if (offsetY_ > p3_ || offsetY_ < -p3_)
        {
            p2_ = -p2_;

            if (offsetY_ > p3_) offsetY_ = p3_;
            else if (offsetY_ < -p3_) offsetY_ = -p3_;
        }
    }

    else if (type_ == TRAP_PENDULUM)
    {
        // 振り子の位相を進める（時間倍率を適用）
        angle_ += p2_ * timeScale;

        // 位相を 0 ～ 2π に正規化
        if (angle_ > TWO_PI) angle_ -= TWO_PI;
        else if (angle_ < 0.0f) angle_ += TWO_PI;
    }
}

// ============================================================
// 描画
// ※3D空間投影で使用するため、const 修飾子を付与
// ============================================================
void Trap::Draw(float depthScale) const
{
    const int groundX = static_cast<int>(x_);
    const int groundY = static_cast<int>(y_ + offsetY_);

    if (type_ == TRAP_ROTATE)
    {
        // 中心軸
        DrawCircle(groundX, groundY, CENTER_RADIUS,
            GetColor(COLOR_CENTER_R, COLOR_CENTER_G, COLOR_CENTER_B), TRUE);

        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            const float a = angle_ + (i == 0 ? 0.0f : PI);
            const int hx = groundX + static_cast<int>(cosf(a) * p1_ * depthScale);
            const int hy = groundY + static_cast<int>(sinf(a) * p1_ * depthScale);

            // 腕
            DrawLine(groundX, groundY, hx, hy,
                GetColor(COLOR_ARM_R, COLOR_ARM_G, COLOR_ARM_B),
                ARM_LINE_THICKNESS);

            if (graphHandle_ != -1)
            {
                int gw, gh;
                GetGraphSize(graphHandle_, &gw, &gh);
                const float baseSize = static_cast<float>(gw < gh ? gw : gh);
                const float s = (p3_ * 2.0f * depthScale) / baseSize;

                DrawRotaGraph3(hx, hy, gw / 2, gh / 2, s, s, 0.0, graphHandle_, TRUE);
            }
            else
            {
                DrawCircleAA(
                    static_cast<float>(hx), static_cast<float>(hy),
                    p3_ * depthScale, CIRCLE_DIV,
                    GetColor(COLOR_HAMMER_R, COLOR_HAMMER_G, COLOR_HAMMER_B), TRUE);
            }
        }
    }
    else if (type_ == TRAP_VERTICAL)
    {
        const int w = static_cast<int>(p1_ * depthScale);
        const int h = static_cast<int>(VERTICAL_LASER_HEIGHT * depthScale);

        // レーザー本体
        DrawBox(groundX - w / 2, groundY - h / 2,
            groundX + w / 2, groundY + h / 2,
            GetColor(COLOR_LASER_FILL_R, COLOR_LASER_FILL_G, COLOR_LASER_FILL_B), TRUE);

        // 枠線
        DrawBox(groundX - w / 2, groundY - h / 2,
            groundX + w / 2, groundY + h / 2,
            GetColor(COLOR_LASER_BORDER_R, COLOR_LASER_BORDER_G, COLOR_LASER_BORDER_B), FALSE);
    }
}

// ============================================================
// 当たり判定
// ※const 修飾子を付与
// ============================================================
bool Trap::CheckHit(float px, float py, float pr) const
{
    if (type_ == TRAP_ROTATE)
    {
        // 回転トラップ：円と円の当たり判定
        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            const float a = angle_ + (i == 0 ? 0.0f : PI);
            const float hx = x_ + cosf(a) * p1_;
            const float hy = y_ + sinf(a) * p1_ + offsetY_;

            const float dx = px - hx;
            const float dy = py - hy;
            const float r = pr + p3_;

            if (dx * dx + dy * dy < r * r)
            {
                return true;
            }
        }
    }
    else if (type_ == TRAP_VERTICAL)
    {
        // 上下移動トラップ：円と長方形の当たり判定
        const float rx = x_;
        const float ry = y_ + offsetY_;
        const float rw = p1_;
        const float rh = VERTICAL_LASER_HEIGHT;

        const float left = rx - rw * HALF_SCALE;
        const float right = rx + rw * HALF_SCALE;
        const float top = ry - rh * HALF_SCALE;
        const float bottom = ry + rh * HALF_SCALE;

        float nx = px;
        float ny = py;
        if (nx < left)   nx = left;
        if (nx > right)  nx = right;
        if (ny < top)    ny = top;
        if (ny > bottom) ny = bottom;

        const float dx = px - nx;
        const float dy = py - ny;
        if (dx * dx + dy * dy < pr * pr)
        {
            return true;
        }
    }
    else if (type_ == TRAP_PENDULUM)
    {
        float hx, hy, hz;
        GetPendulumPos(hx, hy, hz);

        // プレイヤーは Z=0 の中央を走る
        const float dx = px - hx;
        const float dy = py - hy;
        const float dz = 0.0f - hz;
        const float r = pr + p3_;

        // 3D空間での距離判定（球と球）
        if (dx * dx + dy * dy + dz * dz < r * r)
        {
            return true;
        }
    }

    return false;
}

// ============================================================
// 振り子の現在位置を計算
// 支点 (x_, y_, 0) から左右(Z軸)に最大60度揺れる
// ============================================================
void Trap::GetPendulumPos(float& hx, float& hy, float& hz) const
{
    // sin波で -60度 ～ +60度 の範囲を往復
    const float swingRad = sinf(angle_) * PENDULUM_MAX_SWING;

    hx = x_;
    hz = sinf(swingRad) * p1_;              // 左右(Z軸)への振れ
    hy = y_ - cosf(swingRad) * p1_;         // 支点から下ろした高さ
}

// ============================================================
// 3D空間への描画（地獄の振り子）
// ============================================================
void Trap::Draw3D() const
{
    if (type_ != TRAP_PENDULUM) return;

    float hx, hy, hz;
    GetPendulumPos(hx, hy, hz);

    // 1. 天井の横梁（レール）を描画
    DrawCube3D(
        VGet(x_ - 15.0f, y_ + 10.0f, -260.0f),
        VGet(x_ + 15.0f, y_ + 30.0f, 260.0f),
        GetColor(35, 45, 65),
        GetColor(0, 180, 255),
        TRUE);

    // 2. 支点から球までのチェーン（線）
    DrawLine3D(
        VGet(x_, y_, 0.0f),
        VGet(hx, hy, hz),
        GetColor(180, 190, 210));

    // 3. 巨大な振り子ハンマー（赤い球体）
    DrawSphere3D(
        VGet(hx, hy, hz),
        p3_,
        16,
        GetColor(220, 40, 50),   // メイン色（赤）
        GetColor(255, 200, 200), // ハイライト色
        TRUE);
}