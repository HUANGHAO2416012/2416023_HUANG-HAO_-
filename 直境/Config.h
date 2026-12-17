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
    STATE_PLAY,         // ゲーム中（カウントダウン・死亡演出を含む）
    STATE_PAUSE,        // ポーズ
    STATE_CLEAR,        // クリア
    STATE_OVER,         // ゲームオーバー
    STATE_SETTINGS      // 設定
};

// ============================================================
// 罠の種類の列挙型
// ============================================================
enum TrapType
{
    TRAP_SWEEPER = 0,  // 床すれすれを水平に回転するバー（ジャンプで越える）
    TRAP_LASER = 1,    // 上下に動くレーザーゲート（下をくぐるか、上を跳び越える）
    TRAP_PENDULUM = 2, // コースを左右に横切る振り子
    TRAP_GAP = 3,      // 床の穴（落ちるとミス）
    TRAP_CRUSHER = 4,  // ゆっくり上がって一気に落ちるプレス（上がっている間に下をくぐる）
    TRAP_BARRIER = 5,  // 動かない低い壁（ジャンプで越える）
    TRAP_JUMPPAD = 6   // ジャンプ台（乗ると高く遠くへ飛ぶ。ジャンプ回数には数えない）
};

// ============================================================
// 罠1つ分のデータ構造
//
// 【TRAP_PENDULUM】 y = 支点の高さ, p1 = 腕の長さ, p2 = 角速度, p3 = 球の半径
// 【TRAP_LASER】    y = 中心の高さ, p1 = (未使用), p2 = 角速度, p3 = 上下の振れ幅
// 【TRAP_SWEEPER】  y = バーの高さ, p1 = バーの長さ, p2 = 角速度（負で逆回転）, p3 = (未使用)
// 【TRAP_GAP】      x = 穴の開始位置, p1 = 穴の長さ（y, p2, p3 は未使用）
// 【TRAP_CRUSHER】  y = 上がった時の下面の高さ, p1 = X 方向の半分の長さ, p2 = 角速度（1 周 = 上下 1 回）
// 【TRAP_BARRIER】  p1 = X 方向の半分の厚み, p3 = 壁の高さ
// 【TRAP_JUMPPAD】  x = 台の開始位置, p1 = 台の長さ, p2 = 飛び上がる初速度
//
// phase = 動きの初期位相（ラジアン）。同じ罠でもタイミングをずらせる
// ============================================================
struct TrapData
{
    int   type;   // 罠のタイプ（TrapType）
    float x, y;   // 位置
    float p1, p2; // パラメータ1，パラメータ2
    float p3;     // パラメータ3
    float phase;  // 初期位相
};

// ============================================================
// ステージ1つ分のデータ構造
// スタート地点は常に X = 0。ゴールゲートまで自動で走る。
// ============================================================
constexpr int MAX_TRAPS = 24; // 1つのステージに置ける罠の最大数

struct LevelData
{
    const char* name;      // ステージ名（レベル選択画面などに表示）
    float    portalX;      // ゴールゲートの X 座標
    float    parSlow;      // ★条件1：時間減速の使用時間（秒）がこれ以下
    int      parJumps;     // ★条件2：ジャンプ回数がこれ以下
    TrapData traps[MAX_TRAPS];
    int      trapCount;    // 実際に使用する罠の数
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
    static constexpr float SCREEN_H = 1080.0f; // 画面高さ

    // ---- 定数：UI の拡大率 ----
    // UI のレイアウト（ボタン位置・文字サイズなど）は 1280x720 を基準に設計されている。
    // 実際の画面サイズに合わせて全体を同じ比率で拡大する（1080p なら 1.5 倍）。
    static constexpr float UI_SCALE = SCREEN_H / 720.0f;

    // ---- 定数：時間倍率 ----
    static constexpr float NORMAL_TIME_SCALE = 1.0f;  // 通常時
    static constexpr float SLOW_TIME_SCALE = 0.3f;    // スロー時
    static constexpr float TIME_SCALE_LERP = 0.15f;   // なめらかに変化させる係数

    // ---- 定数：時間減速エネルギー（秒） ----
    static constexpr float SLOW_ENERGY_MAX = 3.0f;      // 満タン時に連続で使える秒数
    static constexpr float SLOW_ENERGY_RECHARGE = 0.4f; // 使っていない時に 1 秒で回復する量
    static constexpr float SLOW_ENERGY_MIN_START = 0.3f;// 空から再び使えるようになる量

    // ---- 定数：時間減速ボタン（画面左下） ----
    // （720p 基準の座標を UI_SCALE で拡大）
    static constexpr int BUTTON_X1 = static_cast<int>(20 * UI_SCALE);
    static constexpr int BUTTON_Y1 = static_cast<int>(600 * UI_SCALE);
    static constexpr int BUTTON_X2 = static_cast<int>(260 * UI_SCALE);
    static constexpr int BUTTON_Y2 = static_cast<int>(690 * UI_SCALE);

    // ---- 定数：レベル ----
    static constexpr int LEVEL_COUNT = 9; // ステージ総数

    // 開発・テスト用：true にすると全ステージを最初から選べる
    static constexpr bool UNLOCK_ALL_LEVELS = false;

    // ---- 定数：セーブファイル ----
    static constexpr const char* SAVE_FILE = "save.dat";

    // ============================================================
    // カラーパレット（サイバーパンク・ネオン）
    // GetColor は実行時関数のため constexpr にはできません
    // ============================================================
    static unsigned int COL_BG()       noexcept { return GetColor(10, 8, 24); }
    static unsigned int COL_PANEL()    noexcept { return GetColor(20, 14, 44); }
    static unsigned int COL_CYAN()     noexcept { return GetColor(0, 229, 255); }
    static unsigned int COL_CYAN_DIM() noexcept { return GetColor(0, 120, 150); }
    static unsigned int COL_MAGENTA()  noexcept { return GetColor(255, 43, 214); }
    static unsigned int COL_YELLOW()   noexcept { return GetColor(255, 214, 60); }
    static unsigned int COL_GREEN()    noexcept { return GetColor(90, 255, 160); }
    static unsigned int COL_WHITE()    noexcept { return GetColor(255, 255, 255); }
    static unsigned int COL_GRAY()     noexcept { return GetColor(136, 140, 170); }
    static unsigned int COL_RED()      noexcept { return GetColor(255, 43, 74); }
    static unsigned int COL_STAR_OFF() noexcept { return GetColor(68, 60, 102); }

    // ============================================================
    // グローバルステージデータ
    // ============================================================
    static LevelData LEVELS[LEVEL_COUNT];         // 各ステージの初期化データ
    static bool      LEVEL_UNLOCKED[LEVEL_COUNT]; // 解放状況フラグ
    static int       LEVEL_STARS[LEVEL_COUNT];    // ステージごとの獲得スター数
};
