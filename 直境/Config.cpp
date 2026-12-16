#include "Config.h"

// ============================================================
// ステージデータ（サイバーパンク都市の高架コース）
//
// X軸：進行方向（スタートは X = 0、ゴールゲートは portalX）
// Y軸：高さ（0 が床）
// Z軸：左右（0 がコース中央。プレイヤーは常に Z = 0）
//
// 罠の書き方（パラメータの意味は Config.h の TrapData を参照）：
//   { TRAP_PENDULUM, x, 支点の高さ, 腕の長さ, 角速度, 球の半径, 初期位相 }
//   { TRAP_LASER,    x, 中心の高さ, 0,        角速度, 振れ幅,   初期位相 }
//   { TRAP_SWEEPER,  x, バーの高さ, バーの長さ, 角速度, 0,      初期位相 }
//   { TRAP_GAP,      穴の開始 x, 0, 穴の長さ }
//
// ★条件（parSlow / parJumps）は、シミュレーター（sim/）で
// 「その条件で実際にクリアできる」ことを確認した値にしている。
// ============================================================
LevelData Config::LEVELS[Config::LEVEL_COUNT] = {
    // ---- 1：ジャンプの練習（穴だけ） ----
    { "BOOT SEQUENCE", 3200.0f, 0.5f, 3, {
        { TRAP_GAP, 900.0f, 0.0f, 160.0f },
        { TRAP_GAP, 1700.0f, 0.0f, 200.0f },
        { TRAP_GAP, 2500.0f, 0.0f, 240.0f },
    }, 3 },

    // ---- 2：振り子の登場 ----
    { "SWING LOW", 3600.0f, 1.0f, 2, {
        { TRAP_PENDULUM, 1100.0f, 380.0f, 310.0f, 0.045f, 40.0f, 0.0f },
        { TRAP_GAP, 1900.0f, 0.0f, 200.0f },
        { TRAP_PENDULUM, 2800.0f, 380.0f, 310.0f, 0.05f, 40.0f, 1.5f },
    }, 3 },

    // ---- 3：レーザーゲートの登場 ----
    { "RED LINE", 4000.0f, 1.0f, 2, {
        { TRAP_LASER, 900.0f, 95.0f, 0.0f, 0.05f, 70.0f, 0.0f },
        { TRAP_GAP, 1600.0f, 0.0f, 220.0f },
        { TRAP_LASER, 2300.0f, 100.0f, 0.0f, 0.06f, 80.0f, 2.0f },
        { TRAP_PENDULUM, 3100.0f, 380.0f, 310.0f, 0.05f, 40.0f, 0.5f },
    }, 4 },

    // ---- 4：回転バーの登場 ----
    { "SWEEPER", 4400.0f, 1.0f, 3, {
        { TRAP_SWEEPER, 1000.0f, 30.0f, 480.0f, -0.04f, 0.0f, 5.0f },
        { TRAP_GAP, 1800.0f, 0.0f, 240.0f },
        { TRAP_SWEEPER, 2600.0f, 30.0f, 480.0f, -0.04f, 0.0f, 1.0f },
        { TRAP_LASER, 3400.0f, 100.0f, 0.0f, 0.06f, 80.0f, 1.0f },
    }, 4 },

    // ---- 5：全部まぜる ----
    { "NIGHT MARKET", 4800.0f, 1.0f, 5, {
        { TRAP_PENDULUM, 900.0f, 380.0f, 310.0f, 0.05f, 40.0f, 0.3f },
        { TRAP_LASER, 1500.0f, 95.0f, 0.0f, 0.06f, 75.0f, 0.0f },
        { TRAP_GAP, 2100.0f, 0.0f, 260.0f },
        { TRAP_SWEEPER, 2800.0f, 30.0f, 480.0f, -0.045f, 0.0f, 2.0f },
        { TRAP_PENDULUM, 3500.0f, 380.0f, 310.0f, 0.055f, 40.0f, 0.0f },
        { TRAP_PENDULUM, 3700.0f, 380.0f, 310.0f, 0.055f, 40.0f, 3.14f },
        { TRAP_GAP, 4200.0f, 0.0f, 200.0f },
    }, 7 },

    // ---- 6：二重の罠 ----
    { "DOUBLE TIME", 5000.0f, 1.5f, 3, {
        { TRAP_PENDULUM, 1000.0f, 380.0f, 310.0f, 0.06f, 40.0f, 1.9f },
        { TRAP_PENDULUM, 1150.0f, 380.0f, 310.0f, 0.06f, 40.0f, 0.8f },
        { TRAP_LASER, 1900.0f, 100.0f, 0.0f, 0.07f, 80.0f, 0.0f },
        { TRAP_LASER, 2050.0f, 100.0f, 0.0f, 0.07f, 80.0f, 3.14f },
        { TRAP_GAP, 2700.0f, 0.0f, 280.0f },
        { TRAP_SWEEPER, 3400.0f, 30.0f, 480.0f, -0.05f, 0.0f, 0.5f },
        { TRAP_PENDULUM, 4200.0f, 380.0f, 310.0f, 0.065f, 40.0f, 1.0f },
    }, 7 },

    // ---- 7：穴だらけの道 ----
    { "VOID WALK", 5400.0f, 1.0f, 8, {
        { TRAP_GAP, 800.0f, 0.0f, 220.0f },
        { TRAP_GAP, 1250.0f, 0.0f, 260.0f },
        { TRAP_GAP, 1750.0f, 0.0f, 300.0f },
        { TRAP_SWEEPER, 2400.0f, 30.0f, 480.0f, -0.04f, 0.0f, 5.7f },
        { TRAP_GAP, 3000.0f, 0.0f, 200.0f },
        { TRAP_GAP, 3350.0f, 0.0f, 240.0f },
        { TRAP_LASER, 4000.0f, 100.0f, 0.0f, 0.07f, 80.0f, 1.5f },
        { TRAP_GAP, 4600.0f, 0.0f, 300.0f },
    }, 8 },

    // ---- 8：高速化 ----
    { "OVERCLOCK", 5800.0f, 1.5f, 6, {
        { TRAP_LASER, 800.0f, 95.0f, 0.0f, 0.08f, 75.0f, 0.0f },
        { TRAP_PENDULUM, 1200.0f, 380.0f, 310.0f, 0.07f, 40.0f, 2.0f },
        { TRAP_GAP, 1600.0f, 0.0f, 240.0f },
        { TRAP_SWEEPER, 2100.0f, 30.0f, 480.0f, -0.06f, 0.0f, 1.0f },
        { TRAP_LASER, 2600.0f, 100.0f, 0.0f, 0.09f, 80.0f, 0.0f },
        { TRAP_LASER, 2750.0f, 100.0f, 0.0f, 0.09f, 80.0f, 1.6f },
        { TRAP_GAP, 3200.0f, 0.0f, 300.0f },
        { TRAP_PENDULUM, 3700.0f, 380.0f, 310.0f, 0.07f, 40.0f, 0.0f },
        { TRAP_PENDULUM, 3850.0f, 380.0f, 310.0f, 0.07f, 40.0f, 3.14f },
        { TRAP_SWEEPER, 4400.0f, 30.0f, 480.0f, -0.06f, 0.0f, 2.5f },
        { TRAP_GAP, 5000.0f, 0.0f, 260.0f },
    }, 11 },

    // ---- 9：最終試練 ----
    { "FINAL LINK", 6600.0f, 1.5f, 7, {
        { TRAP_GAP, 700.0f, 0.0f, 200.0f },
        { TRAP_PENDULUM, 1150.0f, 380.0f, 310.0f, 0.07f, 40.0f, 1.0f },
        { TRAP_LASER, 1600.0f, 100.0f, 0.0f, 0.08f, 80.0f, 0.5f },
        { TRAP_SWEEPER, 2100.0f, 30.0f, 480.0f, -0.055f, 0.0f, 0.0f },
        { TRAP_GAP, 2600.0f, 0.0f, 280.0f },
        { TRAP_PENDULUM, 3100.0f, 380.0f, 310.0f, 0.075f, 40.0f, 0.0f },
        { TRAP_PENDULUM, 3250.0f, 380.0f, 310.0f, 0.075f, 40.0f, 3.14f },
        { TRAP_LASER, 3800.0f, 95.0f, 0.0f, 0.09f, 75.0f, 0.0f },
        { TRAP_LASER, 3950.0f, 95.0f, 0.0f, 0.09f, 75.0f, 2.0f },
        { TRAP_GAP, 4400.0f, 0.0f, 300.0f },
        { TRAP_SWEEPER, 4900.0f, 30.0f, 480.0f, -0.06f, 0.0f, 1.5f },
        { TRAP_GAP, 5450.0f, 0.0f, 240.0f },
        { TRAP_PENDULUM, 5950.0f, 380.0f, 310.0f, 0.08f, 40.0f, 2.0f },
    }, 13 },
};

// 解放状況と★はセーブデータから読み込む（Game::LoadProgress）
bool Config::LEVEL_UNLOCKED[Config::LEVEL_COUNT] = {
    true, false, false, false, false, false, false, false, false
};

int Config::LEVEL_STARS[Config::LEVEL_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0
};
