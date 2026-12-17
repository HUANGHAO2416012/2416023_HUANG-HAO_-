#pragma once
#include <vector>

// ============================================================
// 紹介動画づくりのための開発用機能
//
// Recorder（録画）
//  ・F9 で録画の開始／停止
//  ・録画中は「1 回更新 → 1 回描画 → 保存」を必ず 1 組ずつ行うので、
//    保存に時間がかかってもゲームの動きはコマ落ちしない（実際の進みは遅くなる）
//  ・60 fps のうち 2 フレームに 1 枚を Recording/clip_番号/番号.jpg に保存する（30 fps の動画になる）
//
// Demo（自動プレイ）
//  ・ステージ選択画面で Ctrl + 1～9 を押すと、Demo/level_N.txt の入力でそのステージを自動プレイする
//  ・入力はレベル検証シミュレーターが出力した 1 フレームごとのデータ
//  ・自動プレイ中はクリアしてもセーブデータを書き換えない
// ============================================================
class Recorder
{
public:
    static constexpr int SAVE_EVERY = 2;      // 何フレームに 1 枚保存するか（60 fps → 30 fps）
    static constexpr int JPEG_QUALITY = 92;   // 保存する JPEG の画質

    static void ToggleIfRequested(void);      // F9 が押されたら開始／停止
    static bool IsRecording(void) { return s_recording; }
    static void CaptureFrame(void);           // 描き終わった裏画面を保存する

    // 演出用の時計（ミリ秒）。録画中はフレーム数から計算するので、録画しても動きが遅くならない
    static int NowMs(void);

private:
    static bool s_recording;
    static bool s_prevKey;
    static int  s_clip;       // 何本目の録画か
    static int  s_frame;      // 録画開始からのフレーム数
    static int  s_saved;      // 保存した枚数
    static int  s_baseMs;     // 録画開始時の時計
};

class Demo
{
public:
    // 1 フレームの入力（ビットの組み合わせ）
    static constexpr int JUMP_TRIGGER = 1;
    static constexpr int JUMP_HELD = 2;
    static constexpr int SLOW_HELD = 4;

    static bool Start(int levelIndex);  // ファイルを読めたら true
    static void Stop(void) { s_active = false; }
    static void Rewind(void) { s_index = 0; s_current = 0; }
    static bool IsActive(void) { return s_active; }

    static void Advance(void);          // ゲーム中の 1 フレームごとに 1 回呼ぶ
    static bool JumpTriggered(void) { return (s_current & JUMP_TRIGGER) != 0; }
    static bool JumpHeld(void) { return (s_current & JUMP_HELD) != 0; }
    static bool SlowHeld(void) { return (s_current & SLOW_HELD) != 0; }

private:
    static bool s_active;
    static std::vector<unsigned char> s_frames;
    static int s_index;
    static int s_current;
};
