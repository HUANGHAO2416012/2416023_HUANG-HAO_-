#pragma once
#include <vector>
#include "Config.h"
#include "Player.h"
#include "Portal.h"
#include "Trap.h"
#include "Hud.h"
#include "SoundManager.h"

// ============================================================
// Game クラス
// ゲーム全体の状態・オブジェクト・物理処理を管理する（全 static）。
//
// ・全メンバを static にしているため、
//   Game::gameState / Game::player のように
//   インスタンスを生成せずにアクセスできる。
// ・マジックナンバーは public: static constexpr に集約する。
// ============================================================
class Game
{
public:

    // ---- 定数：プレイヤーの物理（すべて 1/60 秒あたり） ----
    static constexpr float RUN_SPEED = 8.0f;          // 右へ走る速さ（一定）
    static constexpr float GRAVITY = 0.8f;            // 重力加速度
    static constexpr float JUMP_POWER = 16.0f;        // ジャンプの初速度
    static constexpr float JUMP_CUT = 0.5f;           // 上昇中にボタンを離したら上向きの速度にこれを掛ける（小ジャンプ）
    static constexpr int   COYOTE_FRAMES = 6;         // 床から落ちた直後でもジャンプできる猶予
    static constexpr int   JUMP_BUFFER_FRAMES = 8;    // 着地の少し前に押したジャンプを覚えておく時間
    static constexpr float FALL_LIMIT = 25.0f;        // 床の高さよりこれ以上沈んだら穴に落ちたとみなす
    static constexpr float GAP_EDGE_MARGIN = 0.4f;    // 穴のふちの判定の甘さ（半径に対する割合）
    static constexpr float PLAYER_RADIUS = 35.0f;     // ボールの半径（当たり判定と見た目）

    // ---- 定数：演出の時間（秒） ----
    static constexpr float COUNTDOWN_DURATION = 3.0f; // 開始前のカウントダウン
    static constexpr float DEATH_DURATION = 1.2f;     // ミスしてからゲームオーバー画面までの時間

    // ---- 定数：BGM ----
    static constexpr float NORMAL_BGM_PITCH = 1.0f;   // 通常時のピッチ
    static constexpr float SLOW_BGM_PITCH = 0.7f;     // 時間減速時のピッチ

    // ---- UpdatePlayer が返すイベント（ビットの組み合わせ） ----
    enum PlayerEvent
    {
        EVENT_NONE = 0,
        EVENT_JUMP = 1 << 0, // ジャンプした
        EVENT_LAND = 1 << 1, // 着地した
        EVENT_FELL = 1 << 2, // 穴に落ちた
        EVENT_PAD = 1 << 3   // ジャンプ台で飛んだ
    };

    // ---- ミスの原因（ゲームオーバー画面に表示する） ----
    enum DeathCause
    {
        DEATH_NONE = 0,
        DEATH_PENDULUM,
        DEATH_LASER,
        DEATH_SWEEPER,
        DEATH_FALL,
        DEATH_CRUSHER,
        DEATH_BARRIER
    };

    // ============================================================
    // ゲームオブジェクト
    // ============================================================
    static Player            player;     // プレイヤー
    static Portal            portal;     // ゴールゲート
    static std::vector<Trap> traps;      // 罠
    static Hud               hud;        // 時間減速と画面表示

    // ============================================================
    // ゲーム状態
    // ============================================================
    static GameState gameState;    // 現在の画面状態
    static int       currentLevel; // 現在のレベル番号（0 始まり）
    static bool      quitGame;     // 終了フラグ
    static float     worldTime;    // 演出用の経過時間（秒）。時間減速で遅くなる

    // ---- ステージ中の記録 ----
    static float levelTimer;       // レベル経過時間（秒）
    static int   jumpCount;        // ジャンプ回数
    static float countdownTimer;   // カウントダウンの残り秒数（0 以下 = 走行中）
    static float deathTimer;       // ミス演出の残り秒数（0 より大きい = 演出中）
    static DeathCause deathCause;  // ミスの原因

    // ---- クリア結果 ----
    static float finalTime;        // クリアタイム
    static float finalSlowUsed;    // 時間減速の使用時間
    static int   finalJumps;       // ジャンプ回数
    static int   finalStars;       // 今回の★の数
    static bool  newBest;          // ★の自己ベストを更新したか
    static float clearAnimTimer;   // クリア画面の経過時間

    // ============================================================
    // 関数
    // ============================================================

    // ゲーム全体の初期化（画像・音声・セーブデータの読み込み）
    static void Init();

    // 指定されたレベルを読み込み、カウントダウンから始める
    static void LoadLevel(int index);

    // プレイヤーの物理更新（重力・ジャンプ・着地・穴への落下）
    // jumpTriggered: ジャンプボタンを押した瞬間 / jumpHeld: 押している間
    // 戻り値: PlayerEvent の組み合わせ
    static int UpdatePlayer(bool jumpTriggered, bool jumpHeld);

    // ミス演出中の落下（穴に落ちた時に、そのまま落ちていくように見せる）
    static void UpdateFallingBody(void);

    // X 座標が穴の上か（ふちの判定は少し甘くする）
    static bool IsOverGap(float x);

    // X 座標がジャンプ台の上なら飛び上がる初速度、そうでなければ 0
    static float GetPadPower(float x);

    // 接地しているか（猫の走りの弾みに使う）
    static bool IsGrounded(void) { return s_grounded; }

    // 罠との当たり判定。当たった罠の種類からミスの原因を返す
    static DeathCause CheckTrapHit(void);

    // ★の数（クリア 1 + 減速時間が条件以下 1 + ジャンプ回数が条件以下 1）
    static int CalcStars(int levelIndex, float slowUsed, int jumps);

    // ゴールまでの進み具合（0～1）
    static float GetProgress(void);

    // BGM のピッチを時間倍率に合わせる
    static void UpdateBgmPitch(float timeScale);

    // ---- セーブデータ（解放状況と★） ----
    static void LoadProgress(void);
    static void SaveProgress(void);

    // -----------BGM・効果音-----------------
    static SoundManager soundManager; // サウンド管理
    static int bgmMenuHandle;         // メニューBGMハンドル
    static int bgmGameHandle;         // ゲームBGMハンドル

private:
    // ---- ジャンプの内部状態 ----
    static bool s_grounded;      // 床の上にいるか
    static int  s_coyoteTimer;   // 床を離れてからの猶予の残り
    static int  s_jumpBuffer;    // 先行入力の残り
    static bool s_canCutJump;    // 小ジャンプ（上昇の打ち切り）がまだできるか
};
