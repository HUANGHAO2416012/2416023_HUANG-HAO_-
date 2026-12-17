#include <cstdio>
#include <fstream>
#include <string>
#include "DxLib.h"
#include "Config.h"
#include "Capture.h"

// ============================================================
// Recorder
// ============================================================
bool Recorder::s_recording = false;
bool Recorder::s_prevKey = false;
int  Recorder::s_clip = 0;
int  Recorder::s_frame = 0;
int  Recorder::s_saved = 0;
int  Recorder::s_baseMs = 0;

namespace {
    constexpr int FRAME_MS_NUM = 1000; // 1 フレーム = 1000 / 60 ミリ秒
    constexpr int FRAME_MS_DEN = 60;
}

void Recorder::ToggleIfRequested(void)
{
    const bool key = CheckHitKey(KEY_INPUT_F9) != 0;
    if (key && !s_prevKey)
    {
        if (s_recording)
        {
            // 停止：時計が戻らないように、録画中に進んだ分を引き継ぐ
            s_baseMs = NowMs();
            s_recording = false;
        }
        else
        {
            s_baseMs = GetNowCount();
            s_frame = 0;
            s_saved = 0;
            s_clip++;
            CreateDirectoryA("Recording", nullptr);
            char dir[64];
            snprintf(dir, sizeof(dir), "Recording/clip_%02d", s_clip);
            CreateDirectoryA(dir, nullptr);
            s_recording = true;
        }
    }
    s_prevKey = key;
}

void Recorder::CaptureFrame(void)
{
    if (!s_recording) return;
    if (s_frame % SAVE_EVERY == 0)
    {
        char path[96];
        snprintf(path, sizeof(path), "Recording/clip_%02d/%06d.jpg", s_clip, s_saved++);
        SaveDrawScreenToJPEG(0, 0, static_cast<int>(Config::SCREEN_W), static_cast<int>(Config::SCREEN_H), path, JPEG_QUALITY);
    }
    s_frame++;
}

int Recorder::NowMs(void)
{
    if (!s_recording) return GetNowCount();
    return s_baseMs + s_frame * FRAME_MS_NUM / FRAME_MS_DEN;
}

// ============================================================
// Demo
// ============================================================
bool Demo::s_active = false;
std::vector<unsigned char> Demo::s_frames;
int Demo::s_index = 0;
int Demo::s_current = 0;

bool Demo::Start(int levelIndex)
{
    char path[64];
    snprintf(path, sizeof(path), "Demo/level_%d.txt", levelIndex + 1);
    std::ifstream file(path);
    if (!file) return false;

    std::string header;
    file >> header;
    if (header != "ZHIKYO_DEMO") return false;

    s_frames.clear();
    char c;
    while (file.get(c))
    {
        if (c >= '0' && c <= '7') s_frames.push_back(static_cast<unsigned char>(c - '0'));
    }
    if (s_frames.empty()) return false;

    s_active = true;
    Rewind();
    return true;
}

void Demo::Advance(void)
{
    s_current = (s_index < static_cast<int>(s_frames.size())) ? s_frames[s_index] : 0;
    s_index++;
}
