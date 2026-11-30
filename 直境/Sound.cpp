#include "Sound.h"
#include "config.h"


SoundManager::SoundManager()
    : currentBgmHandle_(-1)
{
}

SoundManager::~SoundManager()
{
    StopBgm();
}

bool SoundManager::Init()
{
    // 必要に応じて初期化処理（現状は外部からハンドルを渡すため空）
    return true;
}

void SoundManager::PlayBgm(int handle)
{
    // 無効なハンドル、または既に同じBGMが再生中の場合はスキップ
    if (handle == -1 || handle == currentBgmHandle_)
    {
        return;
    }

    StopBgm(); // 既存のBGMを止める

    currentBgmHandle_ = handle;

    // 音量の設定
    ChangeVolumeSoundMem(DEFAULT_VOLUME, currentBgmHandle_);

    // ★ 修正点：ピッチ（周波数）を通常の基準値に戻す
    SetFrequencySoundMem(BASE_FREQUENCY * NORMAL_PITCH, currentBgmHandle_);

    // ループ再生（DX_SOUND_PLAYTYPE_LOOP）
    PlaySoundMem(currentBgmHandle_, DX_PLAYTYPE_LOOP);
}

void SoundManager::StopBgm()
{
    if (currentBgmHandle_ != -1)
    {
        StopSoundMem(currentBgmHandle_);
        currentBgmHandle_ = -1;
    }
}

void SoundManager::SetBgmPitch(float pitch)
{
    if (currentBgmHandle_ == -1) return;

    // ピッチ（周波数）を変更する
    // ※注意：ファイルの元の周波数が 44100Hz でない場合、音程がずれる可能性があります。
    SetFrequencySoundMem(static_cast<int>(BASE_FREQUENCY * pitch), currentBgmHandle_);
}