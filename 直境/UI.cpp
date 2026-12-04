#include "UI.h"
#include "Input.h" 
#include <cmath>
#include <cstdio>

// ============================================================
// 静的メンバ変数の実体定義
// ============================================================
bool UI::s_mouseClicked = false;
int  UI::s_prevMouse = 0;
std::map<int, int> UI::s_fontCache;

// ============================================================
// 内部：フォントハンドル取得
// 同一サイズはキャッシュから返し、無ければ生成する。
// ============================================================
int UI::GetFontHandle(int size)
{
    auto it = s_fontCache.find(size);
    if (it != s_fontCache.end())
    {
        return it->second;
    }

    // 第3引数: 0=細体, 1=標準。第4引数: 4x4 アンチエイリアス
    int handle = CreateFontToHandle(
        "Meiryo", size, FONT_THICKNESS,
        DX_FONTTYPE_ANTIALIASING_4X4, DX_CHARSET_DEFAULT);

    // Meiryo が無い環境ではデフォルトフォントで代用
    if (handle == -1)
    {
        handle = CreateFontToHandle(
            nullptr, size, FONT_FALLBACK_THICKNESS,
            DX_FONTTYPE_ANTIALIASING_4X4, DX_CHARSET_DEFAULT);
    }

    s_fontCache[size] = handle;
    return handle;
}

// ============================================================
// マウス入力
// ============================================================

// 押しっぱなしではなく「押した瞬間」を検出する
void UI::UpdateMouse(void)
{
    int curr = GetMouseInput();

    s_mouseClicked = ((curr & MOUSE_INPUT_LEFT) != 0) &&
        ((s_prevMouse & MOUSE_INPUT_LEFT) == 0);

    s_prevMouse = curr;
}

// 左クリック「瞬間」を返す
bool UI::IsMouseClicked(void)
{
    return s_mouseClicked;
}

// ============================================================
// ボタン
// ============================================================

// ボタン構造体を生成（enabled は true で初期化）
Button UI::MakeButton(float x, float y, float w, float h,
    const char* label, ButtonStyle style)
{
    Button b;
    b.x = x;
    b.y = y;
    b.w = w;
    b.h = h;
    b.label = label;
    b.style = style;
    b.hovered = false;
    b.clicked = false;
    b.enabled = true;
    b.focused = false;
    return b;
}

// ボタンの状態更新
// ★マウスホバー / パッドフォーカス / マウスクリック / パッド A を判定
void UI::UpdateButton(Button& btn)
{
    // 無効ボタンは何もしない
    if (!btn.enabled)
    {
        btn.hovered = false;
        btn.clicked = false;
        return;
    }

    // マウス座標
    int mx, my;
    GetMousePoint(&mx, &my);

    // int → float へ明示変換（C4244 防御）
    const float fmx = static_cast<float>(mx);
    const float fmy = static_cast<float>(my);

    const bool mouseHovered =
        (fmx >= btn.x && fmx <= btn.x + btn.w &&
         fmy >= btn.y && fmy <= btn.y + btn.h);

    // ホバー = マウス or パッドフォーカス
    btn.hovered = mouseHovered || btn.focused;

    // クリック = マウス左クリック瞬間 or パッド A ボタン瞬間
    btn.clicked = false;
    if (mouseHovered && s_mouseClicked) btn.clicked = true;
    if (btn.focused && Input::IsPadTriggered(PAD_INPUT_A)) btn.clicked = true;
}

// ボタン内に中央寄せでラベルを描画（内部用）
void UI::DrawTextInBox(const char* text,
    int x1, int y1, int x2, int y2,
    unsigned int color, int size)
{
    int handle = GetFontHandle(size);

    int tw = GetDrawStringWidthToHandle(text, -1, handle);
    int th = size;

    int x = x1 + (x2 - x1 - tw) / 2;
    int y = y1 + (y2 - y1 - th) / 2;

    DrawStringToHandle(x, y, text, color, handle);
}

// ボタンの描画（C4244 対策済み：AA 系は float で渡す）
void UI::DrawButton(const Button& btn)
{
    int x1 = static_cast<int>(btn.x);
    int y1 = static_cast<int>(btn.y);
    int x2 = static_cast<int>(btn.x + btn.w);
    int y2 = static_cast<int>(btn.y + btn.h);

    // ---- 無効状態（ロックされている場合など） ----
    if (!btn.enabled)
    {
        DrawBox(x1, y1, x2, y2, GetColor(20, 30, 40), TRUE);
        DrawBox(x1, y1, x2, y2, Config::COL_GRAY(), FALSE);
        DrawTextInBox(btn.label, x1, y1, x2, y2, Config::COL_GRAY(), 24);
        return;
    }

    // ---- 状態の判定（マウスホバー または キーボードフォーカス）----
    // キーボード操作でも高亮になるように btn.focused も含める
    bool isHighlighted = btn.hovered || btn.focused;

    // ---- カラーパレットの決定 ----
    unsigned int borderColor;
    unsigned int textColor;

    if (isHighlighted)
    {
        // 【高亮状態】明るいシアン、白い文字
        borderColor = Config::COL_WHITE();
        textColor = Config::COL_WHITE();
    }
    else
    {
        // 【通常状態】暗いシアン、暗いグレーの文字
        borderColor = Config::COL_CYAN_DIM(); // 暗いシアン
        textColor = GetColor(120, 130, 150); // 暗いグレー
    }

    // ---- 背景の描画 ----
    if (isHighlighted)
    {
        // 高亮時：背景にシアンの発光（加算合成）
        SetDrawBlendMode(DX_BLENDMODE_ADD, 50);
        DrawBox(x1, y1, x2, y2, Config::COL_CYAN(), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }
    else
    {
        // 通常時：暗い半透明の背景
        SetDrawBlendMode(DX_BLENDMODE_ALPHA, 60);
        DrawBox(x1, y1, x2, y2, Config::COL_PANEL(), TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }

    // ---- メイン枠線 ----
    DrawBox(x1, y1, x2, y2, borderColor, FALSE);

    // ---- 四隅のテックデコレーション（装飾線）----
    int len = 15;   // 角の線の長さ
    int offset = 3; // 角から少し離す

    // 左上
    DrawLineAA(x1 - offset, y1 - offset, x1 - offset + len, y1 - offset, borderColor, 2);
    DrawLineAA(x1 - offset, y1 - offset, x1 - offset, y1 - offset + len, borderColor, 2);
    // 右上
    DrawLineAA(x2 + offset, y1 - offset, x2 + offset - len, y1 - offset, borderColor, 2);
    DrawLineAA(x2 + offset, y1 - offset, x2 + offset, y1 - offset + len, borderColor, 2);
    // 左下
    DrawLineAA(x1 - offset, y2 + offset, x1 - offset + len, y2 + offset, borderColor, 2);
    DrawLineAA(x1 - offset, y2 + offset, x1 - offset, y2 + offset - len, borderColor, 2);
    // 右下
    DrawLineAA(x2 + offset, y2 + offset, x2 + offset - len, y2 + offset, borderColor, 2);
    DrawLineAA(x2 + offset, y2 + offset, x2 + offset, y2 + offset - len, borderColor, 2);

    // ---- スタイル別の描画（塗りつぶしボタンなど） ----
    if (btn.style == ButtonStyle::BTN_FILLED)
    {
        // 塗りつぶしボタン（強調用）は常に明るく
        DrawBox(x1, y1, x2, y2, Config::COL_CYAN(), TRUE);
        DrawTextInBox(btn.label, x1, y1, x2, y2, Config::COL_BG(), 24);
    }
    else if (btn.style == ButtonStyle::BTN_DANGER || btn.style == ButtonStyle::BTN_DANGER_OUT)
    {
        // 危険ボタン（赤系）
        unsigned int dangerColor = isHighlighted ? Config::COL_RED() : GetColor(120, 40, 50);
        DrawBox(x1, y1, x2, y2, dangerColor, FALSE);
        DrawTextInBox(btn.label, x1, y1, x2, y2, isHighlighted ? Config::COL_WHITE() : dangerColor, 24);
    }
    else
    {
        // 通常のアウトラインボタン
        DrawTextInBox(btn.label, x1, y1, x2, y2, textColor, 24);
    }
}

// ============================================================
// テキスト
// ============================================================

// 発光付きテキスト
void UI::DrawGlowText(const char* text, int x, int y,
    unsigned int color, int size)
{
    int handle = GetFontHandle(size);

    // 周囲の光暈（3x3 のうち中心以外）
    SetDrawBlendMode(DX_BLENDMODE_ADD, GLOW_BLEND_ALPHA);
    for (int dy = -GLOW_OFFSET; dy <= GLOW_OFFSET; dy++)
    {
        for (int dx = -GLOW_OFFSET; dx <= GLOW_OFFSET; dx++)
        {
            if (dx != 0 || dy != 0)
            {
                DrawStringToHandle(x + dx, y + dy, text, color, handle);
            }
        }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    // 実体
    DrawStringToHandle(x, y, text, color, handle);
}

// 中央寄せテキスト（発光なし）
void UI::DrawCenteredText(const char* text, int y,
    unsigned int color, int size, int centerX)
{
    if (centerX < 0)
    {
        centerX = static_cast<int>(Config::SCREEN_W * 0.5f);
    }

    int handle = GetFontHandle(size);
    int w = GetDrawStringWidthToHandle(text, -1, handle);

    DrawStringToHandle(centerX - w / 2, y, text, color, handle);
}

// 中央寄せテキスト（発光あり）
void UI::DrawCenteredGlowText(const char* text, int y,
    unsigned int color, int size, int centerX)
{
    if (centerX < 0)
    {
        centerX = static_cast<int>(Config::SCREEN_W * 0.5f);
    }

    int handle = GetFontHandle(size);
    int w = GetDrawStringWidthToHandle(text, -1, handle);

    DrawGlowText(text, centerX - w / 2, y, color, size);
}

// ============================================================
// アイコン
// ============================================================

// 星（5芒星）
void UI::DrawStar(int cx, int cy, int outerR, int innerR,
    unsigned int color, bool filled)
{
    float px[STAR_VERTEX_COUNT];
    float py[STAR_VERTEX_COUNT];

    const float fcx = static_cast<float>(cx);
    const float fcy = static_cast<float>(cy);

    for (int i = 0; i < STAR_VERTEX_COUNT; i++)
    {
        // 12時方向から時計回り
        float a = -PI / 2.0f + static_cast<float>(i) * STAR_ANGLE_STEP;
        float r = (i % 2 == 0) ? static_cast<float>(outerR)
            : static_cast<float>(innerR);

        px[i] = fcx + cosf(a) * r;
        py[i] = fcy + sinf(a) * r;
    }

    if (filled)
    {
        // 中央から各辺へ三角形を張って塗りつぶす（AA → float）
        for (int i = 0; i < STAR_VERTEX_COUNT; i++)
        {
            int j = (i + 1) % STAR_VERTEX_COUNT;
            DrawTriangleAA(fcx, fcy,
                px[i], py[i],
                px[j], py[j],
                color, TRUE);
        }
    }
    else
    {
        const float thickF = static_cast<float>(STAR_LINE_WIDTH);
        for (int i = 0; i < STAR_VERTEX_COUNT; i++)
        {
            int j = (i + 1) % STAR_VERTEX_COUNT;
            DrawLineAA(px[i], py[i], px[j], py[j], color, thickF);
        }
    }
}

// 弧の描画（内部用）
// 角度は 0.0〜1.0 の正規化値
//   0.00=3時, 0.25=6時, 0.50=9時, 0.75=12時
void UI::DrawArc(int cx, int cy, int rx, int ry,
    double startAngle, double endAngle,
    unsigned int color, int thickness)
{
    constexpr double D_PI = 3.14159265358979323846;

    const float fcx = static_cast<float>(cx);
    const float fcy = static_cast<float>(cy);
    const float frx = static_cast<float>(rx);
    const float fry = static_cast<float>(ry);
    const float thickF = static_cast<float>(thickness);

    float prevX = 0.0f;
    float prevY = 0.0f;
    bool first = true;

    for (int i = 0; i <= ARC_SEGMENTS; i++)
    {
        double t = startAngle + (endAngle - startAngle)
            * static_cast<double>(i) / static_cast<double>(ARC_SEGMENTS);
        double rad = t * 2.0 * D_PI;

        float x = fcx + static_cast<float>(cos(rad)) * frx;
        float y = fcy + static_cast<float>(sin(rad)) * fry;

        if (!first)
        {
            DrawLineAA(prevX, prevY, x, y, color, thickF);
        }

        prevX = x;
        prevY = y;
        first = false;
    }
}

// 鍵アイコン
void UI::DrawLock(int cx, int cy, int size, unsigned int color)
{
    int bodyW = size;

    // int * float の変換を明示（C4244 防御）
    int bodyH = static_cast<int>(static_cast<float>(size) * LOCK_BODY_RATIO);

    int bodyX = cx - bodyW / 2;
    int bodyY = cy - bodyH / 2 + size / 6;

    // 上部の半円（3時 → 9時）
    int arcR = bodyW / 2 - LOCK_ARC_INSET;
    DrawArc(cx, bodyY, arcR, arcR, 0.5, 1.0, color, ARC_THICKNESS);

    // 本体
    DrawBox(bodyX, bodyY, bodyX + bodyW, bodyY + bodyH, color, TRUE);

    // 鍵穴
    DrawCircle(cx, bodyY + bodyH / 2, LOCK_KEYHOLE_R, Config::COL_BG(), TRUE);
}

// 戻る矢印（左向き）
void UI::DrawBackArrow(int cx, int cy, int size, unsigned int color)
{
    const float fcx = static_cast<float>(cx);
    const float fcy = static_cast<float>(cy);
    const float half = static_cast<float>(size) / 2.0f;
    const float thick = static_cast<float>(ARROW_LINE_WIDTH);

    // 上辺：右上 → 中央左
    DrawLineAA(fcx + half, fcy - half, fcx - half, fcy, color, thick);
    // 下辺：右下 → 中央左
    DrawLineAA(fcx + half, fcy + half, fcx - half, fcy, color, thick);
}

// ============================================================
// オーバーレイ
// ============================================================

// 画面全体を暗くする半透明オーバーレイ
void UI::DrawOverlay(int alpha)
{
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
    DrawBox(0, 0,
        static_cast<int>(Config::SCREEN_W),
        static_cast<int>(Config::SCREEN_H),
        GetColor(0, 0, 0), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

// 背景のグリッド装飾
void UI::DrawTechLines(void)
{
    SetDrawBlendMode(DX_BLENDMODE_ADD, GRID_BLEND_ALPHA);
    unsigned int gridColor = Config::COL_CYAN();

    const int w = static_cast<int>(Config::SCREEN_W);
    const int h = static_cast<int>(Config::SCREEN_H);

    // 縦線
    for (int x = 0; x < w; x += GRID_SPACING)
    {
        DrawLine(x, 0, x, h, gridColor, GRID_LINE_WIDTH);
    }
    // 横線
    for (int y = 0; y < h; y += GRID_SPACING)
    {
        DrawLine(0, y, w, y, gridColor, GRID_LINE_WIDTH);
    }

    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}