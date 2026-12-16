#include "CatBall.h"
#include "Effects.h"
#include <cmath>

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
int CatBall::s_rimHandle = -1;

// ============================================================
// 内部定数・ヘルパー
// ============================================================
namespace {
    constexpr int   SPHERE_DIV = 14;   // 猫のパーツの球の分割数
    constexpr int   CONE_DIV = 10;     // 耳（円すい）の分割数
    constexpr int   CAPSULE_DIV = 6;   // しっぽ（カプセル）の分割数
    constexpr float TWO_PI = 6.28318530718f;

    // ---- 光の輪 ----
    constexpr int RING_DOTS = 20;      // 縦の輪（転がる方向）の光の数
    constexpr float DOT_SIZE = 0.16f;  // 光の大きさ（半径に対する比率）
    constexpr int GLASS_ALPHA = 26;    // ガラスの濃さ（0～255。小さいほど透明）

    // ---- 猫の動き ----
    constexpr float RUN_BOB_SPEED = 14.0f;  // 走りの弾みの速さ
    constexpr float RUN_BOB_HEIGHT = 1.2f;  // 走りの弾みの高さ
    constexpr float INERTIA_RATIO = 0.25f;  // ジャンプの勢いで猫がずれる量（速度に対する比率）
    constexpr float INERTIA_MAX = 4.0f;     // そのずれの最大値
    constexpr float TAIL_SWING_SPEED = 4.0f;// しっぽを振る速さ
    constexpr float TAIL_SWING = 6.0f;      // しっぽを振る幅

    // 猫のローカル座標（BASE_RADIUS = 35 のボールの中心が原点、-X がカメラの方向）を
    // ワールド座標に変換する
    struct CatSpace
    {
        VECTOR origin; // 猫の原点（ボールの中心 + 弾み）
        float  k;      // 拡大率（実際の半径 ÷ BASE_RADIUS）

        VECTOR P(float x, float y, float z) const
        {
            return VGet(origin.x + x * k, origin.y + y * k, origin.z + z * k);
        }
        float R(float r) const { return r * k; }
    };
}

// ============================================================
// 初期化
// ============================================================
void CatBall::Init(void)
{
    s_rimHandle = LoadGraph("Data/Player/orb_rim.png");
}

// ============================================================
// 猫（不透明）
// ============================================================
void CatBall::DrawCat(const Pose& pose)
{
    // ---- 動き：走りの弾み + ジャンプの慣性 ----
    float offsetY = 0.0f;
    if (pose.grounded)
    {
        offsetY += fabsf(sinf(pose.time * RUN_BOB_SPEED)) * RUN_BOB_HEIGHT;
    }
    float inertia = -pose.vy * INERTIA_RATIO; // 上昇中は沈み、落下中は浮く
    if (inertia > INERTIA_MAX) inertia = INERTIA_MAX;
    if (inertia < -INERTIA_MAX) inertia = -INERTIA_MAX;
    offsetY += inertia;

    CatSpace c;
    c.k = pose.radius / BASE_RADIUS;
    c.origin = VGet(pose.center.x, pose.center.y + offsetY * c.k, pose.center.z);

    // ---- 色 ----
    const unsigned int orange = GetColor(240, 150, 60);
    const unsigned int orangeDark = GetColor(200, 105, 35);
    const unsigned int cream = GetColor(255, 236, 214);
    const unsigned int pink = GetColor(255, 140, 170);
    const unsigned int eye = GetColor(25, 20, 30);
    const unsigned int white = GetColor(255, 255, 255);
    const unsigned int spec = GetColor(60, 50, 40);
    const unsigned int noSpec = GetColor(0, 0, 0);

    // ---- しっぽ（後ろで左右に揺れる） ----
    const float sway = sinf(pose.time * TAIL_SWING_SPEED) * TAIL_SWING;
    const VECTOR t0 = c.P(9.0f, -17.0f, 0.0f);
    const VECTOR t1 = c.P(15.0f, -12.0f, sway * 0.5f);
    const VECTOR t2 = c.P(17.0f, -3.0f, sway);
    const VECTOR t3 = c.P(14.0f, 5.0f, sway * 1.3f);
    DrawCapsule3D(t0, t1, c.R(2.8f), CAPSULE_DIV, orange, spec, TRUE);
    DrawCapsule3D(t1, t2, c.R(2.6f), CAPSULE_DIV, orange, spec, TRUE);
    DrawCapsule3D(t2, t3, c.R(2.5f), CAPSULE_DIV, orangeDark, spec, TRUE);

    // ---- 胴体（座った姿勢） ----
    DrawSphere3D(c.P(1.0f, -11.0f, 0.0f), c.R(11.5f), SPHERE_DIV, orange, spec, TRUE);      // おなか・腰
    DrawSphere3D(c.P(2.0f, -19.0f, 7.0f), c.R(5.0f), SPHERE_DIV, orange, spec, TRUE);       // 後ろ足（左）
    DrawSphere3D(c.P(2.0f, -19.0f, -7.0f), c.R(5.0f), SPHERE_DIV, orange, spec, TRUE);      // 後ろ足（右）
    DrawSphere3D(c.P(-1.0f, -3.0f, 0.0f), c.R(9.0f), SPHERE_DIV, orange, spec, TRUE);       // 胸
    DrawSphere3D(c.P(-5.5f, -5.0f, 0.0f), c.R(6.0f), SPHERE_DIV, cream, spec, TRUE);        // 胸の白い毛
    DrawSphere3D(c.P(-8.5f, -20.0f, 4.2f), c.R(3.2f), SPHERE_DIV, cream, spec, TRUE);       // 前足（左）
    DrawSphere3D(c.P(-8.5f, -20.0f, -4.2f), c.R(3.2f), SPHERE_DIV, cream, spec, TRUE);      // 前足（右）

    // ---- 頭 ----
    DrawSphere3D(c.P(-1.0f, 9.0f, 0.0f), c.R(10.0f), SPHERE_DIV, orange, spec, TRUE);
    DrawSphere3D(c.P(-7.2f, 6.0f, 2.6f), c.R(4.5f), SPHERE_DIV, cream, spec, TRUE);         // ほっぺ（左）
    DrawSphere3D(c.P(-7.2f, 6.0f, -2.6f), c.R(4.5f), SPHERE_DIV, cream, spec, TRUE);        // ほっぺ（右）

    // 額のしま模様
    DrawSphere3D(c.P(-6.0f, 15.0f, 0.0f), c.R(2.0f), SPHERE_DIV, orangeDark, noSpec, TRUE);
    DrawSphere3D(c.P(-5.0f, 15.5f, 3.0f), c.R(1.6f), SPHERE_DIV, orangeDark, noSpec, TRUE);
    DrawSphere3D(c.P(-5.0f, 15.5f, -3.0f), c.R(1.6f), SPHERE_DIV, orangeDark, noSpec, TRUE);

    // 耳（外側はオレンジ、内側はピンク）
    for (int side = -1; side <= 1; side += 2)
    {
        const float z = static_cast<float>(side);
        DrawCone3D(c.P(1.0f, 23.5f, 8.0f * z), c.P(0.0f, 15.5f, 5.8f * z), c.R(4.0f), CONE_DIV, orange, spec, TRUE);
        DrawCone3D(c.P(-0.8f, 21.5f, 7.4f * z), c.P(-1.6f, 16.0f, 5.8f * z), c.R(2.4f), CONE_DIV, pink, noSpec, TRUE);
    }

    // 目（黒目 + 光）と鼻
    for (int side = -1; side <= 1; side += 2)
    {
        const float z = static_cast<float>(side);
        DrawSphere3D(c.P(-8.6f, 10.5f, 3.9f * z), c.R(2.1f), SPHERE_DIV, eye, GetColor(120, 120, 140), TRUE);
        DrawSphere3D(c.P(-10.4f, 11.4f, 3.4f * z), c.R(0.75f), 8, white, noSpec, TRUE);
    }
    DrawSphere3D(c.P(-10.6f, 7.8f, 0.0f), c.R(1.2f), 8, pink, noSpec, TRUE);

    // ひげ
    SetUseLighting(FALSE);
    for (int side = -1; side <= 1; side += 2)
    {
        const float z = static_cast<float>(side);
        for (int i = 0; i < 3; i++)
        {
            const float dy = 1.8f - i * 1.8f;
            DrawLine3D(c.P(-10.0f, 7.0f, 3.0f * z), c.P(-10.8f, 7.0f + dy, 12.0f * z), white);
        }
    }
    SetUseLighting(TRUE);
}

// ============================================================
// ガラス球（半透明）と光の輪
// ============================================================
void CatBall::DrawGlass(const Pose& pose)
{
    const VECTOR c = pose.center;
    const float r = pose.radius;

    SetWriteZBuffer3D(FALSE);
    SetFogEnable(FALSE);

    // ---- うっすら水色のガラス ----
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, GLASS_ALPHA);
    DrawSphere3D(c, r, 24, GetColor(150, 220, 255), GetColor(255, 255, 255), TRUE);

    // ---- 光の輪：転がる向き（X-Y 平面に直交する縦の輪）にシアンの光 ----
    // 輪の向きを転がった角度だけ回すことで、ボールが回転しているように見せる
    const float roll = -pose.roll; // +X へ進むと、Z 軸まわりに時計回り
    for (int ring = 0; ring < 2; ring++)
    {
        const float a = roll + ring * (TWO_PI * 0.25f);
        const VECTOR u = VGet(cosf(a), sinf(a), 0.0f);
        for (int i = 0; i < RING_DOTS; i++)
        {
            const float t = TWO_PI * i / RING_DOTS;
            const VECTOR p = VAdd(c, VAdd(VScale(u, cosf(t) * r), VGet(0.0f, 0.0f, sinf(t) * r)));
            if (ring == 0) Effects::Glow(p, r * DOT_SIZE, 0, 229, 255, 120);
            else           Effects::Glow(p, r * DOT_SIZE * 0.8f, 255, 43, 214, 90);
        }
    }

    // ---- ふちの反射とハイライト（カメラを向く板） ----
    if (s_rimHandle != -1)
    {
        SetDrawBlendMode(DX_BLENDMODE_ADD, 190);
        SetDrawBright(190, 235, 255);
        DrawBillboard3D(c, 0.5f, 0.5f, r * 2.12f, 0.0f, s_rimHandle, TRUE);
    }

    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    SetDrawBright(255, 255, 255);
    SetWriteZBuffer3D(TRUE);
}
