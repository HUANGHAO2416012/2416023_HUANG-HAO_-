#pragma once
#include "DxLib.h"
#include "Config.h"

// ============================================================
// Trap クラス
// ステージ上のトラップ（障害物）を管理する。
//
// 対応する種類：
//   ・TRAP_ROTATE  : 回転ハンマー（中心軸＋2本の腕＋ハンマー）
//   ・TRAP_VERTICAL: 上下移動レーザー（長方形のビーム）
//
// 各インスタンスが独立した位置・状態を持つため、
// UI / Game のような全 static クラスではなく通常クラス。
// ============================================================
class Trap
{
public:
    // ---- 定数：角度・共通 ----
    static constexpr float PI = 3.14159265358979323846f; // 円周率
    static constexpr float TWO_PI = 2.0f * PI;               // 2π（1回転）
    static constexpr float HALF_SCALE = 0.5f;                // 半分を求める係数

    // ---- 定数：上下移動トラップ ----
    static constexpr float VERTICAL_SPEED_SCALE = 100.0f; // 上下移動のピクセル変換倍率
    static constexpr float VERTICAL_LASER_HEIGHT = 20.0f;  // 上下移動レーザーの厚み

    // ---- 定数：回転トラップ ----
    static constexpr int HAMMER_COUNT = 2; // ハンマーの本数（中心から正反対に2本）

    // ---- 定数：描画 ----
    static constexpr int CENTER_RADIUS = 8;  // 回転軸の半径
    static constexpr int ARM_LINE_THICKNESS = 3; // 腕（線）の太さ
    static constexpr int CIRCLE_DIV = 32; // 代用円の分割数

    // ---- 定数：色（ネオン風）----
    // 中心軸の色（グレー）
    static constexpr int COLOR_CENTER_R = 80;
    static constexpr int COLOR_CENTER_G = 80;
    static constexpr int COLOR_CENTER_B = 80;

    // 腕（線）の色（明るいグレー）
    static constexpr int COLOR_ARM_R = 120;
    static constexpr int COLOR_ARM_G = 120;
    static constexpr int COLOR_ARM_B = 120;

    // ハンマー代用円の色（赤）
    static constexpr int COLOR_HAMMER_R = 255;
    static constexpr int COLOR_HAMMER_G = 60;
    static constexpr int COLOR_HAMMER_B = 60;

    // レーザー塗りつぶし色（赤）
    static constexpr int COLOR_LASER_FILL_R = 255;
    static constexpr int COLOR_LASER_FILL_G = 50;
    static constexpr int COLOR_LASER_FILL_B = 50;

    // レーザー枠線色（白）
    static constexpr int COLOR_LASER_BORDER_R = 255;
    static constexpr int COLOR_LASER_BORDER_G = 255;
    static constexpr int COLOR_LASER_BORDER_B = 255;

    // ============================================================
    // 構築・破棄
    // ============================================================

    // コンストラクタ：全メンバを初期化する
    Trap(void);

    // デストラクタ：画像ハンドルを解放する
    ~Trap(void);

    // ============================================================
    // 公開メソッド
    // ============================================================

    // 初期化：ステージデータ（TrapData）からパラメータを設定する
    bool Init(const TrapData& data);

    // 更新：毎フレーム呼ばれる。timeScale で時間減速を適用する
    void Update(float timeScale);

    // 描画：横スクロールに対応するため、カメラのX座標を受け取る
    void Draw(float cameraX);

    // 当たり判定：プレイヤーのワールド座標(px, py)と半径(pr)と衝突するか
    bool CheckHit(float px, float py, float pr);

    // ============================================================
    // 特殊メンバ関数
    // コピーは禁止（罠の重複生成を防ぐ）、ムーブ（所有権移動）は許可
    // ============================================================
    Trap(const Trap&) = delete;
    Trap& operator=(const Trap&) = delete;
    Trap(Trap&&) = default;
    Trap& operator=(Trap&&) = default;

private:
    // ============================================================
    // 画像リソース
    // ============================================================
    int graphHandle_ = -1; // ハンマー画像のハンドル（-1 = 未読み込み）

    // ============================================================
    // トラップの基本情報
    // ============================================================
    TrapType type_ = TRAP_ROTATE; // トラップの種類（デフォルト：回転）
    float x_ = 0.0f;              // ワールドX座標
    float y_ = 0.0f;              // ワールドY座標

    // ============================================================
    // 汎用パラメータ（種類によって意味が変わる）
    //
    // 【TRAP_ROTATE】
    //   p1_ = 腕の長さ
    //   p2_ = 回転速度（ラジアン/フレーム）
    //   p3_ = ハンマーの半径
    //
    // 【TRAP_VERTICAL】
    //   p1_ = レーザーの幅
    //   p2_ = 上下移動の速度
    //   p3_ = 上下移動の最大範囲（±この値の間で往復）
    // ============================================================
    float p1_ = 0.0f; // 汎用パラメータ1
    float p2_ = 0.0f; // 汎用パラメータ2
    float p3_ = 0.0f; // 汎用パラメータ3

    // ============================================================
    // 動的状態
    // ============================================================
    float angle_ = 0.0f; // 【回転用】現在の回転角度（ラジアン、0～2πに正規化）
    float offsetY_ = 0.0f; // 【上下移動用】中心座標からのY軸オフセット
};