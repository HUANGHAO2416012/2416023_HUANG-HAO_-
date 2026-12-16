#include "Trap.h"
#include "Effects.h"
#include <cmath>

// ============================================================
// 内部定数（描画用）
// ============================================================
namespace {
    constexpr int SPHERE_DIV = 20;            // 球の分割数
    constexpr int CAPSULE_DIV = 8;            // カプセルの分割数
    constexpr float TRACK_HALF_WIDTH = 220.0f;// コースの幅の半分（Stage と同じ値）

    // 線分 a→b 上で点 p に最も近い点までの距離の二乗
    float SegmentDistanceSq(VECTOR a, VECTOR b, VECTOR p)
    {
        const VECTOR ab = VSub(b, a);
        const float len2 = VDot(ab, ab);
        float t = (len2 > 0.0f) ? VDot(VSub(p, a), ab) / len2 : 0.0f;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        const VECTOR closest = VAdd(a, VScale(ab, t));
        const VECTOR d = VSub(p, closest);
        return VDot(d, d);
    }
}

// ============================================================
// コンストラクタ
// ============================================================
Trap::Trap(void)
    : type_(TRAP_PENDULUM)
    , x_(0.0f)
    , y_(0.0f)
    , p1_(0.0f)
    , p2_(0.0f)
    , p3_(0.0f)
    , angle_(0.0f)
{
}

// ============================================================
// 初期化
// ============================================================
void Trap::Init(const TrapData& data)
{
    type_ = static_cast<TrapType>(data.type);
    x_ = data.x;
    y_ = data.y;
    p1_ = data.p1;
    p2_ = data.p2;
    p3_ = data.p3;
    angle_ = data.phase; // 初期位相からスタート
}

// ============================================================
// 更新：角度（位相）を進める。穴は動かない
// ============================================================
void Trap::Update(float timeScale)
{
    if (type_ == TRAP_GAP)
    {
        return;
    }

    angle_ += p2_ * timeScale;

    // 角度を 0 ～ 2π に正規化（長時間プレイでの誤差の蓄積を防ぐ）
    if (angle_ > TWO_PI) angle_ -= TWO_PI;
    else if (angle_ < 0.0f) angle_ += TWO_PI;
}

// ============================================================
// 各罠の現在位置
// ============================================================
VECTOR Trap::GetPendulumPos(void) const
{
    // sin 波で -60度 ～ +60度 の範囲を往復し、Z 方向（左右）に揺れる
    const float swing = sinf(angle_) * PENDULUM_MAX_SWING;
    return VGet(x_, y_ - cosf(swing) * p1_, sinf(swing) * p1_);
}

float Trap::GetLaserHeight(void) const
{
    return y_ + sinf(angle_) * p3_;
}

VECTOR Trap::GetSweeperEnd(void) const
{
    // 回転軸（コース右脇）から水平に伸びるバー。angle_ = 0 でコースを横切る向き
    return VGet(x_ + sinf(angle_) * p1_, y_, SWEEPER_PIVOT_Z - cosf(angle_) * p1_);
}

// ============================================================
// 当たり判定
// ============================================================
bool Trap::CheckHit(float px, float py, float pr) const
{
    const VECTOR player = VGet(px, py, 0.0f);

    switch (type_)
    {
    case TRAP_PENDULUM:
    {
        // 球と球の判定
        const VECTOR d = VSub(player, GetPendulumPos());
        const float r = pr + p3_;
        return VDot(d, d) < r * r;
    }
    case TRAP_LASER:
    {
        // ビームは Z 方向に伸びる直線。X-Y 平面での距離で判定する
        const float dx = px - x_;
        const float dy = py - GetLaserHeight();
        const float r = pr + LASER_HIT_RADIUS;
        return dx * dx + dy * dy < r * r;
    }
    case TRAP_SWEEPER:
    {
        // バー（線分）とプレイヤー（球）の判定
        const VECTOR pivot = VGet(x_, y_, SWEEPER_PIVOT_Z);
        const float r = pr + SWEEPER_BAR_RADIUS;
        return SegmentDistanceSq(pivot, GetSweeperEnd(), player) < r * r;
    }
    case TRAP_GAP:
    default:
        // 穴は「落下」で判定するので、ここでは当たらない
        return false;
    }
}

bool Trap::IsGapAt(float x) const
{
    return type_ == TRAP_GAP && x >= x_ && x <= x_ + p1_;
}

// ============================================================
// 描画（不透明部分）
// ============================================================
void Trap::DrawSolid(float time) const
{
    switch (type_)
    {
    case TRAP_PENDULUM:
    {
        const VECTOR ball = GetPendulumPos();

        // 天井の梁（コースをまたぐ）
        DrawCube3D(VGet(x_ - 15.0f, y_ + 10.0f, -260.0f), VGet(x_ + 15.0f, y_ + 30.0f, 260.0f),
            GetColor(30, 24, 60), GetColor(0, 0, 0), TRUE);

        // 支点から球までのアーム
        DrawCapsule3D(VGet(x_, y_, 0.0f), ball, 3.0f, CAPSULE_DIV,
            GetColor(140, 140, 180), GetColor(255, 255, 255), TRUE);

        // 球本体（赤）
        DrawSphere3D(ball, p3_, SPHERE_DIV, GetColor(200, 20, 60), GetColor(255, 180, 200), TRUE);
        break;
    }
    case TRAP_LASER:
    {
        // 両脇のエミッター（柱）
        for (int side = -1; side <= 1; side += 2)
        {
            const float z = side * (LASER_HALF_WIDTH + 10.0f);
            DrawCube3D(VGet(x_ - 12.0f, 0.0f, z - 10.0f), VGet(x_ + 12.0f, LASER_POST_HEIGHT, z + 10.0f),
                GetColor(30, 24, 60), GetColor(0, 0, 0), TRUE);
        }
        // ビームの芯（白に近い赤）
        const float h = GetLaserHeight();
        SetUseLighting(FALSE);
        DrawCapsule3D(VGet(x_, h, -LASER_HALF_WIDTH), VGet(x_, h, LASER_HALF_WIDTH), 3.0f, CAPSULE_DIV,
            GetColor(255, 200, 210), GetColor(0, 0, 0), TRUE);
        SetUseLighting(TRUE);
        break;
    }
    case TRAP_SWEEPER:
    {
        // 回転軸の柱
        DrawCapsule3D(VGet(x_, 0.0f, SWEEPER_PIVOT_Z), VGet(x_, y_ + 30.0f, SWEEPER_PIVOT_Z), 22.0f, CAPSULE_DIV,
            GetColor(40, 32, 70), GetColor(120, 100, 40), TRUE);
        // バー（黄色）
        DrawCapsule3D(VGet(x_, y_, SWEEPER_PIVOT_Z), GetSweeperEnd(), SWEEPER_BAR_RADIUS, CAPSULE_DIV,
            GetColor(230, 170, 20), GetColor(255, 240, 160), TRUE);
        break;
    }
    case TRAP_GAP:
    default:
        // 穴の床は Stage がタイルを抜いて表現する
        break;
    }
    (void)time;
}

// ============================================================
// 描画（発光部分）
// ============================================================
void Trap::DrawGlow(float time) const
{
    // ゆっくり明滅させる（0.75 ～ 1.0）
    const float pulse = 0.75f + 0.25f * sinf(time * 6.0f);

    switch (type_)
    {
    case TRAP_PENDULUM:
    {
        const VECTOR ball = GetPendulumPos();
        Effects::Glow(ball, p3_ * 5.0f, 255, 30, 90, static_cast<int>(150 * pulse));
        // 梁のネオンライン
        for (float z = -240.0f; z <= 240.0f; z += 60.0f)
        {
            Effects::Glow(VGet(x_, y_ + 10.0f, z), 50.0f, 0, 200, 255, 90);
        }
        break;
    }
    case TRAP_LASER:
    {
        const float h = GetLaserHeight();
        for (float z = -LASER_HALF_WIDTH; z <= LASER_HALF_WIDTH; z += 30.0f)
        {
            Effects::Glow(VGet(x_, h, z), 70.0f, 255, 20, 60, static_cast<int>(170 * pulse));
        }
        // エミッターの光
        Effects::Glow(VGet(x_, h, -LASER_HALF_WIDTH - 10.0f), 110.0f, 255, 60, 90, 220);
        Effects::Glow(VGet(x_, h, LASER_HALF_WIDTH + 10.0f), 110.0f, 255, 60, 90, 220);
        // 柱の上のランプ
        Effects::Glow(VGet(x_, LASER_POST_HEIGHT, -LASER_HALF_WIDTH - 10.0f), 60.0f, 255, 40, 80, 160);
        Effects::Glow(VGet(x_, LASER_POST_HEIGHT, LASER_HALF_WIDTH + 10.0f), 60.0f, 255, 40, 80, 160);
        break;
    }
    case TRAP_SWEEPER:
    {
        const VECTOR pivot = VGet(x_, y_, SWEEPER_PIVOT_Z);
        const VECTOR end = GetSweeperEnd();
        // バーに沿って黄色い光を並べる
        for (int i = 0; i <= 8; i++)
        {
            const float t = static_cast<float>(i) / 8.0f;
            Effects::Glow(VAdd(pivot, VScale(VSub(end, pivot), t)), 55.0f, 255, 190, 30, 110);
        }
        Effects::Glow(end, 90.0f, 255, 220, 80, static_cast<int>(220 * pulse));
        Effects::Glow(VGet(x_, y_ + 40.0f, SWEEPER_PIVOT_Z), 80.0f, 255, 160, 0, 160);
        break;
    }
    case TRAP_GAP:
    {
        // 穴の手前と奥のふちに赤い警告ライン
        const int alpha = static_cast<int>(200 * pulse);
        for (float z = -TRACK_HALF_WIDTH; z <= TRACK_HALF_WIDTH; z += 40.0f)
        {
            Effects::Glow(VGet(x_, 2.0f, z), 55.0f, 255, 30, 70, alpha);
            Effects::Glow(VGet(x_ + p1_, 2.0f, z), 55.0f, 255, 30, 70, alpha);
        }
        break;
    }
    default:
        break;
    }
}
