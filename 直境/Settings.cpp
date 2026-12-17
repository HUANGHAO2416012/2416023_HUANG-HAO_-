#include "Settings.h"
#include "DxLib.h"
#include "Config.h"
#include "Game.h"
#include <fstream>
#include <string>

// ============================================================
// 静的メンバ変数の実体定義（初期値）
// ============================================================
bool Settings::fullscreen = true;
int  Settings::bgmVolume = 8;
int  Settings::seVolume = 8;
bool Settings::catFacesForward = true;

// ============================================================
// 内部定数
// ============================================================
namespace {
    constexpr int   WINDOW_MARGIN_W = 40;   // ウィンドウ時、デスクトップの横に残す余白
    constexpr int   WINDOW_MARGIN_H = 120;  // ウィンドウ時、デスクトップの縦に残す余白（タスクバー・タイトルバー分）
    constexpr int   BASE_FONT_SIZE = 16; // 720p 基準の標準フォントの大きさ

    int Clamp(int v, int lo, int hi)
    {
        return v < lo ? lo : (v > hi ? hi : v);
    }
}

// ============================================================
// 読み込み・保存
// ============================================================
void Settings::Load(void)
{
    std::ifstream file(FILE_NAME);
    if (!file) return;

    std::string key;
    int value = 0;
    while (file >> key >> value)
    {
        if (key == "fullscreen")      fullscreen = (value != 0);
        else if (key == "bgm")        bgmVolume = Clamp(value, 0, VOLUME_MAX);
        else if (key == "se")         seVolume = Clamp(value, 0, VOLUME_MAX);
        else if (key == "catForward") catFacesForward = (value != 0);
    }
}

void Settings::Save(void)
{
    std::ofstream file(FILE_NAME);
    if (!file) return;

    file << "fullscreen " << (fullscreen ? 1 : 0) << '\n';
    file << "bgm " << bgmVolume << '\n';
    file << "se " << seVolume << '\n';
    file << "catForward " << (catFacesForward ? 1 : 0) << '\n';
}

// ============================================================
// 画面モード
// ============================================================
void Settings::ApplyDisplayMode(bool beforeInit)
{
    // 画面モードを切り替えても、読み込んだ画像・フォント・3D の設定が消えないようにする
    // （既定では切り替えのたびに全部リセットされ、文字や背景が真っ黒になる）
    SetChangeScreenModeGraphicsSystemResetFlag(FALSE);

    ChangeWindowMode(fullscreen ? FALSE : TRUE);

    if (!fullscreen)
    {
        // ウィンドウがデスクトップからはみ出さないように、必要なら縮小して表示する
        // （ゲーム内部の解像度は 1920x1080 のまま。マウス座標は DxLib が換算する）
        int deskW = 0, deskH = 0, bits = 0;
        GetDefaultState(&deskW, &deskH, &bits);
        double rate = 1.0;
        if (deskW > 0 && deskH > 0)
        {
            const double rw = static_cast<double>(deskW - WINDOW_MARGIN_W) / Config::SCREEN_W;
            const double rh = static_cast<double>(deskH - WINDOW_MARGIN_H) / Config::SCREEN_H;
            rate = rw < rh ? rw : rh;
            if (rate > 1.0) rate = 1.0;
        }
        SetWindowSizeExtendRate(rate);
    }

    if (!beforeInit)
    {
        // 画面モードを切り替えると描画先などが初期状態に戻るため、設定し直す
        SetDrawScreen(DX_SCREEN_BACK);
        SetMouseDispFlag(TRUE);
        SetFontSize(static_cast<int>(BASE_FONT_SIZE * Config::UI_SCALE));
    }
}

// ============================================================
// 音量
// ============================================================
int Settings::ToDxVolume(int volume)
{
    return Clamp(volume, 0, VOLUME_MAX) * 255 / VOLUME_MAX;
}

void Settings::ApplyVolume(void)
{
    Game::soundManager.SetVolumes(ToDxVolume(bgmVolume), ToDxVolume(seVolume));
}
