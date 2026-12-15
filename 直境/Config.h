#pragma once
#include "DxLib.h"

// ============================================================
// ゲーム状態の列挙型
// （型定義のため class の外に置く）
// ============================================================
enum GameState
{
    STATE_TITLE = 0,    // メインメニュー
    STATE_LEVEL_SELECT, // レベル選択
    STATE_PLAY,         // ゲーム中
    STATE_PAUSE,        // ポーズ
    STATE_CLEAR,        // クリア
    STATE_OVER          // ゲームオーバー
};
// ============================================================
// 罠の種類の列挙型
// ============================================================
enum TrapType
{
    TRAP_ROTATE = 0,   // 回転する双ハンマー（旧）
    TRAP_VERTICAL = 1, // 上下に移動するレーザー（旧）
    TRAP_PENDULUM = 2  // 地獄の振り子ハンマー
};

// ============================================================
// 罠1つ分のデータ構造
// ============================================================
struct TrapData
{
    int   type;   // 罠のタイプ
    float x, y;   // 中心座標
    float p1, p2; // パラメータ1，パラメータ2
    float p3;     // パラメータ3
};

// ============================================================
// ステージ1つ分のデータ構造
// ============================================================
constexpr int MAX_TRAPS = 10; // 1つのステージに最大10個の罠を設置できます

struct LevelData
{
    float playerX, playerY;                     // プレイヤー初期位置
    float portalX, portalY, portalW, portalH;   // ポータル位置とサイズ

    TrapData traps[MAX_TRAPS];                  // 罠の配列
    int      trapCount;                         // そのステージで実際に使用される罠の数
};

// ============================================================
// Config クラス
// ゲーム全体で使う定数・色・ステージデータを一元管理する（全 static）。
// ============================================================
class Config
{
public:

    // ---- 定数：画面サイズ ----
    static constexpr float SCREEN_W = 1920.0f; // 画面幅
    static constexpr float SCREEN_H = 1080.0f;  // 画面高さ

    // ---- 定数：プレイヤー ----
    static constexpr float PLAYER_SPEED = 2.0f; // 自動前進速度（timeScale の影響なし）

    // ---- 定数：背景 ----
    static constexpr float BG_SCROLL_SPEED = 1.0f; // 背景のスクロール速度

    // ---- 定数：時間倍率 ----
    static constexpr float NORMAL_TIME_SCALE = 1.0f;  // 通常時
    static constexpr float SLOW_TIME_SCALE = 0.3f;  // スロー時
    static constexpr float TIME_SCALE_LERP = 0.15f; // なめらかに変化させる係数

    // ---- 定数：時間減速ボタン ----
    static constexpr int BUTTON_X1 = 20;
    static constexpr int BUTTON_Y1 = 600;
    static constexpr int BUTTON_X2 = 220;
    static constexpr int BUTTON_Y2 = 680;

    // ---- 定数：ポータル当たり判定 ----
    static constexpr float PORTAL_COLLISION_SCALE = 0.8f;  // 表示サイズに対する比率
    static constexpr float COLLISION_OFFSET_X = 40.0f; // 表示位置から右へずらす量

    // ---- 定数：レベル ----
    static constexpr int LEVEL_COUNT = 9; // ステージ総数

    // ============================================================
    // カラーパネル（ネオン風）
    // GetColor は実行時関数のため constexpr にはできません
    // ============================================================
    static unsigned int COL_BG()       noexcept { return GetColor(10, 21, 37); }
    static unsigned int COL_PANEL()    noexcept { return GetColor(16, 35, 61); }
    static unsigned int COL_CYAN()     noexcept { return GetColor(0, 229, 255); }
    static unsigned int COL_CYAN_DIM() noexcept { return GetColor(0, 120, 150); }
    static unsigned int COL_WHITE()    noexcept { return GetColor(255, 255, 255); }
    static unsigned int COL_GRAY()     noexcept { return GetColor(136, 153, 170); }
    static unsigned int COL_RED()      noexcept { return GetColor(255, 43, 74); }
    static unsigned int COL_STAR_OFF() noexcept { return GetColor(68, 85, 102); }

    // ============================================================
    // グローバルステージデータ
    // ============================================================
    static LevelData LEVELS[LEVEL_COUNT];      // 各ステージの初期化データ
    static bool      LEVEL_UNLOCKED[LEVEL_COUNT]; // 解放状況フラグ
    static int       LEVEL_STARS[LEVEL_COUNT];    // ステージごとの獲得スター数

    // ---- 弾球物理演算用の定数 ----
    static constexpr float GRAVITY = 0.8f;          // 重力（小さめに設定し、ボールが高く跳ねるようにする）
    static constexpr float BOUNCE_FACTOR = 0.95f;    // 反発係数（高めに設定し、エネルギー損失を減らす）
    static constexpr float LAUNCH_SPEED = 18.0f;     // 初速度（高めに設定し、より高く飛べるようにする）

    // ============================================================
    // ★ 追加：3D コース（跑酷用）の描画
    // プレイヤーのX座標を基準に、前後の床タイルと左右の柵を描画する
    // ============================================================
    static void Draw3DTrack(float playerX);

};