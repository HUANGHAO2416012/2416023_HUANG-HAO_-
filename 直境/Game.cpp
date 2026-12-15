#include "Game.h"

// ============================================================
// 内部定数（跑酷用）
// ============================================================
namespace {
    // プレイヤーが常に維持する最低右向き速度
    constexpr float RUN_SPEED = 8.0f;

    // 重力加速度（下方向へ引っ張る力）
    constexpr float GRAVITY = 0.8f;
}

// ============================================================
// ゲームの初期化
// ============================================================
void Game::Init()
{
    // 背景の読み込み（※跑酷では使用しないが、将来の2D背景用に残す）
    background.Init("Data/Background/bg.png");

    // サウンドの初期化
    soundManager.Init();

    // BGMの読み込み
    int bgmHandle = LoadSoundMem("Data/BGM/Bgm.ogg");
    if (bgmHandle == -1)
    {
        OutputDebugStringA("Error: Data/BGM/Bgm.ogg の読み込みに失敗しました。\n");
    }

    // メニュー用とゲーム用に同じハンドルを割り当てる
    bgmMenuHandle = bgmHandle;
    bgmGameHandle = bgmHandle;

    // ========================================================
    // ★ 3D 描画モードの初期化
    // ========================================================
    SetUseZBuffer3D(TRUE);             // Zバッファを有効にする
    SetWriteZBuffer3D(TRUE);           // 深度書き込みを有効にする
    SetCameraNearFar(10.0f, 10000.0f); // カメラのクリップ範囲
}

// ============================================================
// レベルデータの読み込み
// ============================================================
void Game::LoadLevel(int index)
{
    if (index < 0 || index >= Config::LEVEL_COUNT)
    {
        return;
    }

    const LevelData& levelData = Config::LEVELS[index];

    // ========================================================
    // プレイヤー初期化
    // 3D跑酷では地面の高さ Y=0 からスタートする
    // ========================================================
    player.InitAutoRadius("Data/Player/player.png",
        levelData.playerX, 0.0f, PLAYER_RADIUS_SCALE);

    // ポータル初期化
    portal.Init("Data/Portal/portal.png",
        levelData.portalX, levelData.portalY,
        levelData.portalW, levelData.portalH);

    // トラップ配列をクリアし、必要数だけ予約
    traps.clear();
    traps.reserve(levelData.trapCount);

    for (int i = 0; i < levelData.trapCount; i++)
    {
        traps.emplace_back();
        traps.back().Init(levelData.traps[i]);
    }

    // ========================================================
    // カメラ・タイマー・カウントダウンのリセット
    // ========================================================
    cameraX = 0.0f;
    levelTimer = 0.0f;
    countdownTimer = COUNTDOWN_DURATION;
    clearAnimTimer = 0.0f;

    // ========================================================
    // ★ 跑酷モードの初期状態
    // ・照準モードはオフ
    // ・右方向へ自動的に走り出す
    // ========================================================
    player.SetAiming(false);
    player.SetAimAngle(0.0f);
    player.SetPosition(levelData.playerX, 0.0f);
    player.SetVelocity(RUN_SPEED, 0.0f);
}

// ============================================================
// 円と矩形の当たり判定（ポータル判定などに使用）
// ============================================================
bool Game::CheckCircleRect(float cx, float cy, float r,
    float rx, float ry, float rw, float rh)
{
    const float left = rx - rw * RECT_HALF_SCALE;
    const float right = rx + rw * RECT_HALF_SCALE;
    const float top = ry - rh * RECT_HALF_SCALE;
    const float bottom = ry + rh * RECT_HALF_SCALE;

    // プレイヤー中心から最も近い長方形上の点を求める
    float nx = cx;
    float ny = cy;
    if (nx < left)   nx = left;
    if (nx > right)  nx = right;
    if (ny < top)    ny = top;
    if (ny > bottom) ny = bottom;

    const float dx = cx - nx;
    const float dy = cy - ny;

    // 距離の二乗で判定（平方根を省略して高速化）
    return dx * dx + dy * dy < r * r;
}

// ============================================================
// プレイヤーの更新（3D 跑酷の物理演算）
// 戻り値：true = 死亡（現状は使用しないが、将来の落下死などに備える）
// ============================================================
bool Game::UpdatePlayer(float timeScale)
{
    float vx = player.GetVX();
    float vy = player.GetVY();

    // --------------------------------------------------------
    // 1. 重力の適用
    // 3D空間では Y は上方向が正なので、下方向へ引く
    // --------------------------------------------------------
    vy -= GRAVITY * timeScale;

    // --------------------------------------------------------
    // 2. 最低右向き速度の保証
    // 跑酷ではプレイヤーは常に右へ進み続ける
    // --------------------------------------------------------
    if (vx < RUN_SPEED)
    {
        vx = RUN_SPEED;
    }

    // --------------------------------------------------------
    // 3. 座標の更新
    // --------------------------------------------------------
    float nextX = player.GetX() + vx * timeScale;
    float nextY = player.GetY() + vy * timeScale;

    const float radius = player.GetRadius();

    // --------------------------------------------------------
    // 4. 地面との当たり判定
    // 地面は Y=0。プレイヤーが地面より下に行かないようにする
    // --------------------------------------------------------
    if (nextY - radius < 0.0f)
    {
        nextY = radius;
        vy = 0.0f; // 地面に着地したら垂直速度をゼロにする
    }

    // --------------------------------------------------------
    // 5. 位置と速度を反映
    // --------------------------------------------------------
    player.SetPosition(nextX, nextY);
    player.SetVelocity(vx, vy);

    // 跑酷では「停止＝死」ではないため、常に false を返す
    return false;
}

// ============================================================
// カメラの追従更新（横スクロール）
// ============================================================
void Game::UpdateCamera(void)
{
    // プレイヤーを画面の左30%の位置に表示するようカメラを移動
    float targetX = player.GetX() - Config::SCREEN_W * 0.3f;
    if (targetX < 0.0f)
    {
        targetX = 0.0f;
    }

    // カメラを滑らかに追従させる
    cameraX += (targetX - cameraX) * 0.15f;
}

// ============================================================
// 時間減速時の BGM ピッチ制御
// ============================================================
void Game::UpdateBgmPitch(float timeScale)
{
    if (timeScale < 0.5f)
    {
        // バレットタイム中は音程を下げる
        soundManager.SetBgmPitch(SLOW_BGM_PITCH);
    }
    else
    {
        // 通常時は元の音程に戻す
        soundManager.SetBgmPitch(NORMAL_BGM_PITCH);
    }
}