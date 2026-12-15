#include "Config.h"
#include <cmath>

// ============================================================
// 3D ネオン・ラン（直線コース）ステージデータ
// X軸：進行方向（右へ）
// Y軸：高さ（0が地面）
// Z軸：奥行き（0が中央）
// ============================================================
LevelData Config::LEVELS[Config::LEVEL_COUNT] = {
    // ステージ1：まっすぐ走る（振り子1つ）
    {
        0.0f, 0.0f,
        3000.0f, 0.0f, 100.0f, 200.0f,
        {
        // type, x, y(支点高), 腕の長さ, 角速度, 球半径
        { TRAP_PENDULUM, 1200.0f, 380.0f, 310.0f, 0.04f, 40.0f }
    },
    1
},
// ステージ2：少し長く（振り子2つ）
{
    0.0f, 0.0f,
    4000.0f, 0.0f, 100.0f, 200.0f,
    {
        { TRAP_PENDULUM, 1000.0f, 380.0f, 310.0f, 0.045f, 40.0f },
        { TRAP_PENDULUM, 2200.0f, 380.0f, 320.0f, 0.05f, 45.0f }
    },
    2
},
// ステージ3〜9
{ 0.0f, 0.0f, 5000.0f, 0.0f, 100.0f, 200.0f, {
    { TRAP_PENDULUM, 1200.0f, 380.0f, 310.0f, 0.05f, 40.0f },
    { TRAP_PENDULUM, 2600.0f, 380.0f, 310.0f, 0.05f, 40.0f }
}, 2 },
{ 0.0f, 0.0f, 5500.0f, 0.0f, 100.0f, 200.0f, { { TRAP_PENDULUM, 1800.0f, 380.0f, 310.0f, 0.05f, 40.0f } }, 1 },
{ 0.0f, 0.0f, 6000.0f, 0.0f, 100.0f, 200.0f, { { TRAP_PENDULUM, 2000.0f, 380.0f, 310.0f, 0.05f, 40.0f } }, 1 },
{ 0.0f, 0.0f, 6500.0f, 0.0f, 100.0f, 200.0f, { { TRAP_PENDULUM, 2200.0f, 380.0f, 310.0f, 0.05f, 40.0f } }, 1 },
{ 0.0f, 0.0f, 7000.0f, 0.0f, 100.0f, 200.0f, { { TRAP_PENDULUM, 2500.0f, 380.0f, 310.0f, 0.05f, 40.0f } }, 1 },
{ 0.0f, 0.0f, 7500.0f, 0.0f, 100.0f, 200.0f, { { TRAP_PENDULUM, 2800.0f, 380.0f, 310.0f, 0.05f, 40.0f } }, 1 },
{ 0.0f, 0.0f, 8000.0f, 0.0f, 100.0f, 200.0f, { { TRAP_PENDULUM, 3000.0f, 380.0f, 310.0f, 0.05f, 40.0f } }, 1 }
};

bool Config::LEVEL_UNLOCKED[Config::LEVEL_COUNT] = {
    true, true, true, true, true, true, true, true, true
};

int Config::LEVEL_STARS[Config::LEVEL_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0
};

// ============================================================
// ★ 追加：純コード 3D ステージ描画
// プレイヤーの少し後方から前方を見下ろすカメラを設定し、
// 100pxごとの床タイルと左右のネオン柵を描画する。
// ============================================================
void Config::Draw3DTrack(float playerX)
{
    // ========================================================
    // カメラ設定：ランナーの真後ろ・上空から前方を見下ろす
    // Z=0 を維持してコースの中央を捉える
    // ========================================================
    const VECTOR camPos = VGet(playerX - 600.0f, 240.0f, 0.0f);
    const VECTOR target = VGet(playerX + 400.0f, 40.0f, 0.0f);
    SetCameraPositionAndTarget_UpVecY(camPos, target);

    // プレイヤーより少し前から描画し、遠くまで続くようにする
    const float startX = floorf((playerX - 200.0f) / 100.0f) * 100.0f;
    const float endX = startX + 3000.0f;

    const unsigned int floorColor = GetColor(10, 22, 42);
    const unsigned int floorEdge = GetColor(0, 140, 200);
    const unsigned int wallColor = GetColor(20, 35, 65);
    const unsigned int neonColor = Config::COL_CYAN();

    for (float x = startX; x <= endX; x += 100.0f)
    {
        // 床タイル
        DrawCube3D(
            VGet(x, -10.0f, -220.0f),
            VGet(x + 100.0f, 0.0f, 220.0f),
            floorColor, floorEdge, TRUE);

        // 中央のネオンライン
        DrawLine3D(
            VGet(x, 1.0f, 0.0f),
            VGet(x + 100.0f, 1.0f, 0.0f),
            neonColor);

        // 左右の柵
        if (fmodf(x, 200.0f) == 0.0f)
        {
            DrawCube3D(
                VGet(x, 0.0f, -260.0f),
                VGet(x + 20.0f, 90.0f, -220.0f),
                wallColor, neonColor, TRUE);

            DrawCube3D(
                VGet(x, 0.0f, 220.0f),
                VGet(x + 20.0f, 90.0f, 260.0f),
                wallColor, neonColor, TRUE);
        }
    }
}