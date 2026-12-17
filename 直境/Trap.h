#pragma once
#include "DxLib.h"
#include "Config.h"

// ============================================================
// Trap クラス
// ステージ上のトラップ（障害物）を管理する。
//
// 対応する種類（Config.h の TrapType）：
//   ・TRAP_PENDULUM : コースを左右に横切る振り子
//   ・TRAP_LASER    : 上下に動くレーザーゲート
//   ・TRAP_SWEEPER  : コース脇の柱を中心に床すれすれを回転するバー
//   ・TRAP_GAP      : 床の穴（当たり判定ではなく Game::IsOverGap で扱う）
//   ・TRAP_CRUSHER  : ゆっくり上がって一気に落ちるプレス
//   ・TRAP_BARRIER  : 動かない低い壁
//   ・TRAP_JUMPPAD  : ジャンプ台（当たり判定ではなく Game::UpdatePlayer で扱う）
//
// 座標系：X = 進行方向、Y = 高さ（床が 0）、Z = 左右（コース中央が 0）。
// プレイヤーは常に Z = 0 の上を走る。
// ============================================================
class Trap
{
public:
    // ---- 定数：共通 ----
    static constexpr float PI = 3.14159265358979323846f;
    static constexpr float TWO_PI = 2.0f * PI;

    // ---- 定数：振り子 ----
    static constexpr float PENDULUM_MAX_SWING = 1.0472f; // 最大振れ角（60度）

    // ---- 定数：レーザーゲート ----
    static constexpr float LASER_HALF_WIDTH = 235.0f; // ビームの長さの半分（コース幅に合わせる）
    static constexpr float LASER_HIT_RADIUS = 10.0f;  // ビームの当たり判定の太さ
    static constexpr float LASER_POST_HEIGHT = 260.0f;// 両脇の柱の高さ

    // ---- 定数：回転バー ----
    static constexpr float SWEEPER_PIVOT_Z = 250.0f;  // 回転軸の Z 位置（コース右脇）
    static constexpr float SWEEPER_BAR_RADIUS = 14.0f;// バーの太さ（半径）

    // ---- 定数：プレス ----
    // 1 周期（角度 0～2π）を 0～1 に直した値で、動きの区切りを決める
    static constexpr float CRUSHER_RISE_END = 0.45f;  // ここまでで一番上まで上がる
    static constexpr float CRUSHER_HOLD_END = 0.75f;  // ここまで上で止まる
    static constexpr float CRUSHER_WARN_START = 0.60f;// ここから落ちる前の警告ランプが点滅する
    static constexpr float CRUSHER_SLAM_END = 0.82f;  // ここまでで一気に落ちる（残りは下で止まる）
    static constexpr float CRUSHER_BLOCK_H = 140.0f;  // プレスの塊の高さ
    static constexpr float CRUSHER_HIT_RATIO = 0.9f;  // 当たり判定の甘さ（半径に対する比率）
    static constexpr float TRACK_HALF_W = 235.0f;     // コースをふさぐ幅の半分

    // ============================================================
    // 構築・破棄
    // ============================================================
    Trap(void);
    ~Trap(void) = default;

    // ============================================================
    // 公開メソッド
    // ============================================================

    // 初期化：ステージデータからパラメータを設定する
    void Init(const TrapData& data);

    // 更新：timeScale（時間減速）を掛けて動かす
    void Update(float timeScale);

    // 描画（不透明部分）：柱・バー・球など。Zバッファ書き込みありで呼ぶ
    void DrawSolid(float time) const;

    // 描画（発光部分）：加算合成の光。Effects::BeginGlow〜EndGlow の間で呼ぶ
    void DrawGlow(float time) const;

    // 当たり判定：プレイヤー（中心 px, py, Z=0、半径 pr）と衝突するか
    bool CheckHit(float px, float py, float pr) const;

    // X 座標が穴（TRAP_GAP）の上かどうか
    bool IsGapAt(float x) const;

    // X 座標がジャンプ台の上なら飛び上がる初速度、そうでなければ 0
    float GetPadPower(float x) const;

    // ============================================================
    // ゲッター
    // ============================================================
    TrapType GetType(void) const { return type_; }
    float GetX(void) const { return x_; }
    float GetGapEnd(void) const { return x_ + p1_; } // 穴の終わりの X（TRAP_GAP 用）

    // 現在の振り子の球のワールド座標（TRAP_PENDULUM 用）
    VECTOR GetPendulumPos(void) const;

    // 現在のレーザーの高さ（TRAP_LASER 用）
    float GetLaserHeight(void) const;

    // 現在の回転バーの先端のワールド座標（TRAP_SWEEPER 用）
    VECTOR GetSweeperEnd(void) const;

    // 現在のプレスの下面の高さ（TRAP_CRUSHER 用。0 = 床まで落ちている）
    float GetCrusherBottom(void) const;

    // プレスがもうすぐ落ちるか（警告ランプ用）
    bool IsCrusherWarning(void) const;

private:
    // ============================================================
    // 基本情報
    // ============================================================
    TrapType type_ = TRAP_PENDULUM; // トラップの種類
    float x_ = 0.0f;                // ワールドX座標
    float y_ = 0.0f;                // ワールドY座標（種類ごとに意味が変わる）

    // 汎用パラメータ（意味は Config.h の TrapData のコメントを参照）
    float p1_ = 0.0f;
    float p2_ = 0.0f;
    float p3_ = 0.0f;

    // 動的状態：現在の角度（位相）。p2_ × timeScale ずつ進む
    float angle_ = 0.0f;
};
