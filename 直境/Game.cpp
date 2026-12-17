#include "Game.h"
#include "Effects.h"
#include "Stage.h"
#include "CatBall.h"
#include <fstream>
#include <string>

// ============================================================
// ゲームの初期化
// ============================================================
void Game::Init()
{
    // 画像（舞台・演出）の読み込み
    Stage::Init();
    Effects::Init();
    CatBall::Init();

    // サウンドの初期化（効果音の読み込み）
    soundManager.Init();

    // BGMの読み込み
    const int bgmHandle = LoadSoundMem("Data/BGM/Bgm.ogg");
    if (bgmHandle == -1)
    {
        OutputDebugStringA("Error: Data/BGM/Bgm.ogg の読み込みに失敗しました。\n");
    }

    // メニュー用とゲーム用に同じハンドルを割り当てる
    // （将来、メニューとゲームで曲を分ける場合は、ここを2回のロードに分けます）
    bgmMenuHandle = bgmHandle;
    bgmGameHandle = bgmHandle;

    // セーブデータ（解放状況と★）
    LoadProgress();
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

    // プレイヤー：X = 0 の床の上から、右へ走り出す
    player.Init(PLAYER_RADIUS);
    player.SetVelocity(RUN_SPEED, 0.0f);

    portal.Init(levelData.portalX);

    traps.clear();
    traps.resize(levelData.trapCount);
    for (int i = 0; i < levelData.trapCount; i++)
    {
        traps[i].Init(levelData.traps[i]);
    }

    // 記録・タイマーのリセット
    levelTimer = 0.0f;
    jumpCount = 0;
    countdownTimer = COUNTDOWN_DURATION;
    deathTimer = 0.0f;
    deathCause = DEATH_NONE;
    clearAnimTimer = 0.0f;
    worldTime = 0.0f;

    // ジャンプの内部状態
    s_grounded = true;
    s_coyoteTimer = 0;
    s_jumpBuffer = 0;
    s_canCutJump = false;

    hud.Reset();
    Effects::Reset();
}

// ============================================================
// 穴の判定
// ============================================================
bool Game::IsOverGap(float x)
{
    // 球のふちが少しでも床に掛かっていれば落ちないように、判定を半径の一部だけ甘くする
    const float margin = player.GetRadius() * GAP_EDGE_MARGIN;
    for (const auto& t : traps)
    {
        if (t.GetType() == TRAP_GAP && x >= t.GetX() + margin && x <= t.GetGapEnd() - margin)
        {
            return true;
        }
    }
    return false;
}

float Game::GetPadPower(float x)
{
    for (const auto& t : traps)
    {
        const float power = t.GetPadPower(x);
        if (power > 0.0f) return power;
    }
    return 0.0f;
}

// ============================================================
// プレイヤーの更新（ジャンプアクションの物理）
// プレイヤーは時間減速の影響を受けない（世界だけが遅くなる）
// ============================================================
int Game::UpdatePlayer(bool jumpTriggered, bool jumpHeld)
{
    int events = EVENT_NONE;
    float vy = player.GetVY();
    const float radius = player.GetRadius();

    // ---- 先行入力と「コヨーテタイム」 ----
    // 着地の少し前に押したジャンプも有効にし、床から落ちた直後もジャンプできるようにする
    if (jumpTriggered) s_jumpBuffer = JUMP_BUFFER_FRAMES;
    else if (s_jumpBuffer > 0) s_jumpBuffer--;

    if (s_grounded) s_coyoteTimer = COYOTE_FRAMES;
    else if (s_coyoteTimer > 0) s_coyoteTimer--;

    if (s_jumpBuffer > 0 && s_coyoteTimer > 0)
    {
        vy = JUMP_POWER;
        s_jumpBuffer = 0;
        s_coyoteTimer = 0;
        s_grounded = false;
        s_canCutJump = true;
        jumpCount++;
        events |= EVENT_JUMP;
    }

    // ---- 小ジャンプ：上昇中にボタンを離したら勢いを弱める ----
    if (s_canCutJump && !jumpHeld && vy > 0.0f)
    {
        vy *= JUMP_CUT;
        s_canCutJump = false;
    }
    if (vy <= 0.0f) s_canCutJump = false;

    // ---- 重力と移動 ----
    vy -= GRAVITY;
    const float nextX = player.GetX() + RUN_SPEED;
    float nextY = player.GetY() + vy;

    // ---- 床との判定（穴の上には床がない） ----
    const bool wasGrounded = s_grounded;
    s_grounded = false;
    if (!IsOverGap(nextX) && nextY <= radius && nextY > radius - FALL_LIMIT)
    {
        nextY = radius;
        vy = 0.0f;
        s_grounded = true;
        if (!wasGrounded) events |= EVENT_LAND;

        // ジャンプ台の上に乗ったら、高く飛び上がる（ジャンプ回数には数えない）
        const float padPower = GetPadPower(nextX);
        if (padPower > 0.0f)
        {
            vy = padPower;
            s_grounded = false;
            s_coyoteTimer = 0;
            s_canCutJump = false; // ボタンを離しても弱まらない
            events |= EVENT_PAD;
        }
    }

    // ---- 穴に落ちた ----
    if (nextY < radius - FALL_LIMIT)
    {
        events |= EVENT_FELL;
    }

    player.SetPosition(nextX, nextY);
    player.SetVelocity(RUN_SPEED, vy);
    return events;
}

void Game::UpdateFallingBody(void)
{
    // 前に進みながら落ちていく（床には当たらない）
    const float vy = player.GetVY() - GRAVITY;
    player.SetPosition(player.GetX() + RUN_SPEED * 0.5f, player.GetY() + vy);
    player.SetVelocity(RUN_SPEED * 0.5f, vy);
}

// ============================================================
// 罠との当たり判定
// ============================================================
Game::DeathCause Game::CheckTrapHit(void)
{
    for (const auto& t : traps)
    {
        if (t.CheckHit(player.GetX(), player.GetY(), player.GetRadius()))
        {
            switch (t.GetType())
            {
            case TRAP_PENDULUM: return DEATH_PENDULUM;
            case TRAP_LASER:    return DEATH_LASER;
            case TRAP_SWEEPER:  return DEATH_SWEEPER;
            case TRAP_CRUSHER:  return DEATH_CRUSHER;
            case TRAP_BARRIER:  return DEATH_BARRIER;
            default:            return DEATH_FALL;
            }
        }
    }
    return DEATH_NONE;
}

// ============================================================
// ★の計算
// ============================================================
int Game::CalcStars(int levelIndex, float slowUsed, int jumps)
{
    const LevelData& level = Config::LEVELS[levelIndex];
    int stars = 1; // クリアで 1 つ
    if (slowUsed <= level.parSlow + 0.001f) stars++;
    if (jumps <= level.parJumps) stars++;
    return stars;
}

float Game::GetProgress(void)
{
    const float goal = portal.GetX();
    if (goal <= 0.0f) return 0.0f;
    return player.GetX() / goal;
}

// ============================================================
// 時間減速時のピッチ制御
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

// ============================================================
// セーブデータ
// 形式（テキスト）：1 行目 "ZHIKYO_SAVE 1"、以降 1 行に 1 ステージ "解放(0/1) ★の数"
// ============================================================
void Game::LoadProgress(void)
{
    // 初期状態：ステージ 1 だけ解放
    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        Config::LEVEL_UNLOCKED[i] = (i == 0) || Config::UNLOCK_ALL_LEVELS;
        Config::LEVEL_STARS[i] = 0;
    }

    std::ifstream file(Config::SAVE_FILE);
    if (!file) return; // セーブファイルがない（初回起動）

    std::string header;
    int version = 0;
    if (!(file >> header >> version) || header != "ZHIKYO_SAVE" || version != 1)
    {
        return; // 形式が違うファイルは無視する
    }

    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        int unlocked = 0;
        int stars = 0;
        if (!(file >> unlocked >> stars)) break;
        if (unlocked != 0) Config::LEVEL_UNLOCKED[i] = true;
        if (stars >= 0 && stars <= 3) Config::LEVEL_STARS[i] = stars;
    }
}

void Game::SaveProgress(void)
{
    std::ofstream file(Config::SAVE_FILE);
    if (!file) return;

    file << "ZHIKYO_SAVE 1\n";
    for (int i = 0; i < Config::LEVEL_COUNT; i++)
    {
        file << (Config::LEVEL_UNLOCKED[i] ? 1 : 0) << ' ' << Config::LEVEL_STARS[i] << '\n';
    }
}
