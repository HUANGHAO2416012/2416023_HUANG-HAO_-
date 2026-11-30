#include "Trap.h"
#include <cmath>

// ============================================================
// コンストラクタ
// 全メンバを明示的に初期化する。
// ============================================================
Trap::Trap(void)
    : graphHandle_(-1)          // 画像ハンドル（-1 = 未読み込み）
    , type_(TRAP_ROTATE)        // 種類（デフォルト：回転）
    , x_(0.0f)                  // ワールドX座標
    , y_(0.0f)                  // ワールドY座標
    , p1_(0.0f)                 // 汎用パラメータ1
    , p2_(0.0f)                 // 汎用パラメータ2
    , p3_(0.0f)                 // 汎用パラメータ3
    , angle_(0.0f)              // 回転角度
    , offsetY_(0.0f)            // 上下移動オフセット
{
}

// ============================================================
// デストラクタ
// 画像ハンドルを解放する。
// ============================================================
Trap::~Trap(void)
{
    if (graphHandle_ != -1)
    {
        DeleteGraph(graphHandle_);
    }
}

// ============================================================
// 初期化
// LevelData から渡されたトラップデータを元に設定を行う。
// ============================================================
bool Trap::Init(const TrapData& data)
{
    // C スタイルキャストから static_cast に変更
    type_ = static_cast<TrapType>(data.type);

    // ワールド座標
    x_ = data.x;
    y_ = data.y;

    // 汎用パラメータ（種類によって意味は変わる）
    p1_ = data.p1;
    p2_ = data.p2;
    p3_ = data.p3;

    // 状態をリセット（再初期化にも対応）
    angle_ = 0.0f;
    offsetY_ = 0.0f;

    // 回転トラップの場合のみハンマー画像を読み込む
    if (type_ == TRAP_ROTATE)
    {
        graphHandle_ = LoadGraph("Data/Trap/hammer.png");

        // 画像がない場合は円で代用するため、エラーにはしない
        // （graphHandle_ == -1 のまま Draw 側で分岐する）
    }

    return true;
}

// ============================================================
// 更新
// 毎フレーム呼ばれる。timeScale で時間減速を適用する。
// ============================================================
void Trap::Update(float timeScale)
{
    if (type_ == TRAP_ROTATE)
    {
        // 【回転トラップ】回転速度 p2_ に時間倍率を掛けて角度を進める
        angle_ += p2_ * timeScale;

        // 角度を 0 ～ 2π の範囲に正規化
        if (angle_ > TWO_PI)
        {
            angle_ -= TWO_PI;
        }
        else if (angle_ < 0.0f)
        {
            angle_ += TWO_PI;
        }
    }
    else if (type_ == TRAP_VERTICAL)
    {
        // 【上下移動トラップ】移動速度に時間倍率とピクセル変換倍率を掛ける
        offsetY_ += p2_ * timeScale * VERTICAL_SPEED_SCALE;

        // 移動範囲（±p3_）を超えたら方向を反転
        if (offsetY_ > p3_ || offsetY_ < -p3_)
        {
            p2_ = -p2_;

            // 範囲を超えないようにクランプ
            if (offsetY_ > p3_)
            {
                offsetY_ = p3_;
            }
            else if (offsetY_ < -p3_)
            {
                offsetY_ = -p3_;
            }
        }
    }
}

// ============================================================
// 描画
// カメラのX座標（cameraX）を受け取り、画面上の位置を計算する。
// ============================================================
void Trap::Draw(float cameraX)
{
    // カメラオフセットを引いてスクリーン座標に変換
    const int drawX = static_cast<int>(x_ - cameraX);
    const int drawY = static_cast<int>(y_ + offsetY_);

    if (type_ == TRAP_ROTATE)
    {
        // ------------------------------------------------------------
        // 【回転トラップ】中心軸＋2本の腕＋ハンマーを描画
        // ------------------------------------------------------------
        // 中心軸
        DrawCircle(drawX, drawY, CENTER_RADIUS,
            GetColor(COLOR_CENTER_R, COLOR_CENTER_G, COLOR_CENTER_B), TRUE);

        // 2 本のハンマーを 180 度反対側に描画
        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            // i=0 は現在の角度、i=1 は正反対（180度）
            const float a = angle_ + (i == 0 ? 0.0f : PI);

            // ハンマー中心のスクリーン座標
            const int hx = drawX + static_cast<int>(cosf(a) * p1_);
            const int hy = drawY + static_cast<int>(sinf(a) * p1_);

            // 腕（線）を描画
            DrawLine(drawX, drawY, hx, hy,
                GetColor(COLOR_ARM_R, COLOR_ARM_G, COLOR_ARM_B),
                ARM_LINE_THICKNESS);

            if (graphHandle_ != -1)
            {
                // 画像あり：短辺を基準に p3_ × 2 が直径になるよう倍率を計算
                int gw, gh;
                GetGraphSize(graphHandle_, &gw, &gh);

                const float baseSize = static_cast<float>(gw < gh ? gw : gh);
                const float s = (p3_ * 2.0f) / baseSize;

                // DrawRotaGraph3 は int 引数（中心座標は gw/2, gh/2 の int 除算）
                DrawRotaGraph3(hx, hy, gw / 2, gh / 2, s, s, 0.0,
                    graphHandle_, TRUE);
            }
            else
            {
                // 画像なし：赤い円で代用
                // DrawCircleAA は float 引数なので明示的に変換（C4244 対策）
                DrawCircleAA(
                    static_cast<float>(hx),
                    static_cast<float>(hy),
                    p3_,
                    CIRCLE_DIV,
                    GetColor(COLOR_HAMMER_R, COLOR_HAMMER_G, COLOR_HAMMER_B),
                    TRUE);
            }
        }
    }
    else if (type_ == TRAP_VERTICAL)
    {
        // ------------------------------------------------------------
        // 【上下移動トラップ】長方形のレーザーを描画
        // ------------------------------------------------------------
        const int w = static_cast<int>(p1_);                 // レーザーの幅
        const int h = static_cast<int>(VERTICAL_LASER_HEIGHT); // レーザーの厚み

        // 塗りつぶし（赤）
        DrawBox(drawX - w / 2, drawY - h / 2,
            drawX + w / 2, drawY + h / 2,
            GetColor(COLOR_LASER_FILL_R, COLOR_LASER_FILL_G, COLOR_LASER_FILL_B),
            TRUE);

        // 枠線（白）
        DrawBox(drawX - w / 2, drawY - h / 2,
            drawX + w / 2, drawY + h / 2,
            GetColor(COLOR_LASER_BORDER_R, COLOR_LASER_BORDER_G, COLOR_LASER_BORDER_B),
            FALSE);
    }
}

// ============================================================
// 当たり判定
// プレイヤーのワールド座標(px, py)と半径(pr)を受け取る。
// ============================================================
bool Trap::CheckHit(float px, float py, float pr)
{
    if (type_ == TRAP_ROTATE)
    {
        // ------------------------------------------------------------
        // 【回転トラップ】円と円の当たり判定
        // ------------------------------------------------------------
        for (int i = 0; i < HAMMER_COUNT; i++)
        {
            const float a = angle_ + (i == 0 ? 0.0f : PI);

            // ハンマーのワールド座標
            const float hx = x_ + cosf(a) * p1_;
            const float hy = y_ + sinf(a) * p1_;

            // プレイヤー中心とハンマー中心の差分
            const float dx = px - hx;
            const float dy = py - hy;

            // 当たり判定半径の合計
            const float r = pr + p3_;

            // 距離の二乗で判定（平方根を省略して高速化）
            if (dx * dx + dy * dy < r * r)
            {
                return true;
            }
        }
    }
    else if (type_ == TRAP_VERTICAL)
    {
        // ------------------------------------------------------------
        // 【上下移動トラップ】円と長方形の当たり判定
        // ------------------------------------------------------------
        const float rx = x_;                // 長方形の中心X
        const float ry = y_ + offsetY_;     // 長方形の中心Y（オフセット込み）
        const float rw = p1_;               // 長方形の幅
        const float rh = VERTICAL_LASER_HEIGHT; // 長方形の高さ

        // 長方形の四隅
        const float left = rx - rw * HALF_SCALE;
        const float right = rx + rw * HALF_SCALE;
        const float top = ry - rh * HALF_SCALE;
        const float bottom = ry + rh * HALF_SCALE;

        // プレイヤー中心から最も近い、長方形上の点を求める
        float nx = px;
        float ny = py;

        if (nx < left)   nx = left;
        if (nx > right)  nx = right;
        if (ny < top)    ny = top;
        if (ny > bottom) ny = bottom;

        // その点とプレイヤー中心との距離で判定
        const float dx = px - nx;
        const float dy = py - ny;
        if (dx * dx + dy * dy < pr * pr)
        {
            return true;
        }
    }

    return false;
}