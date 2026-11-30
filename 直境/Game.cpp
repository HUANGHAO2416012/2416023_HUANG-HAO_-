#include "Game.h"

// ============================================================
// レベルデータの読み込み
// ============================================================

void Game::Init()
{
    // 背景の読み込み
    background.Init("Data/Background/bg.png");

    // サウンドの初期化とBGMのロード
    soundManager.Init();
    //bgmMenuHandle = LoadSoundMem("Data/Sound/bgm_menu.ogg");
    //bgmGameHandle = LoadSoundMem("Data/Sound/bgm_game.ogg");
}

void Game::LoadLevel(int index)
{
    if (index < 0 || index >= Config::LEVEL_COUNT)
    {
        return;
    }

    const LevelData& levelData = Config::LEVELS[index];

    player.InitAutoRadius("Data/Player/player.png",
        levelData.playerX, levelData.playerY, PLAYER_RADIUS_SCALE);
    portal.Init("Data/Portal/portal.png",
        levelData.portalX, levelData.portalY, levelData.portalW, levelData.portalH);

    traps.clear();
    traps.reserve(levelData.trapCount);
    for (int i = 0; i < levelData.trapCount; i++)
    {
        traps.emplace_back();
        traps.back().Init(levelData.traps[i]);
    }

    // カメラ・タイマーをリセット
    cameraX = 0.0f;
    levelTimer = 0.0f;

    // カウントダウンをリセット
    countdownTimer = COUNTDOWN_DURATION;

    clearAnimTimer = 0.0f;

    // ゲーム開始時は照準（エイム）モードからスタートする
    player.SetAiming(true);
    player.SetAimAngle(0.0f); // 初期角度は真右（0度）
    player.Stop();            // 速度をゼロにリセット
}

// ============================================================
// 円と矩形の当たり判定
// ============================================================
bool Game::CheckCircleRect(float cx, float cy, float r,
    float rx, float ry, float rw, float rh)
{
    const float left = rx - rw * RECT_HALF_SCALE;
    const float right = rx + rw * RECT_HALF_SCALE;
    const float top = ry - rh * RECT_HALF_SCALE;
    const float bottom = ry + rh * RECT_HALF_SCALE;

    float nx = cx;
    float ny = cy;
    if (nx < left)   nx = left;
    if (nx > right)  nx = right;
    if (ny < top)    ny = top;
    if (ny > bottom) ny = bottom;

    const float dx = cx - nx;
    const float dy = cy - ny;
    return dx * dx + dy * dy < r * r;
}

// ============================================================
// プレイヤーの更新（右方向への自動移動）
// ============================================================
bool Game::UpdatePlayer(float timeScale)
{
    // 速度がほぼゼロの場合は移動していないとみなす
    if (!player.IsMoving())
    {
        return true; // 停止状態なら照準モードへ戻すトリガーを返す
    }

    float vx = player.GetVX();
    float vy = player.GetVY();

    // 時間倍率（timeScale）を掛けて座標を更新（スロー時は移動距離が減る）
    float nextX = player.GetX() + vx * timeScale;
    float nextY = player.GetY() + vy * timeScale;

    // 空気抵抗（毎フレーム速度を少しずつ減衰させる）
    constexpr float DAMPING = 0.99f;
    vx *= DAMPING;
    vy *= DAMPING;

    bool hitWall = false; // 壁に衝突したかどうかのフラグ

    // ---- 上下の壁判定（画面の端から 50px の位置） ----
    constexpr float TOP_BOUND = 50.0f;
    constexpr float BOTTOM_BOUND = Config::SCREEN_H - 50.0f;

    if (nextY < TOP_BOUND)
    {
        nextY = TOP_BOUND;
        vy = -vy * 0.8f; // 反発係数 0.8 で跳ね返る
        hitWall = true;
    }
    else if (nextY > BOTTOM_BOUND)
    {
        nextY = BOTTOM_BOUND;
        vy = -vy * 0.8f;
        hitWall = true;
    }

    // ---- 左側の壁判定（カメラの左端から 50px の位置） ----
    // プレイヤーが画面外に飛んで行かないよう、カメラ基準で制限をかける
    constexpr float LEFT_BOUND_MARGIN = 50.0f;
    if (nextX - cameraX < LEFT_BOUND_MARGIN)
    {
        nextX = cameraX + LEFT_BOUND_MARGIN;
        vx = -vx * 0.8f; // 壁に当たって右へ跳ね返る
        hitWall = true;
    }

    // ---- 速度低下の判定 ----
    // 速度の二乗が極端に小さくなったら、停止させて照準モードに戻す
    constexpr float STOP_THRESHOLD = 4.0f; // 速度の閾値
    if (vx * vx + vy * vy < STOP_THRESHOLD)
    {
        vx = 0.0f;
        vy = 0.0f;
        hitWall = true;
    }

    // 計算した新しい位置と速度をプレイヤーに反映
    player.SetPosition(nextX, nextY);
    player.SetVelocity(vx, vy);

    return hitWall;
}

// ============================================================
// カメラの追従更新
// ============================================================
void Game::UpdateCamera(void)
{
    float targetX = player.GetX() - Config::SCREEN_W * CAMERA_FOLLOW_RATIO;
    if (targetX < 0.0f)
    {
        targetX = 0.0f;
    }

    cameraX += (targetX - cameraX) * CAMERA_LERP_FACTOR;
}

// 時間減速時のピッチ制御関数
void Game::UpdateBgmPitch(float timeScale)
{
    if (timeScale < 0.5f)
    {
        soundManager.SetBgmPitch(SLOW_BGM_PITCH);
    }
    else
    {
        soundManager.SetBgmPitch(NORMAL_BGM_PITCH);
    }
}