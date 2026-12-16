#pragma once
#include "DxLib.h"

// ============================================================
// Effects クラス
// 見た目の演出をまとめて管理する（全 static）。
//
// ・3D：パーティクル、プレイヤーの光の軌跡、発光スプライト（Glow）
// ・2D：画面のフラッシュ、揺れ、グリッチ（ノイズ）、時間減速中の色調、
//       ビネット（四隅を暗く）、走査線
//
// 発光スプライトは白い放射グラデーション画像（Data/Effect/glow.png）を
// SetDrawBright で色付けし、加算合成で描画する。
// ============================================================
class Effects
{
public:
    // ---- 定数 ----
    static constexpr int MAX_PARTICLES = 600; // 同時に存在できるパーティクル数
    static constexpr int TRAIL_LENGTH = 18;   // 軌跡として残す過去の位置の数
    static constexpr int TRAIL_SKIP = 3;      // 新しい方から描かない数（ボールに重ならないように）

    // ============================================================
    // 初期化・更新
    // ============================================================
    static void Init(void);                 // 画像の読み込み（DxLib_Init 後に 1 回）
    static void Reset(void);                // パーティクル・軌跡・画面演出を消す（ステージ開始時）
    static void Update(float timeScale);    // 毎更新（1/60 秒）呼ぶ

    // ============================================================
    // 3D 演出
    // ============================================================

    // 位置 pos から全方向にパーティクルを飛ばす
    static void Burst(VECTOR pos, int count, int r, int g, int b,
        float speed, float size, float life, bool gravity);

    // プレイヤーの現在位置を軌跡に追加する
    static void PushTrail(VECTOR pos);
    static void ClearTrail(void);

    // 発光の描画を始める／終える（Zバッファ書き込み・フォグを一時的に止める）
    static void BeginGlow(void);
    static void EndGlow(void);

    // 発光スプライトを 1 つ描く（BeginGlow〜EndGlow の間で呼ぶ）
    // 遠く（SetGlowFade の範囲）にあるものほど自動で薄くなる
    static void Glow(VECTOR pos, float size, int r, int g, int b, int alpha);

    // 遠くの発光を薄くする範囲（X 座標）。加算合成の光にはフォグが効かないため自前で薄くする
    static void SetGlowFade(float startX, float endX);
    static float GetGlowFade(float x); // 1.0 = そのまま ～ 0.0 = 見えない

    // パーティクルと軌跡を描く（BeginGlow〜EndGlow の間で呼ぶ）
    static void DrawParticlesAndTrail(void);

    // ============================================================
    // 2D（画面全体）演出
    // ============================================================
    static void Flash(int r, int g, int b, float strength); // 画面を一瞬光らせる（strength 0～1）
    static void Shake(float amount);                        // 画面を揺らす（ピクセル相当）
    static void Glitch(float duration);                     // ノイズ演出（秒）

    // カメラに足す揺れのオフセット
    static VECTOR GetShakeOffset(void);

    // 画面全体の演出（減速中の色調・グリッチ・フラッシュ）を描く
    // slowAmount: 0 = 通常 ～ 1 = 最大スロー
    static void DrawScreenEffects(float slowAmount);

    // 走査線とビネット（全画面共通。毎フレームの描画の最後に呼ぶ）
    static void DrawScanlines(void);

    static int GetGlowHandle(void) { return s_glowHandle; }

private:
    // ---- パーティクル 1 個分 ----
    struct Particle
    {
        VECTOR pos;
        VECTOR vel;
        float life;     // 残り寿命（秒）
        float maxLife;  // 最初の寿命（秒）
        float size;     // 大きさ
        int r, g, b;    // 色
        bool gravity;   // 重力の影響を受けるか
        bool active;
    };

    static Particle s_particles[MAX_PARTICLES];
    static VECTOR   s_trail[TRAIL_LENGTH];
    static int      s_trailCount;

    // ---- 画像 ----
    static int s_glowHandle;
    static int s_vignetteHandle;

    // ---- 画面演出の状態 ----
    static float s_flash;         // フラッシュの強さ（0～1）
    static int   s_flashR, s_flashG, s_flashB;
    static float s_shake;         // 揺れの大きさ
    static float s_glitch;        // グリッチの残り時間（秒）
    static int   s_frame;         // 乱数の種などに使うフレームカウンタ

    // ---- 遠くの発光を薄くする範囲 ----
    static float s_fadeStartX;
    static float s_fadeEndX;
};
