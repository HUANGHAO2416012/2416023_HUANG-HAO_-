#pragma once
#include "DxLib.h"

// ============================================================
// Portal クラス
// ステージのゴールとなるポータル（ワープゲート）を管理する。
//
// ・位置とサイズ、画像ハンドルを保持する
// ・3D空間への投影描画のため、座標とサイズのGetterを公開する
// ============================================================
class Portal
{
public:

    // ---- 定数：デフォルトサイズ ----
    static constexpr float DEFAULT_PORTAL_WIDTH = 100.0f; // デフォルトの幅
    static constexpr float DEFAULT_PORTAL_HEIGHT = 200.0f; // デフォルトの高さ

    // ---- 定数：汎用係数 ----
    static constexpr float HALF_SCALE = 0.5f; // 中心座標から端を求める係数

    // ============================================================
    // 構築・破棄
    // ============================================================
    Portal(void);
    ~Portal(void);

    // ============================================================
    // 公開メソッド
    // ============================================================

    // 初期化：画像読み込みと座標・サイズ設定
    bool Init(const char* graphPath, float x, float y, float width, float height);

    // 描画：カメラX座標を考慮して画面上の位置を計算する
    // ★ メンバ変数を変更しないため const を付与
    void Draw(float cameraX) const;

    // 画像ハンドルの取得
    int GetGraphHandle() const { return graphHandle_; }

    // ワールドX座標の取得
    float GetX(void) const { return x_; }

    // ワールドY座標の取得
    float GetY(void) const { return y_; }

    // 幅の取得
    float GetWidth(void) const { return width_; }

    // 高さの取得
    float GetHeight(void) const { return height_; }

private:
    // ============================================================
    // 画像リソース
    // ============================================================
    int graphHandle_ = -1; // 画像ハンドル（-1 = 未読み込み）

    // ============================================================
    // 位置とサイズ
    // ============================================================
    float x_ = 0.0f;      // ワールドX座標（中心）
    float y_ = 0.0f;      // ワールドY座標（中心）
    float width_ = 0.0f;  // 幅
    float height_ = 0.0f; // 高さ
};