#pragma once

// ============================================================
// Settings クラス
// プレイヤーが設定画面で変えられる項目を管理し、ファイルに保存する（全 static）。
//
// ・画面モード（フルスクリーン / ウィンドウ）
// ・BGM と効果音の音量（0～10 の 11 段階）
// ・ゲーム中の猫の向き（背中を向ける＝進む方向を向く / こちらを向く）
//
// 保存先：settings.dat（テキスト。1 行に「項目名 値」）
// ============================================================
class Settings
{
public:
    // ---- 定数 ----
    static constexpr int VOLUME_MAX = 10;              // 音量の段階数（0～10）
    static constexpr const char* FILE_NAME = "settings.dat";

    // ---- 設定値 ----
    static bool fullscreen;       // true = フルスクリーン、false = ウィンドウ
    static int  bgmVolume;        // BGM の音量（0～VOLUME_MAX）
    static int  seVolume;         // 効果音の音量（0～VOLUME_MAX）
    static bool catFacesForward;  // true = ゲーム中の猫は背中を向ける（進む方向を向く）

    // ファイルから読み込む（ファイルがなければ初期値のまま）
    static void Load(void);

    // ファイルに保存する
    static void Save(void);

    // 画面モードを反映する
    // beforeInit = true：DxLib_Init の前（ChangeWindowMode とウィンドウの大きさだけ設定）
    // beforeInit = false：ゲーム中の切り替え（描画先などを設定し直す）
    static void ApplyDisplayMode(bool beforeInit);

    // 音量を SoundManager に反映する
    static void ApplyVolume(void);

    // 0～VOLUME_MAX の音量を DxLib の 0～255 に変換する
    static int ToDxVolume(int volume);
};
