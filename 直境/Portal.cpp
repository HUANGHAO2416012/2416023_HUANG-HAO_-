#include "Portal.h"

// ============================================================
// コンストラクタ
// 全メンバを明示的に初期化する。
// ============================================================
Portal::Portal(void)
    : graphHandle_(-1)                         // 画像ハンドル（-1 = 未読み込み）
    , x_(0.0f)                                 // ワールドX座標
    , y_(0.0f)                                 // ワールドY座標
    , width_(DEFAULT_PORTAL_WIDTH)             // 幅（デフォルト値）
    , height_(DEFAULT_PORTAL_HEIGHT)           // 高さ（デフォルト値）
{
}

// ============================================================
// デストラクタ
// 画像ハンドルを解放する。
// ============================================================
Portal::~Portal(void)
{
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
    }
}

// ============================================================
// 初期化
// 画像を読み込み、座標・サイズを設定する。
// ============================================================
bool Portal::Init(const char* graphPath, float x, float y, float width, float height)
{
    // 既に画像を読み込んでいる場合は一度解放する
    // （Init を複数回呼ばれた場合のメモリリーク防止）
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
        graphHandle_ = -1;
    }

    // 画像の読み込み
    graphHandle_ = LoadGraph(graphPath);
    if (graphHandle_ == -1)
    {
        return false;
    }

    // パラメータを反映
    x_ = x;
    y_ = y;
    width_ = width;
    height_ = height;

    return true;
}

// ============================================================
// 描画
// カメラX座標を考慮して画面上の位置を計算し、画像を描画する。
// ============================================================
void Portal::Draw(float cameraX) const
{
    // 未読み込みなら描画しない（早期リターン）
    if (graphHandle_ == -1)
    {
        return;
    }

    // カメラオフセットを引いてスクリーンX座標を計算
    // int への変換は static_cast で明示（C4244 対策）
    const int drawX = static_cast<int>(x_ - cameraX);

    // 中心座標から描画範囲（左上・右下）を計算
    const int left = drawX - static_cast<int>(width_ * HALF_SCALE);
    const int top = static_cast<int>(y_ - height_ * HALF_SCALE);
    const int right = drawX + static_cast<int>(width_ * HALF_SCALE);
    const int bottom = static_cast<int>(y_ + height_ * HALF_SCALE);

    // 画像を拡大描画
    DrawExtendGraph(left, top, right, bottom, graphHandle_, TRUE);
}