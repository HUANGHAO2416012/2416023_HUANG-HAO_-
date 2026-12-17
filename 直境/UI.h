#pragma once
#include <map>
#include "DxLib.h"
#include "Config.h"

// ============================================================
// ButtonStyle 列挙型
// ボタンの描画スタイルを表す。
// ============================================================
enum class ButtonStyle
{
    BTN_OUTLINE,     // 枠線のみ（通常ボタン）
    BTN_FILLED,      // 塗りつぶし（強調ボタン）
    BTN_DANGER,      // 赤塗り（危険操作）
    BTN_DANGER_OUT   // 赤枠のみ（危険操作の控えめ版）
};

// ============================================================
// Button クラス
// UI ボタンのデータを保持する POD 風クラス。
// 実データは public で公開し、UI クラスの関数から更新・描画する。
// ============================================================
class Button
{
public:
    // ---- 配置（スクリーン座標）----
    float x = 0.0f;          // 左上X座標
    float y = 0.0f;          // 左上Y座標
    float w = 0.0f;          // 幅
    float h = 0.0f;          // 高さ

    // ---- 表示 ----
    const char* label = nullptr;                          // 表示文字列
    ButtonStyle style = ButtonStyle::BTN_OUTLINE;         // 描画スタイル

    // ---- 状態 ----
    bool hovered = false;    // マウスが乗っているか
    bool clicked = false;    // このフレームで確定されたか（マウス or パッド）
    bool enabled = false;    // 有効か（false ならグレーアウト・入力不可）
    bool focused = false;    // パッドナビゲーションで選択されているか
};

// ============================================================
// UI クラス
// マウス・パッド共用の UI 部品を提供する（全 static）。
// ============================================================
class UI
{
public:

    // ---- 定数：角度・数学 ----
    static constexpr float PI = 3.14159265358979323846f; // 円周率

    // ---- 定数：フォント ----
    static constexpr int FONT_SIZE_BTN = static_cast<int>(24 * Config::UI_SCALE); // ボタンのフォントサイズ
    static constexpr int FONT_THICKNESS = 0;  // フォントの太さ（0=細体）
    static constexpr int FONT_FALLBACK_THICKNESS = 1;  // フォールバック時の太さ

    // ---- 定数：ボタン描画 ----
    static constexpr int BTN_CORNER_LEN = static_cast<int>(15 * Config::UI_SCALE); // 四隅の装飾線の長さ
    static constexpr int BTN_CORNER_OFFSET = static_cast<int>(3 * Config::UI_SCALE);  // 角から少し離すオフセット
    static constexpr int BTN_CORNER_WIDTH = static_cast<int>(2 * Config::UI_SCALE);  // 装飾線の太さ
    static constexpr int BTN_HOVER_ALPHA = 40; // ホバー時の加算合成の強さ

    // ---- 定数：無効ボタンの背景色 ----
    static constexpr int DISABLED_BG_R = 20;
    static constexpr int DISABLED_BG_G = 30;
    static constexpr int DISABLED_BG_B = 40;

    // ---- 定数：発光テキスト ----
    static constexpr int GLOW_OFFSET = 1;  // 発光の広がり（ピクセル）
    static constexpr int GLOW_BLEND_ALPHA = 50; // 加算合成の強さ

    // ---- 定数：星の描画 ----
    static constexpr int   STAR_VERTEX_COUNT = 10;         // 頂点数（5芒星×2）
    static constexpr float STAR_ANGLE_STEP = PI / 5.0f;  // 頂点間の角度
    static constexpr int   STAR_LINE_WIDTH = static_cast<int>(2 * Config::UI_SCALE);          // 枠線の太さ

    // ---- 定数：弧の描画 ----
    static constexpr int ARC_SEGMENTS = 32; // 弧の分割数
    static constexpr int ARC_THICKNESS = static_cast<int>(4 * Config::UI_SCALE);  // 弧の太さ

    // ---- 定数：鍵アイコン ----
    static constexpr float LOCK_BODY_RATIO = 0.65f; // 本体の高さ比率
    static constexpr int   LOCK_ARC_INSET = static_cast<int>(4 * Config::UI_SCALE);     // 弧の内側オフセット
    static constexpr int   LOCK_KEYHOLE_R = static_cast<int>(4 * Config::UI_SCALE);     // 鍵穴の半径

    // ---- 定数：戻る矢印 ----
    static constexpr int ARROW_LINE_WIDTH = static_cast<int>(4 * Config::UI_SCALE);

    // ---- 定数：テックライン（背景グリッド） ----
    static constexpr int GRID_SPACING = static_cast<int>(80 * Config::UI_SCALE); // グリッドの間隔
    static constexpr int GRID_LINE_WIDTH = 1;  // グリッド線の太さ
    static constexpr int GRID_BLEND_ALPHA = 15; // 加算合成の強さ

    // ---- マウス入力 ----
    static void UpdateMouse(void);          // 毎フレーム先頭で呼ぶ
    static bool IsMouseClicked(void);       // 左クリック「瞬間」だけ true

    // ---- ボタン ----
    static Button MakeButton(float x, float y, float w, float h,
        const char* label, ButtonStyle style);
    static void UpdateButton(Button& btn);
    static bool IsMouseOver(const Button& btn); // マウスがボタンの上にあるか
    static void DrawButton(const Button& btn);

    // ---- テキスト ----
    static void DrawGlowText(const char* text, int x, int y,
        unsigned int color, int size);
    static void DrawCenteredText(const char* text, int y,
        unsigned int color, int size, int centerX = -1);
    static void DrawCenteredGlowText(const char* text, int y,
        unsigned int color, int size, int centerX = -1);

    // 左上を指定して文字を描く（フォントはサイズごとにキャッシュ）
    static void DrawTextAt(int x, int y, const char* text, unsigned int color, int size);
    static int  GetTextWidth(const char* text, int size);

    // サイバー風のグリッチ文字（時々、色ずれとノイズが入る）。time は秒
    static void DrawGlitchTitle(const char* text, int y, int size, float time);

    // ---- アイコン ----
    static void DrawStar(int cx, int cy, int outerR, int innerR,
        unsigned int color, bool filled);
    static void DrawLock(int cx, int cy, int size, unsigned int color);
    static void DrawBackArrow(int cx, int cy, int size, unsigned int color);
    static void DrawCheck(int cx, int cy, int size, unsigned int color); // ✓
    static void DrawCross(int cx, int cy, int size, unsigned int color); // ✕

    // 角を斜めに落としたサイバー風パネル（半透明の背景 + 枠）
    static void DrawPanel(int x1, int y1, int x2, int y2, unsigned int accent);

    // ---- オーバーレイ ----
    static void DrawOverlay(int alpha);
    static void DrawTechLines(void);

private:

    // ---- マウス状態 ----
    static bool s_mouseClicked;   // 左クリック「瞬間」フラグ
    static int  s_prevMouse;      // 前フレームのマウス状態

    // ---- フォントキャッシュ ----
    static std::map<int, int> s_fontCache;
    static int GetFontHandle(int size);

    // ---- 内部ヘルパー ----
    static void DrawTextInBox(const char* text,
        int x1, int y1, int x2, int y2,
        unsigned int color, int size);

    static void DrawArc(int cx, int cy, int rx, int ry,
        double startAngle, double endAngle,
        unsigned int color, int thickness);
};