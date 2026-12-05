#include "Player.h"

// ============================================================
// コンストラクタ
// 全てのメンバ変数を初期化子リストで明示的に初期化する。
// ============================================================
Player::Player(void)
    : graphHandle_(-1)                   // 画像ハンドル（未読み込み状態）
    , graphW_(0)                         // 画像の幅
    , graphH_(0)                         // 画像の高さ
    , x_(0.0f)                           // 初期X座標
    , y_(0.0f)                           // 初期Y座標
    , radius_(DEFAULT_RADIUS)            // 当たり判定半径
    , scale_(1.0f)                       // 描画倍率
    , spin_(0.0f)                        // 自転角度
    , spinSpeed_(0.0f)                   // 自転速度
{
}

// ============================================================
// デストラクタ
// 読み込んだ画像リソースを安全に解放する。
// ============================================================
Player::~Player(void)
{
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
        graphHandle_ = -1; // 二重解放防止のため無効値を代入
    }
}

// ============================================================
// 初期化（指定半径版）
// ============================================================
bool Player::Init(const char* graphPath, float x, float y, float radius, float scale)
{
    // 画像の読み込み
    graphHandle_ = LoadGraph(graphPath);
    if (graphHandle_ == -1)
    {
        return false; // 読み込み失敗
    }

    // 画像サイズを取得
    GetGraphSize(graphHandle_, &graphW_, &graphH_);

    // パラメータの反映
    x_ = x;
    y_ = y;
    radius_ = radius;
    scale_ = scale;
    spin_ = 0.0f; // 自転角度をリセット

    return true;
}

// ============================================================
// 初期化（半径自動計算版）
// ============================================================
bool Player::InitAutoRadius(const char* graphPath, float x, float y, float scale)
{
    // 画像の読み込み
    graphHandle_ = LoadGraph(graphPath);
    if (graphHandle_ == -1)
    {
        return false;
    }

    GetGraphSize(graphHandle_, &graphW_, &graphH_);

    x_ = x;
    y_ = y;
    scale_ = scale;
    spin_ = 0.0f;

    // 画像の短辺を基準に半径を自動計算
    // int から float への変換は static_cast で明示（C4244 警告対策）
    const float shortSide = static_cast<float>(graphW_ < graphH_ ? graphW_ : graphH_);
    const float displaySize = shortSide * scale;
    radius_ = displaySize * RADIUS_SCALE;

    return true;
}

// ============================================================
// 更新（自転アニメーション）
// ============================================================
void Player::Update(void)
{
    // 自転角度を加算
    spin_ += spinSpeed_;

    // 角度を -2π ～ 2π の範囲に正規化（オーバーフロー防止）
    if (spin_ > TWO_PI)
    {
        spin_ -= TWO_PI;
    }
    else if (spin_ < -TWO_PI)
    {
        spin_ += TWO_PI;
    }
}

// ============================================================
// 描画
// ============================================================
void Player::Draw(float screenX, float screenY, float sceneAngle, bool followScene)
{
    // 画像が未読み込みの場合は描画しない
    if (graphHandle_ == -1)
    {
        return;
    }

    // スクリーン座標を整数に変換（ピクセル単位での描画）
    const int drawX = static_cast<int>(screenX);
    const int drawY = static_cast<int>(screenY);

    // シーン回転に追従するかで最終的な描画角度を決定
    const float drawAngle = followScene ? (sceneAngle + spin_) : spin_;

    // 画像の回転描画
    DrawRotaGraph(
        drawX,
        drawY,
        scale_,             // 描画倍率
        drawAngle,          // 回転角度（ラジアン）
        graphHandle_,
        TRUE                // 透過色を有効にする
    );
}

// ============================================================
// ★ 追加：照準角度の加算
// 上下キーの入力を受け取り、角度を制限する。
// ============================================================
void Player::AddAimAngle(float delta)
{
    // 角度を加算
    aimAngle_ += delta;

    // 角度制限：右方向（-80度 ～ +80度）の範囲に収める
    // （左側に発射して詰むのを防ぐため、正面より少し後ろまでに制限）
    if (aimAngle_ < -80.0f)
    {
        aimAngle_ = -80.0f;
    }
    if (aimAngle_ > 80.0f)
    {
        aimAngle_ = 80.0f;
    }
}