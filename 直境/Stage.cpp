#include "Stage.h"
#include "Config.h"
#include "Effects.h"
#include <cmath>
#include <cstdint>

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
int Stage::s_skyHandle = -1;
int Stage::s_buildingHandle = -1;
int Stage::s_signHandle = -1;
std::vector<VERTEX3D> Stage::s_vertices;

// ============================================================
// 内部定数・ヘルパー
// ============================================================
namespace {
    // ---- 都市 ----
    constexpr float CITY_SLOT = 260.0f;        // ビルを並べる間隔（X 方向）
    constexpr int   CITY_ROWS = 3;             // コースの片側に並ぶビルの列数
    constexpr float CITY_BASE_Y = -900.0f;     // ビルの根元の高さ（コースは高架）
    constexpr float TEXEL_WORLD = 1.7f;        // 壁テクスチャ 1 ピクセルあたりのワールド長さ
    constexpr int   SIGN_KINDS = 4;            // 看板の種類（signs.png の列数）

    // ---- 地面 ----
    constexpr float GROUND_Y = -900.0f;        // 地面の高さ
    constexpr float GROUND_GRID = 250.0f;      // 地面のグリッド間隔
    constexpr float GROUND_HALF = 3000.0f;     // 地面のグリッドを描く左右の範囲

    // ---- 空飛ぶ車 ----
    constexpr int   CAR_COUNT = 18;

    // ---- フォグの色（sky.png の地平線付近と合わせる） ----
    constexpr int FOG_R = 40, FOG_G = 12, FOG_B = 60;

    // 整数 i と種 salt から 0.0 ～ 1.0 の疑似乱数を作る（同じ入力なら毎回同じ値）
    float Hash01(int i, int salt)
    {
        uint32_t h = static_cast<uint32_t>(i) * 374761393u + static_cast<uint32_t>(salt) * 668265263u;
        h = (h ^ (h >> 13)) * 1274126177u;
        h ^= h >> 16;
        return static_cast<float>(h & 0xFFFFFF) / static_cast<float>(0xFFFFFF);
    }

    // X 座標が穴の上かどうか
    bool IsGap(float x, const std::vector<Trap>& traps)
    {
        for (const auto& t : traps)
        {
            if (t.IsGapAt(x)) return true;
        }
        return false;
    }

    // 区間 [a, b] から穴を取り除いた区間を順に fn(a2, b2) で受け取る
    template <typename Fn>
    void ForEachSolidSpan(float a, float b, const std::vector<Trap>& traps, Fn fn)
    {
        float cur = a;
        while (cur < b)
        {
            // cur 以降で最初に始まる穴を探す
            float gapStart = b;
            float gapEnd = b;
            bool insideGap = false;
            for (const auto& t : traps)
            {
                if (t.GetType() != TRAP_GAP) continue;
                if (t.GetX() <= cur && t.GetGapEnd() > cur)
                {
                    insideGap = true;
                    gapEnd = t.GetGapEnd();
                    break;
                }
                if (t.GetX() > cur && t.GetX() < gapStart)
                {
                    gapStart = t.GetX();
                    gapEnd = t.GetGapEnd();
                }
            }

            if (insideGap)
            {
                cur = gapEnd; // 穴の中から始まる場合は穴の終わりまで飛ばす
                continue;
            }
            fn(cur, gapStart < b ? gapStart : b);
            cur = gapEnd;
        }
    }

    // ビル 1 棟分の形（スロット番号 i・左右 side・列 row から毎回同じ形が求まる）
    struct Building
    {
        bool  exists;  // false = 空き地
        int   seed;    // このビル専用の乱数の種
        float x0, x1;  // X 方向の範囲
        float zNear;   // コース中央から、コース側の壁までの距離
        float depth;   // 奥行き
        float top;     // 屋上の高さ
    };

    Building GetBuilding(int i, int side, int row)
    {
        static const float TOP_MIN[CITY_ROWS] = { 80.0f, 400.0f, 800.0f };
        static const float TOP_RANGE[CITY_ROWS] = { 650.0f, 1100.0f, 1400.0f };

        Building b;
        b.seed = i * 8 + (side + 1) * 2 + row * 16;
        b.exists = Hash01(b.seed, 1) >= 0.12f; // たまに空き地にする
        const float width = 120.0f + 130.0f * Hash01(b.seed, 2);
        b.depth = 150.0f + 220.0f * Hash01(b.seed, 3);
        b.zNear = 640.0f + row * 560.0f + 120.0f * Hash01(b.seed, 4);
        b.top = TOP_MIN[row] + TOP_RANGE[row] * Hash01(b.seed, 5);
        b.x0 = i * CITY_SLOT + (CITY_SLOT - width) * Hash01(b.seed, 6);
        b.x1 = b.x0 + width;
        return b;
    }

    COLOR_U8 ScaleColor(COLOR_U8 c, float k)
    {
        return GetColorU8(static_cast<int>(c.r * k), static_cast<int>(c.g * k),
            static_cast<int>(c.b * k), c.a);
    }
}

// ============================================================
// 初期化
// ============================================================
void Stage::Init(void)
{
    s_skyHandle = LoadGraph("Data/Stage/sky.png");
    s_buildingHandle = LoadGraph("Data/Stage/building.png");
    s_signHandle = LoadGraph("Data/Stage/signs.png");
    s_vertices.reserve(4096);
}

// ============================================================
// 夜空
// ============================================================
void Stage::DrawSky(void)
{
    if (s_skyHandle == -1)
    {
        DrawBox(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H),
            GetColor(FOG_R, FOG_G, FOG_B), TRUE);
        return;
    }
    DrawExtendGraph(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H),
        s_skyHandle, FALSE);
}

// ============================================================
// カメラ
// ============================================================
void Stage::SetupCamera(float focusX, float slowAmount, VECTOR shake)
{
    const VECTOR camPos = VAdd(VGet(focusX - CAMERA_BACK, CAMERA_HEIGHT, 0.0f), shake);
    const VECTOR target = VAdd(VGet(focusX + CAMERA_LOOK_AHEAD, CAMERA_LOOK_HEIGHT, 0.0f), shake);
    SetCameraNearFar(10.0f, FOG_END + 1500.0f);
    const float fovDeg = FOV_NORMAL + (FOV_SLOW - FOV_NORMAL) * slowAmount;
    SetupCamera_Perspective(fovDeg * DX_PI_F / 180.0f);
    SetCameraPositionAndTarget_UpVecY(camPos, target);

    // 遠くの発光を薄くする（加算合成の光にはフォグが効かないため）
    Effects::SetGlowFade(focusX + FOG_START, focusX + FOG_END);
}

// ============================================================
// 3D 描画の開始・終了
// ============================================================
void Stage::BeginWorld(void)
{
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);
    ClearDrawScreenZBuffer();

    // ライト：カメラの後ろ上から前方へ（カメラ側を向いた面が明るくなる）
    SetLightDirection(VGet(0.5f, -0.8f, 0.35f));
    SetGlobalAmbientLight(GetColorF(0.30f, 0.26f, 0.40f, 1.0f));

    SetFogEnable(TRUE);
    SetFogColor(FOG_R, FOG_G, FOG_B);
    SetFogStartEnd(FOG_START, FOG_END);
    SetTextureAddressMode(DX_TEXADDRESS_WRAP);
}

void Stage::EndWorld(void)
{
    SetFogEnable(FALSE);
    SetUseLighting(TRUE);
    SetWriteZBuffer3D(TRUE);
    SetUseZBuffer3D(FALSE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    SetDrawBright(255, 255, 255);
}

// ============================================================
// 不透明物体
// ============================================================
void Stage::DrawSolid(float focusX, float time, const std::vector<Trap>& traps)
{
    DrawGround(focusX);
    DrawBuildings(focusX);
    DrawTrack(focusX, traps);
    (void)time;
}

// ---- はるか下の地面（マゼンタのグリッド） ----
void Stage::DrawGround(float focusX)
{
    const float x0 = focusX - DRAW_BEHIND;
    const float x1 = focusX + DRAW_AHEAD;
    const unsigned int col = GetColor(150, 20, 140);

    for (float z = -GROUND_HALF; z <= GROUND_HALF; z += GROUND_GRID)
    {
        DrawLine3D(VGet(x0, GROUND_Y, z), VGet(x1, GROUND_Y, z), col);
    }
    const float first = floorf(x0 / GROUND_GRID) * GROUND_GRID;
    for (float x = first; x <= x1; x += GROUND_GRID)
    {
        DrawLine3D(VGet(x, GROUND_Y, -GROUND_HALF), VGet(x, GROUND_Y, GROUND_HALF), col);
    }
}

// ---- 四角形 1 枚分の頂点（三角形 2 枚）をバッファに追加する ----
void Stage::AddQuad(VECTOR p0, VECTOR p1, VECTOR p2, VECTOR p3,
    float u0, float v0, float u1, float v1, COLOR_U8 color)
{
    // p0:左下 p1:右下 p2:右上 p3:左上
    VERTEX3D v[4];
    const VECTOR pos[4] = { p0, p1, p2, p3 };
    const float us[4] = { u0, u1, u1, u0 };
    const float vs[4] = { v1, v1, v0, v0 };
    for (int i = 0; i < 4; i++)
    {
        v[i].pos = pos[i];
        v[i].norm = VGet(0.0f, 1.0f, 0.0f);
        v[i].dif = color;
        v[i].spc = GetColorU8(0, 0, 0, 0);
        v[i].u = us[i];
        v[i].v = vs[i];
        v[i].su = 0.0f;
        v[i].sv = 0.0f;
    }
    s_vertices.push_back(v[0]);
    s_vertices.push_back(v[1]);
    s_vertices.push_back(v[2]);
    s_vertices.push_back(v[0]);
    s_vertices.push_back(v[2]);
    s_vertices.push_back(v[3]);
}

// ---- コース両側のビル群 ----
void Stage::DrawBuildings(float focusX)
{
    s_vertices.clear();

    const int first = static_cast<int>(floorf((focusX - DRAW_BEHIND) / CITY_SLOT));
    const int last = static_cast<int>(floorf((focusX + DRAW_AHEAD) / CITY_SLOT));

    // 壁の色合い（テクスチャに掛け合わせる）
    const COLOR_U8 tints[4] = {
        GetColorU8(255, 255, 255, 255),
        GetColorU8(190, 220, 255, 255),
        GetColorU8(255, 200, 240, 255),
        GetColorU8(220, 200, 255, 255),
    };

    for (int i = first; i <= last; i++)
    {
        for (int side = -1; side <= 1; side += 2)
        {
            for (int row = 0; row < CITY_ROWS; row++)
            {
                const Building b = GetBuilding(i, side, row);
                if (!b.exists) continue;

                const float x0 = b.x0;
                const float x1 = b.x1;
                const float width = x1 - x0;
                const float depth = b.depth;
                const float top = b.top;
                const float zn = side * b.zNear;             // コース側の面
                const float zf = side * (b.zNear + depth);   // 奥側の面
                const COLOR_U8 tint = tints[static_cast<int>(Hash01(b.seed, 7) * 3.99f)];

                const float vOff = Hash01(b.seed, 8);
                const float vLen = (top - CITY_BASE_Y) / (512.0f * TEXEL_WORLD);

                // コースに面した壁
                AddQuad(VGet(x0, CITY_BASE_Y, zn), VGet(x1, CITY_BASE_Y, zn), VGet(x1, top, zn), VGet(x0, top, zn),
                    0.0f, vOff, width / (256.0f * TEXEL_WORLD), vOff + vLen, tint);

                // カメラに面した壁（少し暗く）
                AddQuad(VGet(x0, CITY_BASE_Y, zf), VGet(x0, CITY_BASE_Y, zn), VGet(x0, top, zn), VGet(x0, top, zf),
                    0.3f, vOff, 0.3f + depth / (256.0f * TEXEL_WORLD), vOff + vLen, ScaleColor(tint, 0.55f));

                // 屋上（暗い）
                AddQuad(VGet(x0, top, zn), VGet(x1, top, zn), VGet(x1, top, zf), VGet(x0, top, zf),
                    0.0f, 0.0f, 0.02f, 0.02f, ScaleColor(tint, 0.2f));
            }
        }
    }

    if (!s_vertices.empty() && s_buildingHandle != -1)
    {
        SetUseLighting(FALSE); // 窓は自ら光っているので、ライトの影響を受けないようにする
        DrawPolygon3D(s_vertices.data(), static_cast<int>(s_vertices.size() / 3), s_buildingHandle, FALSE);
        SetUseLighting(TRUE);
    }
}

// ---- 高架コース ----
void Stage::DrawTrack(float focusX, const std::vector<Trap>& traps)
{
    const float startX = floorf((focusX - DRAW_BEHIND) / TILE_LENGTH) * TILE_LENGTH;
    const float endX = focusX + DRAW_AHEAD;

    const unsigned int floorColor = GetColor(14, 12, 34);
    const unsigned int floorSpec = GetColor(40, 40, 90);
    const unsigned int beamColor = GetColor(22, 18, 44);
    const unsigned int lineColor = GetColor(0, 110, 160);
    const unsigned int centerColor = GetColor(255, 43, 214);
    const unsigned int railColor = GetColor(0, 229, 255);

    // 床と、その下の支え（穴の部分は描かない）
    ForEachSolidSpan(startX, endX, traps, [&](float a, float b)
    {
        DrawCube3D(VGet(a, -12.0f, -TRACK_HALF_WIDTH), VGet(b, 0.0f, TRACK_HALF_WIDTH),
            floorColor, floorSpec, TRUE);
        DrawCube3D(VGet(a, -70.0f, -150.0f), VGet(b, -12.0f, 150.0f),
            beamColor, GetColor(0, 0, 0), TRUE);
    });

    SetUseLighting(FALSE);
    for (float x = startX; x <= endX; x += TILE_LENGTH)
    {
        const bool solidHere = !IsGap(x + 1.0f, traps);

        // タイルの継ぎ目のライン
        if (solidHere)
        {
            DrawLine3D(VGet(x, 0.5f, -TRACK_HALF_WIDTH), VGet(x, 0.5f, TRACK_HALF_WIDTH), lineColor);
            // 中央の破線（マゼンタ）
            DrawLine3D(VGet(x + 20.0f, 0.6f, 0.0f), VGet(x + 70.0f, 0.6f, 0.0f), centerColor);
        }

        // 両脇の柵の支柱（200 ごと）
        if (fmodf(fabsf(x), 200.0f) < 1.0f && solidHere)
        {
            for (int side = -1; side <= 1; side += 2)
            {
                const float z = side * (TRACK_HALF_WIDTH + 8.0f);
                DrawCube3D(VGet(x, 0.0f, z - 6.0f), VGet(x + 12.0f, 60.0f, z + 6.0f),
                    GetColor(30, 26, 60), GetColor(0, 0, 0), TRUE);
            }
        }
    }

    // ネオンのレール（柵の上端とコースのふち）
    ForEachSolidSpan(startX, endX, traps, [&](float a, float b)
    {
        for (int side = -1; side <= 1; side += 2)
        {
            const float z = side * (TRACK_HALF_WIDTH + 8.0f);
            DrawLine3D(VGet(a, 60.0f, z), VGet(b, 60.0f, z), railColor);
            DrawLine3D(VGet(a, 1.0f, side * TRACK_HALF_WIDTH), VGet(b, 1.0f, side * TRACK_HALF_WIDTH), railColor);
        }
    });
    SetUseLighting(TRUE);
}

// ============================================================
// 発光物体
// ============================================================
void Stage::DrawGlow(float focusX, float time, const std::vector<Trap>& traps)
{
    const float startX = floorf((focusX - DRAW_BEHIND) / 50.0f) * 50.0f;
    const float endX = focusX + DRAW_AHEAD;

    // ---- レールの光（50 ごと） ----
    for (float x = startX; x <= endX; x += 50.0f)
    {
        if (IsGap(x, traps)) continue;
        for (int side = -1; side <= 1; side += 2)
        {
            Effects::Glow(VGet(x, 60.0f, side * (TRACK_HALF_WIDTH + 8.0f)), 45.0f, 0, 200, 255, 70);
        }
    }

    // ---- ネオン看板 ----
    DrawSigns(focusX);

    // ---- 屋上の赤いランプ（点滅） ----
    const int first = static_cast<int>(floorf((focusX - DRAW_BEHIND) / CITY_SLOT));
    const int last = static_cast<int>(floorf((focusX + DRAW_AHEAD) / CITY_SLOT));
    const bool blinkOn = fmodf(time, 1.2f) < 0.6f;
    for (int i = first; i <= last; i++)
    {
        for (int side = -1; side <= 1; side += 2)
        {
            for (int row = 1; row < CITY_ROWS; row++)
            {
                const Building b = GetBuilding(i, side, row);
                if (!b.exists || Hash01(b.seed, 9) > 0.45f) continue;
                if (!blinkOn && Hash01(b.seed, 10) > 0.5f) continue;

                Effects::Glow(VGet((b.x0 + b.x1) * 0.5f, b.top + 10.0f, side * b.zNear), 90.0f, 255, 30, 40, 200);
            }
        }
    }

    // ---- 空を飛ぶ車（ヘッドライトとテールランプ） ----
    const float range = DRAW_AHEAD + DRAW_BEHIND;
    for (int c = 0; c < CAR_COUNT; c++)
    {
        const float speed = (14.0f + 22.0f * Hash01(c, 20)) * ((c % 2 == 0) ? 1.0f : -1.0f);
        const float y = 250.0f + 700.0f * Hash01(c, 21);
        const float z = ((c % 3 == 0) ? -1.0f : 1.0f) * (300.0f + 1300.0f * Hash01(c, 22));
        float u = fmodf(time * speed * 60.0f + Hash01(c, 23) * range, range);
        if (u < 0.0f) u += range;
        const float x = focusX - DRAW_BEHIND + u;
        const float dir = (speed > 0.0f) ? 1.0f : -1.0f;
        Effects::Glow(VGet(x, y, z), 70.0f, 255, 240, 200, 220);                 // ライト
        Effects::Glow(VGet(x - dir * 40.0f, y, z), 50.0f, 255, 30, 60, 200);      // テール
        Effects::Glow(VGet(x - dir * 90.0f, y, z), 40.0f, 255, 30, 120, 90);      // 残光
    }
}

// ---- 縦型ネオン看板（ビルのコース側の壁に貼る） ----
void Stage::DrawSigns(float focusX)
{
    if (s_signHandle == -1) return;

    s_vertices.clear();
    const int first = static_cast<int>(floorf((focusX - DRAW_BEHIND) / CITY_SLOT));
    const int last = static_cast<int>(floorf((focusX + DRAW_AHEAD) / CITY_SLOT));

    for (int i = first; i <= last; i++)
    {
        for (int side = -1; side <= 1; side += 2)
        {
            for (int row = 0; row < 2; row++)
            {
                const Building b = GetBuilding(i, side, row);
                if (!b.exists || Hash01(b.seed, 11) > 0.38f) continue;

                const int seed = b.seed;
                const float zNear = b.zNear;
                const float top = b.top;
                const float cx = b.x0 + (b.x1 - b.x0) * (0.3f + 0.4f * Hash01(seed, 12));

                const float signW = 70.0f;
                const float signH = 280.0f;
                const float signTop = top - 40.0f;
                if (signTop - signH < -300.0f) continue; // 低すぎるビルには付けない

                const float z = side * (zNear - 4.0f);
                const int kind = static_cast<int>(Hash01(seed, 13) * (SIGN_KINDS - 0.01f));
                const float u0 = static_cast<float>(kind) / SIGN_KINDS;
                const float u1 = static_cast<float>(kind + 1) / SIGN_KINDS;

                // 遠いほど暗くする（加算合成なので暗い＝薄い）
                const float fade = Effects::GetGlowFade(cx);
                const int k = static_cast<int>(255 * fade);
                AddQuad(VGet(cx - signW * 0.5f, signTop - signH, z), VGet(cx + signW * 0.5f, signTop - signH, z),
                    VGet(cx + signW * 0.5f, signTop, z), VGet(cx - signW * 0.5f, signTop, z),
                    u0, 0.0f, u1, 1.0f, GetColorU8(k, k, k, 255));
            }
        }
    }

    if (!s_vertices.empty())
    {
        SetUseLighting(FALSE);
        SetDrawBlendMode(DX_BLENDMODE_ADD, 255);
        SetDrawBright(255, 255, 255);
        DrawPolygon3D(s_vertices.data(), static_cast<int>(s_vertices.size() / 3), s_signHandle, TRUE);
        SetUseLighting(TRUE);
    }
}
