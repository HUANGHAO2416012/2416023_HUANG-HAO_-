#pragma once
#include "DxLib.h"

// ============================================================
// Portal クラス
// ステージのゴール（サイバー風のゲート）を管理する。
// 画像は使わず、柱・梁・回転する光の輪をコードで描く。
// プレイヤーがゲートの X 座標に到達したらクリア。
// ============================================================
class Portal
{
public:
    // ---- 定数：ゲートの形 ----
    static constexpr float PILLAR_Z = 190.0f;      // 柱の Z 位置（左右対称）
    static constexpr float HEIGHT = 300.0f;        // ゲートの高さ
    static constexpr float RING_RADIUS_Y = 120.0f; // 光の輪の縦半径
    static constexpr float RING_RADIUS_Z = 140.0f; // 光の輪の横半径
    static constexpr float RING_CENTER_Y = 140.0f; // 光の輪の中心の高さ

    // ============================================================
    // 公開メソッド
    // ============================================================
    void Init(float x) { x_ = x; }

    // 不透明部分（柱・梁）
    void DrawSolid(float time) const;

    // 発光部分（光の輪・柱のネオン）。Effects::BeginGlow〜EndGlow の間で呼ぶ
    void DrawGlow(float time) const;

    float GetX(void) const { return x_; }

private:
    float x_ = 0.0f; // ゲートの X 座標
};
