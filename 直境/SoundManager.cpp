#include "SoundManager.h"

// ============================================================
// 効果音のファイル名（SeId の順番と合わせる）
// ============================================================
namespace {
    const char* const SE_FILES[SE_NUM] = {
        "Data/Sound/jump.wav",
        "Data/Sound/land.wav",
        "Data/Sound/death.wav",
        "Data/Sound/clear.wav",
        "Data/Sound/slow_on.wav",
        "Data/Sound/slow_off.wav",
        "Data/Sound/select.wav",
        "Data/Sound/confirm.wav",
        "Data/Sound/count.wav",
        "Data/Sound/go.wav",
    };
}

SoundManager::SoundManager()
    : currentBgmHandle_(-1)
    , baseFreq_(DEFAULT_FREQUENCY)
    , currentFreq_(0)
    , bgmVolume_(BGM_VOLUME)
    , seVolume_(SE_VOLUME)
{
    for (int i = 0; i < SE_NUM; i++)
    {
        seHandles_[i] = -1;
    }
}

SoundManager::~SoundManager()
{
    // DxLib_End で全サウンドが解放されるため、ここでは何もしない
    // （静的オブジェクトのデストラクタは DxLib_End より後に呼ばれる）
}

bool SoundManager::Init()
{
    bool ok = true;
    for (int i = 0; i < SE_NUM; i++)
    {
        seHandles_[i] = LoadSoundMem(SE_FILES[i]);
        if (seHandles_[i] == -1)
        {
            ok = false; // 足りない効果音は鳴らないだけで、ゲームは続けられる
        }
        else
        {
            ChangeVolumeSoundMem(seVolume_, seHandles_[i]);
        }
    }
    return ok;
}

// ============================================================
// BGM
// ============================================================
void SoundManager::PlayBgm(int handle)
{
    if (handle == -1 || handle == currentBgmHandle_)
    {
        return;
    }

    StopBgm(); // 既存のBGMを止める
    currentBgmHandle_ = handle;

    ChangeVolumeSoundMem(bgmVolume_, currentBgmHandle_);

    // ファイル本来の周波数を基準にする（44.1kHz 以外の音源でも音程が狂わないように）
    ResetFrequencySoundMem(currentBgmHandle_);
    baseFreq_ = GetFrequencySoundMem(currentBgmHandle_);
    if (baseFreq_ <= 0) baseFreq_ = DEFAULT_FREQUENCY;
    currentFreq_ = baseFreq_;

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

    const int targetFreq = static_cast<int>(baseFreq_ * pitch);
    if (targetFreq == currentFreq_)
    {
        return;
    }
    SetFrequencySoundMem(targetFreq, currentBgmHandle_);
    currentFreq_ = targetFreq;
}

// ============================================================
// 効果音（同じ音が鳴っていても、最初から鳴らし直す）
// ============================================================
void SoundManager::PlaySe(SeId id)
{
    if (id < 0 || id >= SE_NUM || seHandles_[id] == -1)
    {
        return;
    }
    PlaySoundMem(seHandles_[id], DX_PLAYTYPE_BACK, TRUE);
}

// ============================================================
// 音量
// ============================================================
void SoundManager::SetVolumes(int bgmVolume, int seVolume)
{
    bgmVolume_ = bgmVolume;
    seVolume_ = seVolume;

    if (currentBgmHandle_ != -1)
    {
        ChangeVolumeSoundMem(bgmVolume_, currentBgmHandle_);
    }
    for (int i = 0; i < SE_NUM; i++)
    {
        if (seHandles_[i] != -1)
        {
            ChangeVolumeSoundMem(seVolume_, seHandles_[i]);
        }
    }
}
