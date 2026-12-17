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
//   { TRAP_CRUSHER,  x, 上がった時の高さ, 半分の長さ, 角速度, 0, 初期位相 }
//   { TRAP_BARRIER,  x, 0, 半分の厚み, 0, 壁の高さ }
//   { TRAP_JUMPPAD,  台の開始 x, 0, 台の長さ, 飛び上がる初速度 }
//
// ・長い穴（420 以上）は普通のジャンプでは届かない。直前のジャンプ台を使う
// ・★条件（parSlow / parJumps）は、ツール Tools/LevelSim で
//   「その条件で実際にクリアできる」ことを確認した値にしている
// ============================================================
LevelData Config::LEVELS[Config::LEVEL_COUNT] = {
    // ---- 1：ジャンプの練習（穴と低い壁）（長さ 4500） ----
    { "BOOT SEQUENCE", 4500.0f, 0.5f, 6, {
        { TRAP_BARRIER, 800.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_GAP, 1400.0f, 0.0f, 180.0f },
        { TRAP_BARRIER, 2000.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_GAP, 2600.0f, 0.0f, 220.0f },
        { TRAP_BARRIER, 3200.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_GAP, 3700.0f, 0.0f, 260.0f },
    }, 6 },

    // ---- 2：振り子の登場（長さ 5500） ----
    { "SWING LOW", 5500.0f, 1.0f, 4, {
        { TRAP_PENDULUM, 1000.0f, 380.0f, 310.0f, 0.045f, 40.0f, 0.66f },
        { TRAP_BARRIER, 1700.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_GAP, 2300.0f, 0.0f, 220.0f },
        { TRAP_PENDULUM, 3000.0f, 380.0f, 310.0f, 0.05f, 40.0f, 1.5f },
        { TRAP_PENDULUM, 3150.0f, 380.0f, 310.0f, 0.05f, 40.0f, 4.6f },
        { TRAP_GAP, 3900.0f, 0.0f, 240.0f },
        { TRAP_BARRIER, 4600.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_PENDULUM, 5000.0f, 380.0f, 310.0f, 0.055f, 40.0f, 0.8f },
    }, 8 },

    // ---- 3：レーザーゲートの登場（長さ 6200） ----
    { "RED LINE", 6200.0f, 1.5f, 4, {
        { TRAP_LASER, 900.0f, 95.0f, 0.0f, 0.05f, 70.0f, 0.0f },
        { TRAP_BARRIER, 1500.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_LASER, 2100.0f, 100.0f, 0.0f, 0.06f, 80.0f, 2.0f },
        { TRAP_GAP, 2700.0f, 0.0f, 240.0f },
        { TRAP_LASER, 3300.0f, 90.0f, 0.0f, 0.055f, 70.0f, 4.0f },
        { TRAP_LASER, 3450.0f, 90.0f, 0.0f, 0.055f, 70.0f, 1.0f },
        { TRAP_PENDULUM, 4200.0f, 380.0f, 310.0f, 0.05f, 40.0f, 0.5f },
        { TRAP_GAP, 4900.0f, 0.0f, 220.0f },
        { TRAP_LASER, 5500.0f, 100.0f, 0.0f, 0.065f, 80.0f, 2.5f },
    }, 9 },

    // ---- 4：回転バーの登場（長さ 7000） ----
    { "SWEEPER", 7000.0f, 1.5f, 6, {
        { TRAP_SWEEPER, 1000.0f, 30.0f, 480.0f, -0.04f, 0.0f, 5.0f },
        { TRAP_GAP, 1700.0f, 0.0f, 240.0f },
        { TRAP_BARRIER, 2200.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_SWEEPER, 2800.0f, 30.0f, 480.0f, -0.04f, 0.0f, 1.0f },
        { TRAP_LASER, 3500.0f, 100.0f, 0.0f, 0.06f, 80.0f, 1.0f },
        { TRAP_SWEEPER, 4200.0f, 30.0f, 480.0f, -0.05f, 0.0f, 3.0f },
        { TRAP_GAP, 4800.0f, 0.0f, 260.0f },
        { TRAP_PENDULUM, 5500.0f, 380.0f, 310.0f, 0.05f, 40.0f, 0.3f },
        { TRAP_BARRIER, 6100.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_SWEEPER, 6500.0f, 30.0f, 480.0f, -0.045f, 0.0f, 0.5f },
    }, 10 },

    // ---- 5：プレスとジャンプ台の登場（長さ 7800） ----
    { "PRESS LINE", 7800.0f, 4.5f, 3, {
        { TRAP_CRUSHER, 1000.0f, 230.0f, 70.0f, 0.03f, 0.0f, 1.9f },
        { TRAP_BARRIER, 1700.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_CRUSHER, 2300.0f, 230.0f, 70.0f, 0.03f, 0.0f, 0.5f },
        { TRAP_JUMPPAD, 2930.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 3000.0f, 0.0f, 420.0f },
        { TRAP_LASER, 3900.0f, 100.0f, 0.0f, 0.06f, 80.0f, 0.5f },
        { TRAP_CRUSHER, 4600.0f, 230.0f, 70.0f, 0.03f, 0.0f, 3.0f },
        { TRAP_CRUSHER, 4800.0f, 230.0f, 70.0f, 0.03f, 0.0f, 4.5f },
        { TRAP_SWEEPER, 5500.0f, 30.0f, 480.0f, -0.045f, 0.0f, 2.0f },
        { TRAP_JUMPPAD, 6130.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 6200.0f, 0.0f, 420.0f },
        { TRAP_CRUSHER, 7000.0f, 230.0f, 70.0f, 0.03f, 0.0f, 1.0f },
        { TRAP_BARRIER, 7400.0f, 0.0f, 12.0f, 0.0f, 50.0f },
    }, 13 },

    // ---- 6：全部まぜる（長さ 8600） ----
    { "NIGHT MARKET", 8600.0f, 2.0f, 4, {
        { TRAP_PENDULUM, 900.0f, 380.0f, 310.0f, 0.05f, 40.0f, 0.3f },
        { TRAP_LASER, 1500.0f, 95.0f, 0.0f, 0.06f, 75.0f, 0.0f },
        { TRAP_GAP, 2100.0f, 0.0f, 260.0f },
        { TRAP_SWEEPER, 2800.0f, 30.0f, 480.0f, -0.045f, 0.0f, 2.0f },
        { TRAP_CRUSHER, 3500.0f, 230.0f, 70.0f, 0.035f, 0.0f, 2.5f },
        { TRAP_JUMPPAD, 4130.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 4200.0f, 0.0f, 420.0f },
        { TRAP_PENDULUM, 5000.0f, 380.0f, 310.0f, 0.055f, 40.0f, 0.0f },
        { TRAP_PENDULUM, 5150.0f, 380.0f, 310.0f, 0.055f, 40.0f, 3.14f },
        { TRAP_BARRIER, 5700.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_LASER, 6200.0f, 100.0f, 0.0f, 0.07f, 80.0f, 0.0f },
        { TRAP_LASER, 6350.0f, 100.0f, 0.0f, 0.07f, 80.0f, 3.14f },
        { TRAP_CRUSHER, 7000.0f, 230.0f, 70.0f, 0.035f, 0.0f, 1.5f },
        { TRAP_GAP, 7600.0f, 0.0f, 280.0f },
        { TRAP_SWEEPER, 8100.0f, 30.0f, 480.0f, -0.05f, 0.0f, 0.8f },
    }, 15 },

    // ---- 7：穴だらけの道（長さ 9400） ----
    { "VOID WALK", 9400.0f, 1.0f, 9, {
        { TRAP_GAP, 700.0f, 0.0f, 220.0f },
        { TRAP_GAP, 1150.0f, 0.0f, 260.0f },
        { TRAP_JUMPPAD, 1630.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 1700.0f, 0.0f, 440.0f },
        { TRAP_GAP, 2500.0f, 0.0f, 300.0f },
        { TRAP_SWEEPER, 3100.0f, 30.0f, 480.0f, -0.04f, 0.0f, 5.7f },
        { TRAP_GAP, 3700.0f, 0.0f, 240.0f },
        { TRAP_GAP, 4100.0f, 0.0f, 260.0f },
        { TRAP_CRUSHER, 4700.0f, 230.0f, 70.0f, 0.035f, 0.0f, 2.0f },
        { TRAP_JUMPPAD, 5330.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 5400.0f, 0.0f, 440.0f },
        { TRAP_BARRIER, 6200.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_GAP, 6600.0f, 0.0f, 300.0f },
        { TRAP_LASER, 7200.0f, 100.0f, 0.0f, 0.07f, 80.0f, 1.5f },
        { TRAP_GAP, 7800.0f, 0.0f, 240.0f },
        { TRAP_JUMPPAD, 8330.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 8400.0f, 0.0f, 420.0f },
        { TRAP_BARRIER, 9100.0f, 0.0f, 12.0f, 0.0f, 50.0f },
    }, 18 },

    // ---- 8：高速化（長さ 10400） ----
    { "OVERCLOCK", 10400.0f, 3.5f, 6, {
        { TRAP_LASER, 800.0f, 95.0f, 0.0f, 0.08f, 75.0f, 0.0f },
        { TRAP_PENDULUM, 1200.0f, 380.0f, 310.0f, 0.07f, 40.0f, 2.0f },
        { TRAP_GAP, 1600.0f, 0.0f, 240.0f },
        { TRAP_SWEEPER, 2100.0f, 30.0f, 480.0f, -0.06f, 0.0f, 1.0f },
        { TRAP_CRUSHER, 2700.0f, 230.0f, 70.0f, 0.045f, 0.0f, 0.5f },
        { TRAP_LASER, 3300.0f, 100.0f, 0.0f, 0.09f, 80.0f, 0.0f },
        { TRAP_LASER, 3450.0f, 100.0f, 0.0f, 0.09f, 80.0f, 1.6f },
        { TRAP_GAP, 4000.0f, 0.0f, 300.0f },
        { TRAP_PENDULUM, 4500.0f, 380.0f, 310.0f, 0.07f, 40.0f, 0.0f },
        { TRAP_PENDULUM, 4650.0f, 380.0f, 310.0f, 0.07f, 40.0f, 3.14f },
        { TRAP_BARRIER, 5200.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_CRUSHER, 5700.0f, 230.0f, 70.0f, 0.05f, 0.0f, 1.0f },
        { TRAP_CRUSHER, 5900.0f, 230.0f, 70.0f, 0.05f, 0.0f, 2.5f },
        { TRAP_JUMPPAD, 6530.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 6600.0f, 0.0f, 440.0f },
        { TRAP_SWEEPER, 7500.0f, 30.0f, 480.0f, -0.06f, 0.0f, 2.5f },
        { TRAP_LASER, 8100.0f, 100.0f, 0.0f, 0.09f, 80.0f, 0.7f },
        { TRAP_GAP, 8600.0f, 0.0f, 280.0f },
        { TRAP_PENDULUM, 9200.0f, 380.0f, 310.0f, 0.08f, 40.0f, 2.0f },
        { TRAP_CRUSHER, 9800.0f, 230.0f, 70.0f, 0.05f, 0.0f, 0.0f },
    }, 20 },

    // ---- 9：最終試練（長さ 11800） ----
    { "FINAL LINK", 11800.0f, 3.0f, 8, {
        { TRAP_GAP, 700.0f, 0.0f, 200.0f },
        { TRAP_PENDULUM, 1150.0f, 380.0f, 310.0f, 0.07f, 40.0f, 1.0f },
        { TRAP_LASER, 1600.0f, 100.0f, 0.0f, 0.08f, 80.0f, 0.5f },
        { TRAP_SWEEPER, 2100.0f, 30.0f, 480.0f, -0.055f, 0.0f, 0.0f },
        { TRAP_GAP, 2600.0f, 0.0f, 280.0f },
        { TRAP_CRUSHER, 3100.0f, 230.0f, 70.0f, 0.045f, 0.0f, 1.2f },
        { TRAP_PENDULUM, 3600.0f, 380.0f, 310.0f, 0.075f, 40.0f, 0.0f },
        { TRAP_PENDULUM, 3750.0f, 380.0f, 310.0f, 0.075f, 40.0f, 3.14f },
        { TRAP_LASER, 4300.0f, 95.0f, 0.0f, 0.09f, 75.0f, 0.0f },
        { TRAP_LASER, 4450.0f, 95.0f, 0.0f, 0.09f, 75.0f, 2.0f },
        { TRAP_JUMPPAD, 4930.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 5000.0f, 0.0f, 440.0f },
        { TRAP_SWEEPER, 5900.0f, 30.0f, 480.0f, -0.06f, 0.0f, 1.5f },
        { TRAP_BARRIER, 6400.0f, 0.0f, 12.0f, 0.0f, 50.0f },
        { TRAP_CRUSHER, 6900.0f, 230.0f, 70.0f, 0.05f, 0.0f, 0.3f },
        { TRAP_CRUSHER, 7100.0f, 230.0f, 70.0f, 0.05f, 0.0f, 2.0f },
        { TRAP_GAP, 7700.0f, 0.0f, 300.0f },
        { TRAP_PENDULUM, 8300.0f, 380.0f, 310.0f, 0.08f, 40.0f, 2.0f },
        { TRAP_LASER, 8900.0f, 100.0f, 0.0f, 0.09f, 80.0f, 1.0f },
        { TRAP_JUMPPAD, 9430.0f, 0.0f, 70.0f, 25.0f },
        { TRAP_GAP, 9500.0f, 0.0f, 440.0f },
        { TRAP_SWEEPER, 10400.0f, 30.0f, 480.0f, -0.06f, 0.0f, 0.5f },
        { TRAP_CRUSHER, 11000.0f, 230.0f, 70.0f, 0.05f, 0.0f, 1.5f },
        { TRAP_BARRIER, 11400.0f, 0.0f, 12.0f, 0.0f, 50.0f },
    }, 24 },

};

// 解放状況と★はセーブデータから読み込む（Game::LoadProgress）
bool Config::LEVEL_UNLOCKED[Config::LEVEL_COUNT] = {
    true, false, false, false, false, false, false, false, false
};

int Config::LEVEL_STARS[Config::LEVEL_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0
};
