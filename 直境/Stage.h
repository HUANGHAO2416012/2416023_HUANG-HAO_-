#pragma once
#include <vector>
#include "DxLib.h"
#include "Trap.h"

// ============================================================
// Stage クラス
// 3D の舞台（サイバーパンク都市の高架コース）を描画する（全 static）。
//
// ・夜空（2D 画像）
// ・カメラ（プレイヤーの後方・上空から前方を見下ろす）
// ・コース：床タイル（穴の部分は抜く）、両脇のネオンレール、柵
// ・都市：コースの両側に並ぶビル（位置から計算して無限に続く）、
//         縦型ネオン看板、屋上の航空障害灯、空を飛ぶ車の光
// ・はるか下の地面のグリッド
// ・フォグ（遠くを霞ませて奥行きを出す）
// ============================================================
class Stage
{
public:
    // ---- 定数：コース ----
    static constexpr float TRACK_HALF_WIDTH = 220.0f; // コースの幅の半分
    static constexpr float TILE_LENGTH = 100.0f;      // 床タイル 1 枚の長さ

    // ---- 定数：カメラ ----
    static constexpr float CAMERA_BACK = 470.0f;      // プレイヤーより何後ろにカメラを置くか
    static constexpr float CAMERA_HEIGHT = 205.0f;    // カメラの高さ
    static constexpr float CAMERA_LOOK_AHEAD = 400.0f;// 注視点がプレイヤーより何前か
    static constexpr float CAMERA_LOOK_HEIGHT = 40.0f;// 注視点の高さ
    static constexpr float FOV_NORMAL = 60.0f;        // 通常時の視野角（度）
    static constexpr float FOV_SLOW = 52.0f;          // 時間減速中の視野角（少しズームする）

    // ---- 定数：描画範囲 ----
    static constexpr float DRAW_BEHIND = 700.0f;      // プレイヤーより後ろに描く距離
    static constexpr float DRAW_AHEAD = 5200.0f;      // プレイヤーより前に描く距離
    static constexpr float FOG_START = 1400.0f;       // フォグが掛かり始める距離
    static constexpr float FOG_END = 5000.0f;         // 完全にフォグの色になる距離

    // ============================================================
    // 公開メソッド
    // ============================================================

    // 画像の読み込み（DxLib_Init 後に 1 回）
    static void Init(void);

    // 夜空を描く（2D。3D 描画の前に呼ぶ）
    static void DrawSky(void);

    // カメラを設定する。focusX = プレイヤーの X、slowAmount = 0～1
    static void SetupCamera(float focusX, float slowAmount, VECTOR shake);

    // 3D 描画の開始／終了（Zバッファ・フォグの設定）
    static void BeginWorld(void);
    static void EndWorld(void);

    // 不透明な物体：地面・ビル・コース（穴は traps の TRAP_GAP から求める）
    static void DrawSolid(float focusX, float time, const std::vector<Trap>& traps);

    // 発光する物体：ネオン看板・レール・飛ぶ車など
    // （Effects::BeginGlow〜EndGlow の間で呼ぶ）
    static void DrawGlow(float focusX, float time, const std::vector<Trap>& traps);

private:
    // ---- 画像 ----
    static int s_skyHandle;
    static int s_buildingHandle;
    static int s_signHandle;

    // ---- ポリゴンのまとめ描き用バッファ ----
    static std::vector<VERTEX3D> s_vertices;

    // 内部ヘルパー
    static void DrawGround(float focusX);
    static void DrawBuildings(float focusX);
    static void DrawTrack(float focusX, const std::vector<Trap>& traps);
    static void DrawSigns(float focusX);
    static void AddQuad(VECTOR p0, VECTOR p1, VECTOR p2, VECTOR p3,
        float u0, float v0, float u1, float v1, COLOR_U8 color);
};
