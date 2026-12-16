#include "Effects.h"
#include "Config.h"
#include <cmath>

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
Effects::Particle Effects::s_particles[Effects::MAX_PARTICLES] = {};
VECTOR Effects::s_trail[Effects::TRAIL_LENGTH] = {};
int    Effects::s_trailCount = 0;

int Effects::s_glowHandle = -1;
int Effects::s_vignetteHandle = -1;

float Effects::s_flash = 0.0f;
int   Effects::s_flashR = 255;
int   Effects::s_flashG = 255;
int   Effects::s_flashB = 255;
float Effects::s_shake = 0.0f;
float Effects::s_glitch = 0.0f;
int   Effects::s_frame = 0;
float Effects::s_fadeStartX = 1.0e9f;
float Effects::s_fadeEndX = 2.0e9f;

// ============================================================
// 内部定数
// ============================================================
namespace {
    constexpr float FRAME_SEC = 1.0f / 60.0f;      // 1 更新あたりの秒数
    constexpr float PARTICLE_GRAVITY = 0.45f;      // パーティクルの重力
    constexpr float PARTICLE_DRAG = 0.965f;        // パーティクルの空気抵抗
    constexpr float FLASH_DECAY = 0.06f;           // フラッシュが消える速さ
    constexpr float SHAKE_DECAY = 0.86f;           // 揺れが収まる速さ
    constexpr int   SCANLINE_STEP = 3;             // 走査線の間隔（ピクセル）
    constexpr int   SCANLINE_ALPHA = 38;           // 走査線の濃さ

    // -1.0 ～ 1.0 の乱数
    float RandSigned(void)
    {
        return static_cast<float>(GetRand(2000) - 1000) / 1000.0f;
    }
}

// ============================================================
// 初期化
// ============================================================
void Effects::Init(void)
{
    s_glowHandle = LoadGraph("Data/Effect/glow.png");
    s_vignetteHandle = LoadGraph("Data/Effect/vignette.png");
    Reset();
}

void Effects::Reset(void)
{
    for (auto& p : s_particles)
    {
        p.active = false;
    }
    s_trailCount = 0;
    s_flash = 0.0f;
    s_shake = 0.0f;
    s_glitch = 0.0f;
}

// ============================================================
// 更新
// ============================================================
void Effects::Update(float timeScale)
{
    s_frame++;

    // パーティクルは時間減速の影響を受ける（世界と一緒にゆっくりになる）
    for (auto& p : s_particles)
    {
        if (!p.active) continue;

        p.pos = VAdd(p.pos, VScale(p.vel, timeScale));
        if (p.gravity) p.vel.y -= PARTICLE_GRAVITY * timeScale;
        p.vel = VScale(p.vel, powf(PARTICLE_DRAG, timeScale));

        p.life -= FRAME_SEC * timeScale;
        if (p.life <= 0.0f) p.active = false;
    }

    // 画面演出は実時間で減衰させる
    if (s_flash > 0.0f) s_flash -= FLASH_DECAY;
    if (s_flash < 0.0f) s_flash = 0.0f;
    s_shake *= SHAKE_DECAY;
    if (s_shake < 0.1f) s_shake = 0.0f;
    if (s_glitch > 0.0f) s_glitch -= FRAME_SEC;
}

// ============================================================
// パーティクル
// ============================================================
void Effects::Burst(VECTOR pos, int count, int r, int g, int b,
    float speed, float size, float life, bool gravity)
{
    int spawned = 0;
    for (auto& p : s_particles)
    {
        if (spawned >= count) break;
        if (p.active) continue;

        // ランダムな方向（球面上に均等ではないが、見た目には十分）
        VECTOR dir = VGet(RandSigned(), RandSigned(), RandSigned());
        const float len = VSize(dir);
        dir = (len > 0.001f) ? VScale(dir, 1.0f / len) : VGet(0.0f, 1.0f, 0.0f);
        const float s = speed * (0.4f + 0.6f * static_cast<float>(GetRand(1000)) / 1000.0f);

        p.pos = pos;
        p.vel = VScale(dir, s);
        p.maxLife = life * (0.6f + 0.4f * static_cast<float>(GetRand(1000)) / 1000.0f);
        p.life = p.maxLife;
        p.size = size * (0.6f + 0.8f * static_cast<float>(GetRand(1000)) / 1000.0f);
        p.r = r;
        p.g = g;
        p.b = b;
        p.gravity = gravity;
        p.active = true;
        spawned++;
    }
}

// ============================================================
// 軌跡
// ============================================================
void Effects::PushTrail(VECTOR pos)
{
    // 古いものを 1 つずつ後ろにずらし、先頭に最新の位置を入れる
    for (int i = TRAIL_LENGTH - 1; i > 0; i--)
    {
        s_trail[i] = s_trail[i - 1];
    }
    s_trail[0] = pos;
    if (s_trailCount < TRAIL_LENGTH) s_trailCount++;
}

void Effects::ClearTrail(void)
{
    s_trailCount = 0;
}

// ============================================================
// 発光スプライト
// ============================================================
void Effects::BeginGlow(void)
{
    SetWriteZBuffer3D(FALSE); // 透明な部分が他の物を隠さないように
    SetFogEnable(FALSE);      // 加算合成にフォグ色が足されて白っぽくなるのを防ぐ
}

void Effects::EndGlow(void)
{
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    SetDrawBright(255, 255, 255);
    SetWriteZBuffer3D(TRUE);
}

void Effects::SetGlowFade(float startX, float endX)
{
    s_fadeStartX = startX;
    s_fadeEndX = endX;
}

float Effects::GetGlowFade(float x)
{
    if (x <= s_fadeStartX) return 1.0f;
    if (x >= s_fadeEndX) return 0.0f;
    return 1.0f - (x - s_fadeStartX) / (s_fadeEndX - s_fadeStartX);
}

void Effects::Glow(VECTOR pos, float size, int r, int g, int b, int alpha)
{
    alpha = static_cast<int>(alpha * GetGlowFade(pos.x));
    if (s_glowHandle == -1 || alpha <= 0) return;

    SetDrawBlendMode(DX_BLENDMODE_ADD, alpha > 255 ? 255 : alpha);
    SetDrawBright(r, g, b);
    DrawBillboard3D(pos, 0.5f, 0.5f, size, 0.0f, s_glowHandle, TRUE);
}

void Effects::DrawParticlesAndTrail(void)
{
    // 軌跡：古いほど小さく・薄く、色はマゼンタ → シアン
    // （すぐ後ろの数個はボールの手前に重なって中の猫が見えにくくなるので描かない）
    for (int i = s_trailCount - 1; i >= TRAIL_SKIP; i--)
    {
        const float t = 1.0f - static_cast<float>(i) / static_cast<float>(TRAIL_LENGTH);
        const int r = static_cast<int>(255 * (1.0f - t));
        const int g = static_cast<int>(60 + 170 * t);
        Glow(s_trail[i], 20.0f + 45.0f * t, r, g, 255, static_cast<int>(120 * t));
    }

    // パーティクル：寿命に応じて小さく・薄くなる
    for (const auto& p : s_particles)
    {
        if (!p.active) continue;
        const float t = p.life / p.maxLife;
        Glow(p.pos, p.size * (0.4f + 0.6f * t), p.r, p.g, p.b, static_cast<int>(255 * t));
    }
}

// ============================================================
// 画面演出
// ============================================================
void Effects::Flash(int r, int g, int b, float strength)
{
    s_flashR = r;
    s_flashG = g;
    s_flashB = b;
    if (strength > s_flash) s_flash = strength;
}

void Effects::Shake(float amount)
{
    if (amount > s_shake) s_shake = amount;
}

void Effects::Glitch(float duration)
{
    if (duration > s_glitch) s_glitch = duration;
}

VECTOR Effects::GetShakeOffset(void)
{
    if (s_shake <= 0.0f) return VGet(0.0f, 0.0f, 0.0f);
    return VGet(RandSigned() * s_shake, RandSigned() * s_shake, RandSigned() * s_shake);
}

void Effects::DrawScanlines(void)
{
    const int w = static_cast<int>(Config::SCREEN_W);
    const int h = static_cast<int>(Config::SCREEN_H);

    // 四隅を暗くする
    if (s_vignetteHandle != -1)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255);
        DrawExtendGraph(0, 0, w, h, s_vignetteHandle, TRUE);
    }

    // 走査線（ブラウン管風）
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, SCANLINE_ALPHA);
    const unsigned int black = GetColor(0, 0, 0);
    for (int y = 0; y < h; y += SCANLINE_STEP)
    {
        DrawBox(0, y, w, y + 1, black, TRUE);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void Effects::DrawScreenEffects(float slowAmount)
{
    const int w = static_cast<int>(Config::SCREEN_W);
    const int h = static_cast<int>(Config::SCREEN_H);

    // ---- 時間減速中：画面を青緑に染め、四隅をさらに暗くする ----
    if (slowAmount > 0.01f)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(70 * slowAmount));
        DrawBox(0, 0, w, h, GetColor(0, 20, 40), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_ADD, static_cast<int>(28 * slowAmount));
        DrawBox(0, 0, w, h, GetColor(0, 200, 255), TRUE);
        if (s_vignetteHandle != -1)
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(200 * slowAmount));
            DrawExtendGraph(0, 0, w, h, s_vignetteHandle, TRUE);
        }
    }

    // ---- グリッチ：横にずれた色付きの帯をランダムに描く ----
    if (s_glitch > 0.0f)
    {
        const int bars = 6 + GetRand(8);
        for (int i = 0; i < bars; i++)
        {
            const int y = GetRand(h);
            const int bh = 2 + GetRand(28);
            const int x = GetRand(w / 2) - w / 4;
            const bool magenta = (GetRand(1) == 0);
            SetDrawBlendMode(DX_BLENDMODE_ADD, 60 + GetRand(90));
            DrawBox(x, y, x + w / 2 + GetRand(w / 2), y + bh,
                magenta ? GetColor(255, 30, 200) : GetColor(0, 220, 255), TRUE);
        }
    }

    // ---- フラッシュ ----
    if (s_flash > 0.0f)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(255 * s_flash));
        DrawBox(0, 0, w, h, GetColor(s_flashR, s_flashG, s_flashB), TRUE);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}
