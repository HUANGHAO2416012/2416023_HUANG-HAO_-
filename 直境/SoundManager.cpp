#include "SoundManager.h"
#include "config.h"

// コンストラクタ：メンバ変数の初期化
SoundManager::SoundManager()
    : currentBgmHandle_(-1)
    , currentFreq_(0) // ★ 追加：初期化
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

    // ピッチ（周波数）を通常の基準値に戻す
    int normalFreq = static_cast<int>(BASE_FREQUENCY * NORMAL_PITCH);
    SetFrequencySoundMem(normalFreq, currentBgmHandle_);
    currentFreq_ = normalFreq; // 記憶を更新

    // ★ これが抜けていました！ループ再生を開始する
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

    // 目標とする周波数を計算
    int targetFreq = static_cast<int>(BASE_FREQUENCY * pitch);

    // ★ 修正：前回と同じ周波数なら、APIを呼ばずにスキップする（防振・最適化）
    if (targetFreq == currentFreq_)
    {
        return;
    }

    // 周波数を変更し、記憶する
    SetFrequencySoundMem(targetFreq, currentBgmHandle_);
    currentFreq_ = targetFreq;
}