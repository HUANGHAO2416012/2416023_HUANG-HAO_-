#pragma once
#include "DxLib.h"

// ============================================================
// Player クラス
// プレイヤー（主人公のボール）を管理する。
//
// ・画像の読み込み・解放
// ・位置・半径・描画倍率・自転角度の保持
// ・物理演算用の速度ベクトル（vx, vy）の保持
// ・3D空間投影のための「高さ（height_）」の管理
// ・複数画像による回転アニメーション（フレーム）の管理
// ============================================================
class Player
{
public:

    // ---- 定数：角度・数学 ----
    static constexpr float PI = 3.14159265358979323846f; // 円周率
    static constexpr float TWO_PI = 2.0f * PI;           // 2π（1回転分の角度）

    // ---- 定数：デフォルト値 ----
    static constexpr float DEFAULT_RADIUS = 20.0f; // デフォルトの当たり判定半径
    static constexpr float RADIUS_SCALE = 0.5f;    // 画像サイズから半径を求める係数

    // ============================================================
    // 構築・破棄
    // ============================================================
    Player(void);
    ~Player(void);

    // ============================================================
    // 公開メソッド：初期化・更新・描画
    // ============================================================

    // 初期化：画像を読み込み、位置・半径・倍率を設定する
    bool Init(const char* graphPath, float x, float y, float radius, float scale = 1.0f);

    // 初期化（半径自動計算版）：画像の短辺 × scale × RADIUS_SCALE を半径とする
    bool InitAutoRadius(const char* graphPath, float x, float y, float scale);

    // 更新：自転角度を進め、-2π ～ 2π に正規化する
    void Update(void);

    // ★ 2.5D/3D 投影用描画：スクリーン座標と奥行きスケールを受け取って描画する
    //   メンバ変数を変更しないため const を付与
    void Draw(float screenX, float screenY, float depthScale) const;

    // ============================================================
    // 弾道物理と照準（エイム）システム
    // ※跑酷モードでは照準は使用しないが、互換性のため残す
    // ============================================================
    void SetVelocity(float vx, float vy) { vx_ = vx; vy_ = vy; }
    float GetVX() const { return vx_; }
    float GetVY() const { return vy_; }
    void Stop() { vx_ = 0.0f; vy_ = 0.0f; }
    bool IsMoving() const { return (vx_ * vx_ + vy_ * vy_) > 1.0f; }

    void SetAimAngle(float angle) { aimAngle_ = angle; }
    float GetAimAngle() const { return aimAngle_; }
    void AddAimAngle(float delta);
    void SetAiming(bool aiming) { isAiming_ = aiming; }
    bool IsAiming() const { return isAiming_; }

    // ============================================================
    // セッター / ゲッター
    // ============================================================
    void SetSpinSpeed(float speed) { spinSpeed_ = speed; }
    void  SetScale(float scale) { scale_ = scale; }
    float GetScale(void) const { return scale_; }

    float GetX(void) const { return x_; }
    float GetY(void) const { return y_; }
    void  SetPosition(float x, float y) { x_ = x; y_ = y; }

    float GetRadius(void) const { return radius_; }
    bool IsLoaded(void) const { return graphHandle_ != -1; }
    int GetGraphHandle() const { return graphHandle_; }

    // 3D投影用：地面からの高さ（身長）の取得
    float GetHeight() const { return height_; }

    // ★ 追加：現在の自転角度（ラジアン）を取得する（2D描画回転用）
    float GetSpinAngle() const { return spin_; }

private:

    // ============================================================
    // 画像リソース
    // ============================================================
    int graphHandle_ = -1; // 画像ハンドル（-1 = 未読み込み）
    int graphW_ = 0;       // 画像の幅（ピクセル）
    int graphH_ = 0;       // 画像の高さ（ピクセル）

    // ============================================================
    // 物理・描画パラメータ
    // ============================================================
    float x_ = 0.0f;       // ワールドX座標（地面の位置）
    float y_ = 0.0f;       // ワールドY座標（地面の位置）
    float radius_ = 0.0f;  // 当たり判定半径
    float scale_ = 1.0f;   // 描画倍率（1.0 = 原寸）
    float height_ = 30.0f; // 3D投影用の高さ（地面から中心まで）

    // ============================================================
    // 回転パラメータ
    // ============================================================
    float spin_ = 0.0f;      // 自身の自転角度（ラジアン）
    float spinSpeed_ = 0.0f; // 自転速度（ラジアン/フレーム）

    // ============================================================
    // 弾道物理と照準用メンバ変数
    // ============================================================
    float vx_ = 0.0f;        // X軸の移動速度（ピクセル/フレーム）
    float vy_ = 0.0f;        // Y軸の移動速度（ピクセル/フレーム）
    float aimAngle_ = 0.0f;  // 照準の角度（度数法、右向き0度）
    bool  isAiming_ = false; // 照準モード中かどうかのフラグ
};