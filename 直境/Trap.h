#pragma once
#include "DxLib.h"
#include "Config.h"

// ============================================================
// Trap クラス
// ステージ上のトラップ（障害物）を管理する。
//
// ・TRAP_ROTATE  : 回転ハンマー
// ・TRAP_VERTICAL: 上下移動レーザー
//
// 3D 空間上の座標（X, Y）を持ち、描画や当たり判定に使用する。
// ============================================================
class Trap
{
public:
    // ---- 定数：角度・共通 ----
    static constexpr float PI = 3.14159265358979323846f;
    static constexpr float TWO_PI = 2.0f * PI;
    static constexpr float HALF_SCALE = 0.5f;

    // ---- 定数：上下移動トラップ ----
    static constexpr float VERTICAL_SPEED_SCALE = 100.0f;
    static constexpr float VERTICAL_LASER_HEIGHT = 20.0f;

    // ---- 定数：回転トラップ ----
    static constexpr int HAMMER_COUNT = 2;

    // ---- 定数：描画 ----
    static constexpr int CENTER_RADIUS = 8;
    static constexpr int ARM_LINE_THICKNESS = 3;
    static constexpr int CIRCLE_DIV = 32;

    // ---- 定数：色 ----
    static constexpr int COLOR_CENTER_R = 80;
    static constexpr int COLOR_CENTER_G = 80;
    static constexpr int COLOR_CENTER_B = 80;
    static constexpr int COLOR_ARM_R = 120;
    static constexpr int COLOR_ARM_G = 120;
    static constexpr int COLOR_ARM_B = 120;
    static constexpr int COLOR_HAMMER_R = 255;
    static constexpr int COLOR_HAMMER_G = 60;
    static constexpr int COLOR_HAMMER_B = 60;
    static constexpr int COLOR_LASER_FILL_R = 255;
    static constexpr int COLOR_LASER_FILL_G = 50;
    static constexpr int COLOR_LASER_FILL_B = 50;
    static constexpr int COLOR_LASER_BORDER_R = 255;
    static constexpr int COLOR_LASER_BORDER_G = 255;
    static constexpr int COLOR_LASER_BORDER_B = 255;

    // ============================================================
    // 座標取得（3D投影・ソート用）
    // ============================================================
    // トラップのX座標を取得する
    float GetX() const { return x_; }

    // トラップのY座標を取得する（上下移動のオフセット込み）
    float GetY() const { return y_ + offsetY_; }

    // ============================================================
    // 構築・破棄
    // ============================================================
    Trap(void);
    ~Trap(void);

    // ============================================================
    // 公開メソッド
    // ============================================================
    // 初期化：ステージデータからパラメータを設定する
    bool Init(const TrapData& data);

    // 更新：時間倍率を掛けて回転・移動させる
    void Update(float timeScale);

    // 描画：2.5D/3D投影用に depthScale を受け取る
    // ★ メンバ変数を変更しないため const を付与
    void Draw(float depthScale) const;

    // 当たり判定：プレイヤーのワールド座標・半径と衝突するか
    // ★ メンバ変数を変更しないため const を付与
    bool CheckHit(float px, float py, float pr) const;

    // 振り子の最大振れ角（60度）
    static constexpr float PENDULUM_MAX_SWING = 1.0472f;

    // 現在の振り子球のワールド座標を取得する（3D描画・3D判定用）
    void GetPendulumPos(float& hx, float& hy, float& hz) const;

    // 3D空間に直接描画する（地獄の振り子）
    void Draw3D() const;

    // タイプ取得
    TrapType GetType() const { return type_; }

    // コピー禁止、ムーブ許可
    Trap(const Trap&) = delete;
    Trap& operator=(const Trap&) = delete;
    Trap(Trap&&) = default;
    Trap& operator=(Trap&&) = default;

private:
    // ============================================================
    // 画像リソース
    // ============================================================
    int graphHandle_ = -1; // ハンマー画像ハンドル

    // ============================================================
    // 基本情報
    // ============================================================
    TrapType type_ = TRAP_ROTATE; // トラップの種類
    float x_ = 0.0f;              // ワールドX座標
    float y_ = 0.0f;              // ワールドY座標

    // ============================================================
    // 汎用パラメータ
    // 回転: p1=腕の長さ, p2=回転速度, p3=ハンマー半径
    // 上下: p1=レーザー幅, p2=移動速度, p3=移動範囲
    // ============================================================
    float p1_ = 0.0f;
    float p2_ = 0.0f;
    float p3_ = 0.0f;

    // ============================================================
    // 動的状態
    // ============================================================
    float angle_ = 0.0f;   // 回転角度（ラジアン）
    float offsetY_ = 0.0f; // 上下移動オフセット
};