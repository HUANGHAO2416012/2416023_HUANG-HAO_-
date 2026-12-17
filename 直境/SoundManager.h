#pragma once
#include "DxLib.h"

// ============================================================
// 効果音の種類
// ============================================================
enum SeId
{
    SE_JUMP = 0,  // ジャンプ
    SE_LAND,      // 着地
    SE_DEATH,     // ミス
    SE_CLEAR,     // クリア
    SE_SLOW_ON,   // 時間減速 開始
    SE_SLOW_OFF,  // 時間減速 終了
    SE_SELECT,    // メニューのカーソル移動
    SE_CONFIRM,   // メニューの決定
    SE_COUNT,     // カウントダウン
    SE_GO,        // スタート
    SE_NUM        // 効果音の数（配列の大きさに使う）
};

// ============================================================
// SoundManager クラス
// BGM（ループ再生・時間減速でピッチを下げる）と効果音を管理する。
// ============================================================
class SoundManager
{
public:
    static constexpr int   DEFAULT_VOLUME = 255;
    static constexpr int   BGM_VOLUME = 200;
    static constexpr int   SE_VOLUME = 230;
    static constexpr int   DEFAULT_FREQUENCY = 44100; // 周波数が取得できなかった時の値

    SoundManager();
    ~SoundManager();

    // 効果音の読み込み（DxLib_Init 後に 1 回）
    bool Init();

    // ---- BGM ----
    void PlayBgm(int handle);
    void StopBgm();
    void SetBgmPitch(float pitch);

    // ---- 効果音 ----
    void PlaySe(SeId id);

    // ---- 音量（0～255）。再生中の BGM にもすぐ反映する ----
    void SetVolumes(int bgmVolume, int seVolume);

private:
    int currentBgmHandle_;
    int baseFreq_;             // BGM の元の周波数（ピッチ 1.0 の時）
    int currentFreq_;          // 現在設定されている周波数
    int seHandles_[SE_NUM];    // 効果音のハンドル
    int bgmVolume_;            // BGM の音量（0～255）
    int seVolume_;             // 効果音の音量（0～255）
};
