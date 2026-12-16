#pragma once
#include "DxLib.h"
#include "Config.h"

// ============================================================
// Hud クラス
// ・時間減速（バレットタイム）の入力・エネルギー・時間倍率を管理する
// ・ゲーム中の画面表示（上部：ステージ情報と★条件、左下：減速ゲージ）を描く
//
// 時間減速の入力：Z / マウス右ボタン / 左下のボタンを左クリック / パッド B・L
// エネルギーは使うと減り（1 秒で 1）、使っていない時に少しずつ回復する。
// ============================================================
class Hud
{
public:
    // ---- 定数：表示（720p 基準を UI_SCALE で拡大） ----
    static constexpr int MARGIN = static_cast<int>(20 * Config::UI_SCALE);
    static constexpr int TEXT_SMALL = static_cast<int>(16 * Config::UI_SCALE);
    static constexpr int TEXT_MEDIUM = static_cast<int>(22 * Config::UI_SCALE);
    static constexpr int GAUGE_SEGMENTS = 20; // 減速ゲージの目盛り数

    // ---- ゲーム中の上部表示に使う情報 ----
    struct TopInfo
    {
        int   levelIndex;  // 0 始まり
        const char* name;  // ステージ名
        float progress;    // ゴールまでの進み具合（0～1）
        int   jumps;       // 現在のジャンプ回数
        int   parJumps;    // ★条件のジャンプ回数
        float parSlow;     // ★条件の減速時間（秒）
    };

    Hud(void);

    // ステージ開始時に呼ぶ（エネルギー満タン・使用時間 0 に戻す）
    void Reset(void);

    // 毎更新（1/60 秒）呼ぶ。入力を読んで時間倍率を更新する
    void Update(void);

    // 描画
    void DrawTop(const TopInfo& info) const; // 左上：ステージ名・進行バー・★3 の条件

    void DrawGauge(void) const;

    // ---- ゲッター ----
    float GetTimeScale(void) const { return timeScale_; }
    float GetSlowUsed(void) const { return slowUsed_; }      // 減速を使った合計時間（秒）
    float GetEnergyRatio(void) const { return energy_ / Config::SLOW_ENERGY_MAX; }

    // スローの度合い（0 = 通常 ～ 1 = 最大スロー）。画面演出に使う
    float GetSlowAmount(void) const;

    // 今の更新で減速が始まった／終わったか（効果音用）
    bool JustStarted(void) const { return slowing_ && !prevSlowing_; }
    bool JustEnded(void) const { return !slowing_ && prevSlowing_; }

    // マウスが左下の減速ボタンの上にあるか（その時は左クリックでジャンプしない）
    static bool IsMouseOnButton(void);

private:
    float timeScale_ = 1.0f;    // 現在の時間倍率（なめらかに変化）
    float energy_ = 0.0f;       // 残りエネルギー（秒）
    float slowUsed_ = 0.0f;     // 減速を使った合計時間（秒）
    bool  pressed_ = false;     // 減速の入力が押されているか
    bool  slowing_ = false;     // 実際に減速しているか（押していて、エネルギーがある）
    bool  prevSlowing_ = false; // 前回の slowing_
    bool  exhausted_ = false;   // エネルギー切れ（少し回復するまで使えない）
};
