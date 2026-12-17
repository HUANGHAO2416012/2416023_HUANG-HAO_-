#include <cstdio>
#include "Hud.h"
#include "Input.h"
#include "UI.h"
#include "Capture.h"   // 自動プレイ（紹介動画用）

// ============================================================
// 内部定数
// ============================================================
namespace {
    constexpr float FRAME_SEC = 1.0f / 60.0f;
    constexpr float S = Config::UI_SCALE;

    // 左上のパネル
    constexpr int PANEL_W = static_cast<int>(340 * S);   // パネルの幅
    constexpr int PROGRESS_H = static_cast<int>(6 * S);  // 進行バーの太さ
    constexpr int TEXT_ROW = static_cast<int>(19 * S);   // ★条件の行の文字サイズ
}

// ============================================================
// コンストラクタ
// ============================================================
Hud::Hud(void)
{
    Reset();
}

void Hud::Reset(void)
{
    timeScale_ = Config::NORMAL_TIME_SCALE;
    energy_ = Config::SLOW_ENERGY_MAX;
    slowUsed_ = 0.0f;
    pressed_ = false;
    slowing_ = false;
    prevSlowing_ = false;
    exhausted_ = false;
}

// ============================================================
// マウスが減速ボタンの上か
// ============================================================
bool Hud::IsMouseOnButton(void)
{
    int mx = 0, my = 0;
    GetMousePoint(&mx, &my);
    return mx >= Config::BUTTON_X1 && mx <= Config::BUTTON_X2 &&
        my >= Config::BUTTON_Y1 && my <= Config::BUTTON_Y2;
}

// ============================================================
// 更新
// ============================================================
void Hud::Update(void)
{
    const int mouse = GetMouseInput();
    const bool mousePressed =
        (IsMouseOnButton() && (mouse & MOUSE_INPUT_LEFT) != 0) ||
        ((mouse & MOUSE_INPUT_RIGHT) != 0);
    const bool padPressed =
        Input::IsPadPressed(PAD_INPUT_L) ||
        Input::IsPadPressed(PAD_INPUT_B); // A ボタンはジャンプに使うため B / L で減速
    const bool keyPressed = (CheckHitKey(KEY_INPUT_Z) != 0);
    pressed_ = Demo::IsActive() ? Demo::SlowHeld() : (mousePressed || keyPressed || padPressed);

    // ---- エネルギー ----
    // 空になったら、少し回復するまで使えない（押しっぱなしで小刻みに使えないように）
    if (exhausted_ && energy_ >= Config::SLOW_ENERGY_MIN_START)
    {
        exhausted_ = false;
    }

    prevSlowing_ = slowing_;
    slowing_ = pressed_ && !exhausted_ && energy_ > 0.0f;

    if (slowing_)
    {
        energy_ -= FRAME_SEC;
        slowUsed_ += FRAME_SEC;
        if (energy_ <= 0.0f)
        {
            energy_ = 0.0f;
            exhausted_ = true;
        }
    }
    else
    {
        energy_ += Config::SLOW_ENERGY_RECHARGE * FRAME_SEC;
        if (energy_ > Config::SLOW_ENERGY_MAX) energy_ = Config::SLOW_ENERGY_MAX;
    }

    // ---- 時間倍率をなめらかに目標値へ近づける ----
    const float target = slowing_ ? Config::SLOW_TIME_SCALE : Config::NORMAL_TIME_SCALE;
    timeScale_ += (target - timeScale_) * Config::TIME_SCALE_LERP;
}

float Hud::GetSlowAmount(void) const
{
    const float range = Config::NORMAL_TIME_SCALE - Config::SLOW_TIME_SCALE;
    float a = (Config::NORMAL_TIME_SCALE - timeScale_) / range;
    if (a < 0.0f) a = 0.0f;
    if (a > 1.0f) a = 1.0f;
    return a;
}

// ============================================================
// 左上：ステージ名・進行バー・★3 の条件（パネル）
//
//   LV.01  BOOT SEQUENCE
//   ━━━━━━━━━━━━━━━━━━━━  ← 進行バー
//   ★ CLEAR                 GOAL
//   ★ SLOW ≦ 0.5s           0.0s   ← 守れていれば黄色の★、超えたら赤
//   ★ JUMP ≦ 3              0
// ============================================================
void Hud::DrawTop(const TopInfo& info) const
{
    char buf[128];
    const int pad = static_cast<int>(12 * S);
    const int x1 = MARGIN;
    const int y1 = MARGIN;
    const int x2 = x1 + PANEL_W;
    const int rowH = TEXT_ROW + static_cast<int>(8 * S);
    const int y2 = y1 + pad + TEXT_MEDIUM + static_cast<int>(10 * S) + PROGRESS_H
        + static_cast<int>(12 * S) + rowH * 3 + pad / 2;

    UI::DrawPanel(x1, y1, x2, y2, Config::COL_CYAN_DIM());

    // ステージ番号と名前
    int x = x1 + pad;
    int y = y1 + pad;
    sprintf_s(buf, "LV.%02d", info.levelIndex + 1);
    UI::DrawTextAt(x, y, buf, Config::COL_CYAN(), TEXT_MEDIUM);
    UI::DrawTextAt(x + UI::GetTextWidth(buf, TEXT_MEDIUM) + pad, y, info.name, Config::COL_WHITE(), TEXT_MEDIUM);
    y += TEXT_MEDIUM + static_cast<int>(10 * S);

    // 進行バー
    float p = info.progress;
    if (p < 0.0f) p = 0.0f;
    if (p > 1.0f) p = 1.0f;
    const int barW = PANEL_W - pad * 2;
    DrawBox(x, y, x + barW, y + PROGRESS_H, Config::COL_BG(), TRUE);
    DrawBox(x, y, x + static_cast<int>(barW * p), y + PROGRESS_H, Config::COL_CYAN(), TRUE);
    const int headX = x + static_cast<int>(barW * p);
    DrawBox(headX - 2, y - 4, headX + 2, y + PROGRESS_H + 4, Config::COL_MAGENTA(), TRUE);
    y += PROGRESS_H + static_cast<int>(12 * S);

    // ★3 の条件（1 行ずつ）
    const bool slowOk = slowUsed_ <= info.parSlow + 0.001f;
    const bool jumpOk = info.jumps <= info.parJumps;

    struct Row { int state; char label[48]; char value[32]; };
    // state: 0 = まだ（ゴール前）、1 = 守れている、2 = 失敗
    Row rows[3];
    rows[0].state = 0;
    sprintf_s(rows[0].label, "%s", "CLEAR");
    sprintf_s(rows[0].value, "%s", "GOAL");
    rows[1].state = slowOk ? 1 : 2;
    sprintf_s(rows[1].label, "SLOW ≦ %.1fs", info.parSlow);
    sprintf_s(rows[1].value, "%.1fs", slowUsed_);
    rows[2].state = jumpOk ? 1 : 2;
    sprintf_s(rows[2].label, "JUMP ≦ %d", info.parJumps);
    sprintf_s(rows[2].value, "%d", info.jumps);

    const int starR = static_cast<int>(9 * S);
    const int starInner = static_cast<int>(4 * S);
    for (int i = 0; i < 3; i++)
    {
        const int cy = y + TEXT_ROW / 2;
        unsigned int starCol = Config::COL_CYAN();
        unsigned int textCol = Config::COL_WHITE();
        unsigned int valueCol = Config::COL_GRAY();
        bool filled = false;
        if (rows[i].state == 1) { starCol = Config::COL_YELLOW(); filled = true; valueCol = Config::COL_GREEN(); }
        if (rows[i].state == 2) { starCol = Config::COL_RED(); textCol = Config::COL_GRAY(); valueCol = Config::COL_RED(); }

        UI::DrawStar(x + starR, cy, starR, starInner, starCol, filled);
        UI::DrawTextAt(x + starR * 2 + pad, y, rows[i].label, textCol, TEXT_ROW);
        const int vw = UI::GetTextWidth(rows[i].value, TEXT_ROW);
        UI::DrawTextAt(x2 - pad - vw, y, rows[i].value, valueCol, TEXT_ROW);
        y += rowH;
    }
}

// ============================================================
// 左下：時間減速ゲージ
// ============================================================
void Hud::DrawGauge(void) const
{
    const int x1 = Config::BUTTON_X1;
    const int y1 = Config::BUTTON_Y1;
    const int x2 = Config::BUTTON_X2;
    const int y2 = Config::BUTTON_Y2;

    // パネル
    const unsigned int accent = slowing_ ? Config::COL_CYAN() : Config::COL_CYAN_DIM();
    UI::DrawPanel(x1, y1, x2, y2, accent);

    // 見出し
    const int pad = static_cast<int>(10 * S);
    UI::DrawTextAt(x1 + pad, y1 + pad, "TIME DILATION",
        slowing_ ? Config::COL_CYAN() : Config::COL_WHITE(), TEXT_SMALL);

    // ゲージ（目盛り付き）。残りが少ないと黄色、エネルギー切れは赤
    const float ratio = GetEnergyRatio();
    const unsigned int barColor = exhausted_ ? Config::COL_RED()
        : (ratio < 0.3f ? Config::COL_YELLOW() : Config::COL_CYAN());
    const int gx1 = x1 + pad;
    const int gx2 = x2 - pad;
    const int gy1 = y1 + pad + TEXT_SMALL + static_cast<int>(8 * S);
    const int gy2 = gy1 + static_cast<int>(14 * S);
    const float segW = static_cast<float>(gx2 - gx1) / GAUGE_SEGMENTS;
    const int lit = static_cast<int>(ratio * GAUGE_SEGMENTS + 0.999f);
    for (int i = 0; i < GAUGE_SEGMENTS; i++)
    {
        const int sx1 = gx1 + static_cast<int>(segW * i) + 1;
        const int sx2 = gx1 + static_cast<int>(segW * (i + 1)) - 1;
        if (i < lit)
        {
            DrawBox(sx1, gy1, sx2, gy2, barColor, TRUE);
        }
        else
        {
            DrawBox(sx1, gy1, sx2, gy2, Config::COL_STAR_OFF(), FALSE);
        }
    }

    // 操作説明と倍率
    char buf[64];
    sprintf_s(buf, "Z / RMB   x%.2f", timeScale_);
    UI::DrawTextAt(gx1, gy2 + static_cast<int>(8 * S), buf, Config::COL_GRAY(), TEXT_SMALL);
}
