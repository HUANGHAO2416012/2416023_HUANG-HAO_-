#pragma once
#include "DxLib.h"

// ============================================================
// Player クラス
// プレイヤー（猫の入ったボール）の位置・速度・半径を管理する。
// 物理演算（重力・ジャンプ・着地）は Game::UpdatePlayer、
// 見た目（3D モデル）は CatBall が担当する。
//
// 座標系：X = 進行方向、Y = 高さ（床が 0）。プレイヤーは常に Z = 0。
// ============================================================
class Player
{
public:
    Player(void) = default;

    // 初期化：半径を設定し、スタート地点（X = 0 の床の上）に置く
    void Init(float radius);

    // ============================================================
    // 位置・速度
    // ============================================================
    float GetX(void) const { return x_; }
    float GetY(void) const { return y_; }
    void  SetPosition(float x, float y) { x_ = x; y_ = y; }

    float GetVX(void) const { return vx_; }
    float GetVY(void) const { return vy_; }
    void  SetVelocity(float vx, float vy) { vx_ = vx; vy_ = vy; }

    VECTOR GetPos3D(void) const { return VGet(x_, y_, 0.0f); }

    // ============================================================
    // その他
    // ============================================================
    float GetRadius(void) const { return radius_; }

    // 転がった角度（ラジアン）。滑らずに転がるので「進んだ距離 ÷ 半径」
    float GetRollAngle(void) const { return x_ / radius_; }

    // 表示するか（死亡演出中は非表示にする）
    bool IsVisible(void) const { return visible_; }
    void SetVisible(bool visible) { visible_ = visible; }

private:
    float x_ = 0.0f;          // ワールドX座標
    float y_ = 0.0f;          // ワールドY座標（球の中心の高さ）
    float vx_ = 0.0f;         // X方向の速度（1/60 秒あたり）
    float vy_ = 0.0f;         // Y方向の速度（1/60 秒あたり）
    float radius_ = 35.0f;    // 当たり判定の半径
    bool  visible_ = true;    // 表示フラグ
};
