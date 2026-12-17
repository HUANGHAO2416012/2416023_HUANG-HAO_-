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
    // 初期位相からスタート（0～2π に直しておく。プレスの動きは 0～2π を前提にしている）
    angle_ = fmodf(data.phase, TWO_PI);
    if (angle_ < 0.0f) angle_ += TWO_PI;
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
    case TRAP_CRUSHER:
    {
        // プレスの塊（下面 b から上）と、少し甘くしたプレイヤーの円
        const float pr2 = pr * CRUSHER_HIT_RATIO;
        return fabsf(px - x_) < p1_ + pr2 && py + pr2 > GetCrusherBottom();
    }
    case TRAP_BARRIER:
    {
        // 長方形 [x - p1, x + p1] × [0, p3] と円の判定
        float nx = px;
        if (nx < x_ - p1_) nx = x_ - p1_;
        if (nx > x_ + p1_) nx = x_ + p1_;
        float ny = py;
        if (ny < 0.0f) ny = 0.0f;
        if (ny > p3_) ny = p3_;
        const float dx = px - nx;
        const float dy = py - ny;
        return dx * dx + dy * dy < pr * pr;
    }
    case TRAP_GAP:
    case TRAP_JUMPPAD:
    default:
        // 穴は「落下」、ジャンプ台は Game::UpdatePlayer で扱うので、ここでは当たらない
        return false;
    }
}

bool Trap::IsGapAt(float x) const
{
    return type_ == TRAP_GAP && x >= x_ && x <= x_ + p1_;
}

float Trap::GetPadPower(float x) const
{
    return (type_ == TRAP_JUMPPAD && x >= x_ && x <= x_ + p1_) ? p2_ : 0.0f;
}

// ============================================================
// プレスの動き
// 1 周期を 0～1 に直して：ゆっくり上がる → 上で止まる → 一気に落ちる → 下で止まる
// ============================================================
float Trap::GetCrusherBottom(void) const
{
    const float u = angle_ / TWO_PI; // 0～1
    if (u < CRUSHER_RISE_END)
    {
        const float t = u / CRUSHER_RISE_END;
        return y_ * t * t * (3.0f - 2.0f * t); // なめらかに上がる（smoothstep）
    }
    if (u < CRUSHER_HOLD_END)
    {
        return y_;
    }
    if (u < CRUSHER_SLAM_END)
    {
        const float t = (u - CRUSHER_HOLD_END) / (CRUSHER_SLAM_END - CRUSHER_HOLD_END);
        return y_ * (1.0f - t * t); // だんだん速く落ちる
    }
    return 0.0f;
}

bool Trap::IsCrusherWarning(void) const
{
    const float u = angle_ / TWO_PI;
    return u >= CRUSHER_WARN_START && u < CRUSHER_SLAM_END;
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
    case TRAP_CRUSHER:
    {
        // 両脇の支柱
        const float top = y_ + CRUSHER_BLOCK_H + 260.0f;
        for (int side = -1; side <= 1; side += 2)
        {
            const float z = side * (TRACK_HALF_W + 20.0f);
            DrawCube3D(VGet(x_ - 16.0f, 0.0f, z - 14.0f), VGet(x_ + 16.0f, top, z + 14.0f),
                GetColor(30, 24, 60), GetColor(0, 0, 0), TRUE);
        }
        DrawCube3D(VGet(x_ - 16.0f, top, -TRACK_HALF_W - 34.0f), VGet(x_ + 16.0f, top + 24.0f, TRACK_HALF_W + 34.0f),
            GetColor(30, 24, 60), GetColor(0, 0, 0), TRUE);

        // プレスの塊と、それを吊るすシャフト
        const float b = GetCrusherBottom();
        DrawCube3D(VGet(x_ - p1_, b, -TRACK_HALF_W), VGet(x_ + p1_, b + CRUSHER_BLOCK_H, TRACK_HALF_W),
            GetColor(60, 56, 80), GetColor(140, 130, 170), TRUE);
        DrawCapsule3D(VGet(x_, b + CRUSHER_BLOCK_H, 0.0f), VGet(x_, top, 0.0f), 14.0f, CAPSULE_DIV,
            GetColor(120, 120, 150), GetColor(255, 255, 255), TRUE);

        // 黄色と黒の警告しま（塊の手前の面）
        SetUseLighting(FALSE);
        for (int i = 0; i < 6; i++)
        {
            const float z0 = -TRACK_HALF_W + i * (TRACK_HALF_W * 2.0f / 6.0f);
            const float z1 = z0 + TRACK_HALF_W / 6.0f;
            DrawCube3D(VGet(x_ - p1_ - 1.0f, b + 8.0f, z0), VGet(x_ - p1_, b + 30.0f, z1),
                GetColor(240, 200, 30), GetColor(0, 0, 0), TRUE);
        }
        SetUseLighting(TRUE);
        break;
    }
    case TRAP_BARRIER:
    {
        // 低い壁（本体は暗く、上のふちがマゼンタに光る）
        DrawCube3D(VGet(x_ - p1_, 0.0f, -TRACK_HALF_W), VGet(x_ + p1_, p3_, TRACK_HALF_W),
            GetColor(40, 20, 60), GetColor(120, 60, 140), TRUE);
        SetUseLighting(FALSE);
        DrawLine3D(VGet(x_ - p1_ - 1.0f, p3_, -TRACK_HALF_W), VGet(x_ - p1_ - 1.0f, p3_, TRACK_HALF_W), GetColor(255, 43, 214));
        DrawLine3D(VGet(x_ - p1_ - 1.0f, p3_ * 0.5f, -TRACK_HALF_W), VGet(x_ - p1_ - 1.0f, p3_ * 0.5f, TRACK_HALF_W), GetColor(120, 20, 110));
        SetUseLighting(TRUE);
        break;
    }
    case TRAP_JUMPPAD:
    {
        // 床より少し高い緑の板
        DrawCube3D(VGet(x_, 0.0f, -TRACK_HALF_W + 40.0f), VGet(x_ + p1_, 4.0f, TRACK_HALF_W - 40.0f),
            GetColor(20, 70, 50), GetColor(80, 255, 160), TRUE);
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
    case TRAP_CRUSHER:
    {
        const float b = GetCrusherBottom();
        // 塊の下のふちの赤いランプ（落ちる直前は速く点滅）
        const bool warn = IsCrusherWarning();
        const bool lampOn = !warn || fmodf(time, 0.16f) < 0.08f;
        if (lampOn)
        {
            for (float z = -TRACK_HALF_W + 20.0f; z <= TRACK_HALF_W - 20.0f; z += 45.0f)
            {
                Effects::Glow(VGet(x_ - p1_, b + 4.0f, z), warn ? 70.0f : 40.0f, 255, 30, 40, warn ? 230 : 120);
            }
        }
        // 床の危険エリアのふち
        for (float z = -TRACK_HALF_W; z <= TRACK_HALF_W; z += 47.0f)
        {
            Effects::Glow(VGet(x_ - p1_, 2.0f, z), 40.0f, 255, 160, 0, static_cast<int>(120 * pulse));
            Effects::Glow(VGet(x_ + p1_, 2.0f, z), 40.0f, 255, 160, 0, static_cast<int>(120 * pulse));
        }
        break;
    }
    case TRAP_BARRIER:
    {
        for (float z = -TRACK_HALF_W; z <= TRACK_HALF_W; z += 30.0f)
        {
            Effects::Glow(VGet(x_ - p1_, p3_, z), 50.0f, 255, 43, 214, static_cast<int>(150 * pulse));
        }
        break;
    }
    case TRAP_JUMPPAD:
    {
        // 前に流れる「＞」の矢印（3 本）
        const float flow = fmodf(time * 1.5f, 1.0f);
        for (int k = 0; k < 3; k++)
        {
            float u = (k + flow) / 3.0f; // 0～1 を台の上で流す
            const float ax = x_ + p1_ * (0.15f + 0.7f * u);
            const int alpha = static_cast<int>(220 * sinf(u * PI));
            for (int i = -3; i <= 3; i++)
            {
                const float z = i * 30.0f;
                const float x = ax - fabsf(static_cast<float>(i)) * 10.0f;
                Effects::Glow(VGet(x, 6.0f, z), 40.0f, 80, 255, 160, alpha);
            }
        }
        Effects::Glow(VGet(x_ + p1_ * 0.5f, 10.0f, 0.0f), p1_ * 2.5f, 40, 255, 140, static_cast<int>(70 * pulse));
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
