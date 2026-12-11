#include "Game.h"

// ============================================================
// ゲームの初期化
// ============================================================
void Game::Init()
{
    // 背景の読み込み（※斜め見下ろしの台球卓っぽい画像が望ましい）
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

    // ★ 2.5D台球なのでカメラは使用しない（常に画面固定）
    cameraX = 0.0f;
    levelTimer = 0.0f;
    countdownTimer = COUNTDOWN_DURATION;
    clearAnimTimer = 0.0f;

    // ゲーム開始時は照準（エイム）モードからスタートする
    player.SetAiming(true);

    // ★ 初期角度は真上（-90度）に向ける
    player.SetAimAngle(-90.0f);
    player.Stop(); // 速度をゼロにリセット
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
// プレイヤーの更新（2.5D台球の物理演算）
// ============================================================
bool Game::UpdatePlayer(float timeScale)
{
    float vx = player.GetVX();
    float vy = player.GetVY();

    // 1. 台球の摩擦（毎フレーム減速させる）
    constexpr float FRICTION = 0.992f;
    vx *= FRICTION;
    vy *= FRICTION;

    float nextX = player.GetX() + vx * timeScale;
    float nextY = player.GetY() + vy * timeScale;
    const float radius = player.GetRadius();

    // ========================================================
    // 2. 四方のクッション（壁）の反射判定
    // ※背景画像の「緑色の台面」の範囲に合わせて境界を内側に設定する
    // ========================================================
    // 実際の背景画像の台面に合わせて数値を微調整してください
    constexpr float BORDER_LEFT = 200.0f; // 左の金属枠の内側
    constexpr float BORDER_RIGHT = 1080.0f; // 右の金属枠の内側
    constexpr float BORDER_TOP = 150.0f; // 奥の金属枠の内側
    constexpr float BORDER_BOTTOM = 650.0f; // 手前の金属枠の内側

    // 上下の壁（奥と手前）
    if (nextY - radius < BORDER_TOP) {
        nextY = BORDER_TOP + radius;
        vy = -vy * Config::BOUNCE_FACTOR;
    }
    else if (nextY + radius > BORDER_BOTTOM) {
        nextY = BORDER_BOTTOM - radius;
        vy = -vy * Config::BOUNCE_FACTOR;
    }

    // 左右の壁
    if (nextX - radius < BORDER_LEFT) {
        nextX = BORDER_LEFT + radius;
        vx = -vx * Config::BOUNCE_FACTOR;
    }
    else if (nextX + radius > BORDER_RIGHT) {
        nextX = BORDER_RIGHT - radius;
        vx = -vx * Config::BOUNCE_FACTOR;
    }

    player.SetPosition(nextX, nextY);
    player.SetVelocity(vx, vy);

    // 3. 停止判定（台球が完全に止まったらゲームオーバー）
    // 速度の二乗が極端に小さくなったら「デッドボール」とみなす
    constexpr float STOP_THRESHOLD = 0.5f;
    if (vx * vx + vy * vy < STOP_THRESHOLD)
    {
        player.Stop();
        return true; // 死亡（デッドボール）
    }

    return false;
}

// ============================================================
// カメラの追従更新（※2.5D台球では使用しない）
// ============================================================
void Game::UpdateCamera(void)
{
    // 画面固定のため、カメラは常に 0 に固定する
    cameraX = 0.0f;
}

// ============================================================
// 時間減速時のBGMピッチ制御
// ============================================================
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