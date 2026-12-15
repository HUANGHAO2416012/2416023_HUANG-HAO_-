#include "Player.h"

// ============================================================
// コンストラクタ
// 全てのメンバ変数を初期化子リストで明示的に初期化する。
// ============================================================
Player::Player(void)
    : graphHandle_(-1)                   // 画像ハンドル（未読み込み状態）
    , graphW_(0)                         // 画像の幅
    , graphH_(0)                         // 画像の高さ
    , x_(0.0f)                           // 初期X座標（地面）
    , y_(0.0f)                           // 初期Y座標（地面）
    , radius_(DEFAULT_RADIUS)            // 当たり判定半径
    , scale_(1.0f)                       // 描画倍率
    , height_(30.0f)                     // 2.5D用の高さ（初期値）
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
    graphHandle_ = LoadGraph(graphPath);
    if (graphHandle_ == -1) return false;

    GetGraphSize(graphHandle_, &graphW_, &graphH_);

    x_ = x;
    y_ = y;
    radius_ = radius;
    scale_ = scale;
    // 2.5D表現のため、見た目の高さを半径の1.5倍に設定
    height_ = radius_ * 1.5f;
    spin_ = 0.0f;

    return true;
}

// ============================================================
// 初期化（半径自動計算版）
// ============================================================
bool Player::InitAutoRadius(const char* graphPath, float x, float y, float scale)
{
    graphHandle_ = LoadGraph(graphPath);
    if (graphHandle_ == -1) return false;

    GetGraphSize(graphHandle_, &graphW_, &graphH_);

    x_ = x;
    y_ = y;
    scale_ = scale;
    spin_ = 0.0f;

    // 画像の短辺を基準に半径を自動計算
    const float shortSide = static_cast<float>(graphW_ < graphH_ ? graphW_ : graphH_);
    const float displaySize = shortSide * scale;
    radius_ = displaySize * RADIUS_SCALE;

    // ★ 2.5D用：球の高さを半径の1.5倍に設定（見た目が立つように）
    height_ = radius_ * 1.5f;

    return true;
}

// ============================================================
// 更新（自転アニメーション）
// ============================================================
void Player::Update(void)
{
    spin_ += spinSpeed_;
    if (spin_ > TWO_PI) spin_ -= TWO_PI;
    else if (spin_ < -TWO_PI) spin_ += TWO_PI;
}

// ============================================================
// ★ 修正：2.5D描画（纸が机の上に立っているような表現）
// ============================================================
void Player::Draw(float screenX, float screenY, float depthScale) const
{
    if (graphHandle_ == -1) return;

    // screenX, screenY は「地面（机の表面）の座標」として扱う
    const int drawX = static_cast<int>(screenX);
    const int drawY = static_cast<int>(screenY);

    // 1. 地面の楕円形の影を描画
    // 横に広く、縦に極端に潰すことで「机の上に落ちた影」を表現
    int shadowW = static_cast<int>(radius_ * 1.5f * depthScale);
    int shadowH = static_cast<int>(radius_ * 0.4f * depthScale);

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
    DrawOval(drawX, drawY, shadowW, shadowH, GetColor(0, 0, 0), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    // 2. 球体本体の描画（★ 紙が立つように底辺を基準にする）
    int gw, gh;
    GetGraphSize(graphHandle_, &gw, &gh);

    // 縦方向を少しだけ圧縮して、上から見下ろしている感（遠近感）を出す
    float finalScaleX = scale_ * depthScale;
    float finalScaleY = scale_ * depthScale * 0.85f; // 縦に15%圧縮

    // ★ 超重要：回転の中心を (画像の中心X, 画像の底辺Y) に設定する
    // これにより、球体の「底辺」が必ず地面の影の上に接地します
    int anchorX = gw / 2;
    int anchorY = gh; // 底辺

    DrawRotaGraph3(
        drawX,
        drawY,          // 地面の座標（影の中心）
        anchorX,
        anchorY,
        finalScaleX,
        finalScaleY,
        spin_,          // 自転角度
        graphHandle_,
        TRUE
    );
}

// ============================================================
// 照準角度の加算（360度全方位対応）
// ============================================================
void Player::AddAimAngle(float delta)
{
    aimAngle_ += delta;

    // 0度～360度のループ処理
    if (aimAngle_ < 0.0f) aimAngle_ += 360.0f;
    if (aimAngle_ >= 360.0f) aimAngle_ -= 360.0f;
}