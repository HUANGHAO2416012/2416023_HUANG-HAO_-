#pragma once
#include <vector>
#include "Config.h" 
#include "Player.h"
#include "Portal.h"
#include "Trap.h"
#include "Background.h"
#include "Hud.h"
#include "SoundManager.h"

// ============================================================
// Game クラス
// ゲーム全体の状態・オブジェクト・更新処理を管理する（全 static）。
//
// ・全メンバを static にしているため、
//   Game::gameState / Game::player のように
//   インスタンスを生成せずにアクセスできる。
// ・マジックナンバーは public: static constexpr に集約する。
// ============================================================
class Game
{
public:

    // ---- 定数：プレイヤー・カメラ ----
    static constexpr float PLAYER_RADIUS_SCALE = 0.05f; // 画像サイズに対する当たり判定の比率
    static constexpr float RECT_HALF_SCALE = 0.5f;  // 矩形の半分を求める係数
    static constexpr float CAMERA_FOLLOW_RATIO = 0.3f;  // プレイヤーを画面左から何割に置くか
    static constexpr float CAMERA_LERP_FACTOR = 0.1f;  // カメラの平滑移動係数

    // ---- 定数：初期記録 ----
    static constexpr int   INIT_BEST_SCORE = 12500;  // ベストスコアの初期値
    static constexpr float INIT_BEST_TIME = 150.0f; // ベストタイムの初期値（秒）

    // ---- 定数：カウントダウン ----
    static constexpr float COUNTDOWN_DURATION = 3.0f; // 開始前のカウントダウン秒数

    static constexpr float NORMAL_BGM_PITCH = 1.0f; // 通常時のピッチ
    static constexpr float SLOW_BGM_PITCH = 0.7f; // 時間減速時のピッチ

    //// ---- 定数：スコア計算 ----
    //static constexpr int SCORE_BASE = 12500;             // 基礎スコア
    //static constexpr int SCORE_PENALTY_PER_SEC = 30;     // 1秒ごとの減点
    //static constexpr int SCORE_OVER = 8500;              // ゲームオーバー時のスコア

    // ---- 定数：星の判定時間 ----
    static constexpr float STAR_3_TIME = 45.0f; // 45秒以内で3つ星
    static constexpr float STAR_2_TIME = 60.0f; // 60秒以内で2つ星

    // ============================================================
    // ゲームオブジェクト
    // ============================================================
    static Player            player;     // プレイヤー
    static Portal            portal;     // ゴールポータル
    static std::vector<Trap> traps;      // 複数の罠
    static Background        background; // 背景
    static Hud               hud;        // HUD

    // カメラX座標
    static float cameraX;

    // ============================================================
    // ゲーム状態
    // ============================================================
    static GameState gameState;    // 現在の画面状態
    static int       currentLevel; // 現在のレベル番号（0 始まり）
    static bool      quitGame;     // 終了フラグ

    // ============================================================
    // スコア・タイム
    // ============================================================
    //static int   currentScore; // 今回のスコア
    //static int   bestScore;    // ベストスコア
    static float levelTimer;   // レベル経過時間
    static float finalTime;    // クリア時の最終タイム
    static float bestTime;     // ベストタイム

    // ---- カウントダウン ----
    static float countdownTimer; // 残り秒数（0 以下 = カウントダウン終了）

    // ---- 星アニメーション用 ----
    static float clearAnimTimer; // クリア画面の経過時間

    // ============================================================
    // 関数
    // ============================================================
   
    // ゲーム全体の初期化（画像・音声のロード）
    static void Init();

    // 指定されたレベルデータを読み込む
    static void LoadLevel(int index);

    // 円と矩形の当たり判定
    static bool CheckCircleRect(float cx, float cy, float r,
        float rx, float ry, float rw, float rh);

    // プレイヤーの更新処理（物理演算）
    // timeScale: 現在の時間倍率
    // 戻り値: 壁に衝突した、または速度が低下した場合は true（照準モード復帰用）
    static bool UpdatePlayer(float timeScale);

    // カメラの追従更新
    static void UpdateCamera(void);

	// BGMの更新
    static void UpdateBgmPitch(float timeScale);
   


    // -----------BGM-----------------
    //  サウンド管理
    static SoundManager soundManager; 
    //  メニューBGMハンドル
    static int bgmMenuHandle;
    //  ゲームBGMハンドル
    static int bgmGameHandle;        
};