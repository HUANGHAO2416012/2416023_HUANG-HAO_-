#include "Portal.h"
#include "Effects.h"
#include <cmath>

// ============================================================
// 内部定数
// ============================================================
namespace {
    constexpr int   RING_POINTS = 28;    // 光の輪を構成する光の数
    constexpr float RING_SPIN = 1.6f;    // 光の輪の回転速度（ラジアン/秒）
    constexpr float PILLAR_HALF = 18.0f; // 柱の太さの半分
}

// ============================================================
// 不透明部分：2 本の柱と上の梁
// ============================================================
void Portal::DrawSolid(float time) const
{
    const unsigned int body = GetColor(30, 24, 64);
    const unsigned int spec = GetColor(80, 60, 160);

    for (int side = -1; side <= 1; side += 2)
    {
        const float z = side * PILLAR_Z;
        DrawCube3D(VGet(x_ - PILLAR_HALF, 0.0f, z - PILLAR_HALF),
            VGet(x_ + PILLAR_HALF, HEIGHT, z + PILLAR_HALF), body, spec, TRUE);
    }
    DrawCube3D(VGet(x_ - PILLAR_HALF, HEIGHT, -PILLAR_Z - PILLAR_HALF),
        VGet(x_ + PILLAR_HALF, HEIGHT + 30.0f, PILLAR_Z + PILLAR_HALF), body, spec, TRUE);

    // 柱の内側のネオン線
    SetUseLighting(FALSE);
    for (int side = -1; side <= 1; side += 2)
    {
        const float z = side * (PILLAR_Z - PILLAR_HALF - 1.0f);
        DrawLine3D(VGet(x_, 0.0f, z), VGet(x_, HEIGHT, z), GetColor(0, 229, 255));
    }
    SetUseLighting(TRUE);
    (void)time;
}

// ============================================================
// 発光部分：回転する楕円の光の輪 + 中心の光 + 柱のネオン
// ============================================================
void Portal::DrawGlow(float time) const
{
    // 中心の大きな光（脈打つ）
    const float pulse = 0.8f + 0.2f * sinf(time * 4.0f);
    Effects::Glow(VGet(x_, RING_CENTER_Y, 0.0f), 420.0f * pulse, 120, 40, 255, 120);
    Effects::Glow(VGet(x_, RING_CENTER_Y, 0.0f), 180.0f, 200, 220, 255, 140);

    // 回転する光の輪（シアンとマゼンタが交互）
    for (int i = 0; i < RING_POINTS; i++)
    {
        const float a = time * RING_SPIN + static_cast<float>(i) / RING_POINTS * 6.2831853f;
        const VECTOR p = VGet(x_, RING_CENTER_Y + sinf(a) * RING_RADIUS_Y, cosf(a) * RING_RADIUS_Z);
        const bool cyan = (i % 2 == 0);
        Effects::Glow(p, 70.0f, cyan ? 0 : 255, cyan ? 229 : 43, cyan ? 255 : 214, 200);
    }

    // 柱に沿った光
    for (int side = -1; side <= 1; side += 2)
    {
        for (float y = 20.0f; y <= HEIGHT; y += 40.0f)
        {
            Effects::Glow(VGet(x_, y, side * (PILLAR_Z - PILLAR_HALF)), 60.0f, 0, 200, 255, 90);
        }
    }
}
