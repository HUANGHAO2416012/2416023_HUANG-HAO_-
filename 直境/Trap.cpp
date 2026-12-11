#include "Trap.h"
#include <cmath>

Trap::Trap(void)
    : graphHandle_(-1), type_(TRAP_ROTATE), x_(0.0f), y_(0.0f), height_(40.0f),
    p1_(0.0f), p2_(0.0f), p3_(0.0f), angle_(0.0f), offsetY_(0.0f)
{
}

Trap::~Trap(void)
{
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
    }
}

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

    // ★ 2.5D用の高さ設定
    if (type_ == TRAP_ROTATE)
    {
        // 回転トラップは浮いている設定（高めに設定）
        height_ = 60.0f;
        graphHandle_ = LoadGraph("Data/Trap/hammer.png");
    }
    else if (type_ == TRAP_VERTICAL)
    {
        // レーザーは地面から生えているイメージ（低めに設定）
        height_ = 30.0f;
    }

    return true;
}

void Trap::Update(float timeScale)
{
    if (type_ == TRAP_ROTATE)
    {
        angle_ += p2_ * timeScale;
        if (angle_ > TWO_PI) angle_ -= TWO_PI;
        else if (angle_ < 0.0f) angle_ += TWO_PI;
    }
    else if (type_ == TRAP_VERTICAL)
    {
        offsetY_ += p2_ * timeScale * VERTICAL_SPEED_SCALE;
        if (offsetY_ > p3_ || offsetY_ < -p3_)
        {
            p2_ = -p2_;
            if (offsetY_ > p3_) offsetY_ = p3_;
            else if (offsetY_ < -p3_) offsetY_ = -p3_;
        }
    }
}

// ============================================================
// ★ 修正：2.5D描画（地面の影 ＋ 浮き上がった本体）
// ============================================================
void Trap::Draw(float depthScale) const
{
    // 地面の座標
    const int groundX = static_cast<int>(x_);
    const int groundY = static_cast<int>(y_ + offsetY_);

    // 本体の描画用Y座標（高さ分だけ上に浮かせる）
    const int drawY = groundY - static_cast<int>(height_ * depthScale);

    if (type_ == TRAP_ROTATE)
    {
        // --------------------------------------------------------
        // 【回転トラップ】
        // --------------------------------------------------------
        // 1. 地面の影を描画（中心点と、腕の先端）
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 100);
        int shW = static_cast<int>(30 * depthScale);
        int shH = static_cast<int>(12 * depthScale);
        DrawOval(groundX, groundY, shW, shH, GetColor(0, 0, 0), TRUE); // 中心の影

        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            const float a = angle_ + (i == 0 ? 0.0f : PI);
            const int hx = groundX + static_cast<int>(cosf(a) * p1_ * depthScale);
            const int hy_ground = groundY + static_cast<int>(sinf(a) * p1_ * 0.5f * depthScale); // 影は縦に潰す

            // 腕の先端の影
            DrawOval(hx, hy_ground, shW, shH, GetColor(0, 0, 0), TRUE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        // 2. 本体の描画（空中）
        // 中心軸
        DrawCircle(groundX, drawY, CENTER_RADIUS,
            GetColor(COLOR_CENTER_R, COLOR_CENTER_G, COLOR_CENTER_B), TRUE);

        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            const float a = angle_ + (i == 0 ? 0.0f : PI);

            // 本体のハンマー座標
            const int hx = groundX + static_cast<int>(cosf(a) * p1_ * depthScale);
            const int hy = drawY + static_cast<int>(sinf(a) * p1_ * depthScale);

            // 腕（線）
            DrawLine(groundX, drawY, hx, hy,
                GetColor(COLOR_ARM_R, COLOR_ARM_G, COLOR_ARM_B), ARM_LINE_THICKNESS);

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
        // --------------------------------------------------------
        // 【上下移動トラップ（レーザー）】
        // --------------------------------------------------------
        const int w = static_cast<int>(p1_ * depthScale);
        const int h = static_cast<int>(VERTICAL_LASER_HEIGHT * depthScale);

        // 1. 地面の影を描画（レーザーの真下）
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 80);
        DrawBox(groundX - w / 2, groundY - 5, groundX + w / 2, groundY + 5, GetColor(0, 0, 0), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

        // 2. 本体（空中を浮遊するレーザー）の描画
        DrawBox(groundX - w / 2, drawY - h / 2,
            groundX + w / 2, drawY + h / 2,
            GetColor(COLOR_LASER_FILL_R, COLOR_LASER_FILL_G, COLOR_LASER_FILL_B), TRUE);

        DrawBox(groundX - w / 2, drawY - h / 2,
            groundX + w / 2, drawY + h / 2,
            GetColor(COLOR_LASER_BORDER_R, COLOR_LASER_BORDER_G, COLOR_LASER_BORDER_B), FALSE);
    }
}

bool Trap::CheckHit(float px, float py, float pr)
{
    if (type_ == TRAP_ROTATE)
    {
        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            const float a = angle_ + (i == 0 ? 0.0f : PI);
            const float hx = x_ + cosf(a) * p1_;
            const float hy = y_ + sinf(a) * p1_ + offsetY_;
            const float dx = px - hx;
            const float dy = py - hy;
            const float r = pr + p3_;
            if (dx * dx + dy * dy < r * r) return true;
        }
    }
    else if (type_ == TRAP_VERTICAL)
    {
        const float rx = x_;
        const float ry = y_ + offsetY_;
        const float rw = p1_;
        const float rh = VERTICAL_LASER_HEIGHT;

        const float left = rx - rw * HALF_SCALE;
        const float right = rx + rw * HALF_SCALE;
        const float top = ry - rh * HALF_SCALE;
        const float bottom = ry + rh * HALF_SCALE;

        float nx = px, ny = py;
        if (nx < left)   nx = left;
        if (nx > right)  nx = right;
        if (ny < top)    ny = top;
        if (ny > bottom) ny = bottom;

        const float dx = px - nx;
        const float dy = py - ny;
        if (dx * dx + dy * dy < pr * pr) return true;
    }
    return false;
}