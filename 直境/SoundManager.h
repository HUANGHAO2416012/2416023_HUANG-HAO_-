#pragma once
#include "DxLib.h"

// ============================================================
// サウンド管理クラス
// BGMやSEの読み込み、再生、停止、ピッチ変更を一元管理する
// ============================================================
class SoundManager
{
   
public:

    // マジックナンバーの排除
    static constexpr int   DEFAULT_VOLUME = 255;
    static constexpr int BASE_FREQUENCY = 44100;

    static constexpr float NORMAL_PITCH = 1.0f;
    static constexpr float SLOW_PITCH = 0.7f; // 時間減速時の音程
   

    SoundManager();
    ~SoundManager();

    bool Init();

    // BGMの再生（フェードイン付き）
    void PlayBgm(int handle);

    // BGMの停止
    void StopBgm();

    // 時間減速時のピッチ（音程）変更
    // pitch: 1.0f = 通常, 0.5f = 1オクターブ下（スロー）
    void SetBgmPitch(float pitch);

private:

    int currentBgmHandle_;
    int currentFreq_; // 現在設定されている周波数を記憶する

};