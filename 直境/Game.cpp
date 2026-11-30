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
// プレイヤーの更新（重力・壁反射を含むピンボール物理）
// ============================================================
bool Game::UpdatePlayer(float timeScale)
{
    // 完全に停止している場合
    if (!player.IsMoving())
    {
        return true;
    }

    float vx = player.GetVX();
    float vy = player.GetVY();

    // 1. 重力の適用
    vy += Config::GRAVITY * timeScale;

    // 2. 座標の更新
    float nextX = player.GetX() + vx * timeScale;
    float nextY = player.GetY() + vy * timeScale;

    // 3. 空気抵抗（横方向の減速：0.998f だとかなり長く転がる）
    vx *= 0.998f;

    const float radius = player.GetRadius();

    // ---- 左右の壁判定 ----
    if (nextX - radius < 0.0f)
    {
        nextX = radius;
        vx = -vx * Config::BOUNCE_FACTOR;
    }
    else if (nextX + radius > Config::SCREEN_W)
    {
        nextX = Config::SCREEN_W - radius;
        vx = -vx * Config::BOUNCE_FACTOR;
    }

    // ---- 上部の壁判定（天井） ----
    if (nextY - radius < 0.0f)
    {
        nextY = radius;
        vy = -vy * Config::BOUNCE_FACTOR;
    }
    // ---- 下部の壁判定（底） ----
    else if (nextY + radius > Config::SCREEN_H)
    {
        nextY = Config::SCREEN_H - radius;
        vy = -vy * Config::BOUNCE_FACTOR;
    }

    player.SetPosition(nextX, nextY);
    player.SetVelocity(vx, vy);

    // 4. 速度がほぼゼロになったらゲームオーバー（動けなくなるため）
    // ※底に落ちて完全に止まった場合も含む
    if (vx * vx + vy * vy < 1.0f)
    {
        player.Stop();
        return true;
    }

    return false; // まだ動いている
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