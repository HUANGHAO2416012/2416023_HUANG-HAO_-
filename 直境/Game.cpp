#include "Game.h"

// ============================================================
// レベルデータの読み込み
// ============================================================

void Game::Init()
{
    // 背景の読み込み
    background.Init("Data/Background/bg.png");

    // サウンドの初期化
    soundManager.Init();

    // ========================================================
    // ★ 改善：BGMを1回だけ読み込み、ハンドルを共有する
    // (将来、メニューとゲームで曲を分ける場合は、ここを2回のロードに分けます)
    // ========================================================
    int bgmHandle = LoadSoundMem("Data/BGM/Bgm.ogg");

    // 読み込みエラーのチェック（デバッグ用）
    if (bgmHandle == -1)
    {
        OutputDebugStringA("Error: Data/BGM/Bgm.ogg の読み込みに失敗しました。\n");
    }

    // メニュー用とゲーム用に同じハンドルを割り当てる
    bgmMenuHandle = bgmHandle;
    bgmGameHandle = bgmHandle;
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
    float vx = player.GetVX();
    float vy = player.GetVY();

    // 横方向の空気抵抗（減速）
    vx *= 0.999f;
    vy *= 0.999f;

    // ========================================================
    // ★ 最低保証速度（前進推進力）
    // ボールが絶対に止まらないよう、一定の最低速度を保証する
    // ========================================================
    constexpr float MIN_FORWARD_SPEED = 6.0f;
    if (vx < MIN_FORWARD_SPEED)
    {
        vx = MIN_FORWARD_SPEED;
    }

    float nextX = player.GetX() + vx * timeScale;
    float nextY = player.GetY() + vy * timeScale;
    const float radius = player.GetRadius();

    // ---- 上下の壁判定 ----
    if (nextY - radius < 0.0f) {
        nextY = radius;
        vy = -vy * Config::BOUNCE_FACTOR;
    }
    else if (nextY + radius > Config::SCREEN_H) {
        nextY = Config::SCREEN_H - radius;
        vy = -vy * Config::BOUNCE_FACTOR;
    }

    // ---- 左側の壁判定 ----
    if (nextX - radius < 0.0f) {
        nextX = radius;
        vx = -vx * Config::BOUNCE_FACTOR;
    }

    // ---- 右側の空気壁判定 ----
    float portalRightEdge = portal.GetX() + (portal.GetWidth() * 0.5f) + 100.0f;
    if (nextX + radius > portalRightEdge)
    {
        nextX = portalRightEdge - radius;
        vx = -vx * Config::BOUNCE_FACTOR;
    }

    player.SetPosition(nextX, nextY);
    player.SetVelocity(vx, vy);

    // 停止判定を完全に削除！常に false を返す
    return false;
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