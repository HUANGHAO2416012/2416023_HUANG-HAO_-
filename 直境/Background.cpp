#include "Background.h"
#include "Config.h"     // ★変更：config.h → Config.h
#include <cmath>

// ============================================================
// コンストラクタ
// 全メンバを明示的に初期化する。
// ============================================================
Background::Background(void)
    : graphHandle_(-1)   // 画像ハンドル（-1 = 未読み込み）
    , scrollX_(0.0f)     // スクロールX座標
{
}

// ============================================================
// デストラクタ
// 画像ハンドルを解放する。
// ============================================================
Background::~Background(void)
{
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
    }
}

// ============================================================
// 初期化
// 背景画像を読み込む。
// ============================================================
bool Background::Init(const char* graphPath)
{
    // 再初期化（ステージのやり直しなど）の時は古い画像を先に解放する
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
        graphHandle_ = -1;
    }

    // 画像を読み込む
    graphHandle_ = LoadGraph(graphPath);

    // 読み込みに失敗したら false を返す
    return graphHandle_ != -1;
}

// ============================================================
// 更新
// カメラのX座標から背景のスクロール位置を計算する。
// ============================================================
void Background::Update(float timeScale, float cameraX)
{
    // timeScale は現状未使用（将来のスローモーション対応用）

    // カメラの移動量に視差係数を掛けて、背景のスクロール位置を計算
    scrollX_ = -cameraX * PARALLAX_FACTOR;

    // [-Config::SCREEN_W, 0] の範囲に折り返す
    // 描画側は「scrollX_ ～ scrollX_ + SCREEN_W」と
    // 「scrollX_ + SCREEN_W ～ scrollX_ + SCREEN_W * 2」の 2 枚を
    // 並べて描くため、scrollX_ が負であることが前提。
    scrollX_ = fmodf(scrollX_, Config::SCREEN_W);
    if (scrollX_ > 0.0f)
    {
        scrollX_ -= Config::SCREEN_W;
    }
}

// ============================================================
// 描画
// 背景画像を 2 枚並べて、画面幅ぶんの領域を覆う。
// ============================================================
void Background::Draw(void)
{
    // 未読み込みなら描画しない（早期リターン）
    if (graphHandle_ == -1)
    {
        return;
    }

    // float → int の変換は static_cast で明示（C4244 対策）
    const int scrollXInt = static_cast<int>(scrollX_);
    const int screenWInt = static_cast<int>(Config::SCREEN_W);
    const int screenHInt = static_cast<int>(Config::SCREEN_H);

    // 1 枚目の画像：scrollXInt ～ scrollXInt + screenWInt
    DrawExtendGraph(
        scrollXInt, 0,
        scrollXInt + screenWInt, screenHInt,
        graphHandle_, TRUE);

    // 2 枚目の画像：scrollXInt + screenWInt ～ scrollXInt + screenWInt * 2
    // 画面右側が空かないよう、1 枚目のすぐ右に配置する
    DrawExtendGraph(
        scrollXInt + screenWInt, 0,
        scrollXInt + screenWInt * 2, screenHInt,
        graphHandle_, TRUE);
}