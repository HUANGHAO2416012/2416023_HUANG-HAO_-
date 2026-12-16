// 直境 のステージ検証シミュレーター（開発用。ゲーム本体には含めない）
//
// 使い方（「x64 Native Tools Command Prompt for VS」で）：
//   build.bat            … ビルド（LevelSim.exe ができる）
//   LevelSim.exe         … 全ステージを検証
//   LevelSim.exe 5       … ステージ 5 だけ
//   LevelSim.exe 5 noslow… 時間減速を使わずに解けるか
//
// 出力：
//   no-input  … 何も操作しないとどこでミスするか（序盤で死ぬ＝ちゃんと遊ばせている）
//   pareto    … (ジャンプ数, 減速秒数) の最良の組み合わせ（これより少なくはできない）
//   3-STAR    … Config.cpp の parSlow / parJumps で★3 が取れるか
//
// ※ プレイヤーの物理と時間減速は Game::UpdatePlayer / Hud::Update と同じ式を書き写している。
//   そちらを変更したら、このファイルも合わせて変更すること。
//   R（プレイヤー半径）は Game::PLAYER_RADIUS と同じ値にすること。
//
// ・関卡データは本物の Config.cpp、罠の当たり判定は本物の Trap.cpp を使う
// ・プレイヤーの物理と時間減速は Game::UpdatePlayer / Hud::Update と同じ式
// ・フレームごとに状態集合を前に進め、(ジャンプ数, 減速時間) のパレート最適な解を探す
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include "Config.h"
#include "Trap.h"
#include "Effects.h"

// ---- Trap.cpp が参照する描画関数のダミー ----
void Effects::Glow(VECTOR, float, int, int, int, int) {}
VECTOR VGet(float x, float y, float z) { return VECTOR{ x, y, z }; }
VECTOR VAdd(VECTOR a, VECTOR b) { return VGet(a.x + b.x, a.y + b.y, a.z + b.z); }
VECTOR VSub(VECTOR a, VECTOR b) { return VGet(a.x - b.x, a.y - b.y, a.z - b.z); }
VECTOR VScale(VECTOR a, float s) { return VGet(a.x * s, a.y * s, a.z * s); }
float VDot(VECTOR a, VECTOR b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float VSize(VECTOR a) { return std::sqrt(VDot(a, a)); }
unsigned int GetColor(int, int, int) { return 0; }
int SetUseLighting(int) { return 0; }
int DrawCube3D(VECTOR, VECTOR, unsigned int, unsigned int, int) { return 0; }
int DrawSphere3D(VECTOR, float, int, unsigned int, unsigned int, int) { return 0; }
int DrawCapsule3D(VECTOR, VECTOR, float, int, unsigned int, unsigned int, int) { return 0; }

// ---- Game.h / Hud / Config と同じ定数 ----
const float RUN_SPEED = 8.0f, GRAVITY = 0.8f, JUMP_POWER = 16.0f, JUMP_CUT = 0.5f;
const int COYOTE = 6, BUFFER = 8;
const float FALL_LIMIT = 25.0f, GAP_MARGIN = 0.4f;
const float R = 35.0f; // Game::PLAYER_RADIUS と同じ
const float F = 1.0f / 60.0f;

struct St {
    float y, vy; bool grounded; int coyote, buf; bool cut; int hold;
    float ts, en; bool exh, slowOn;
    float slowUsed; int jumps;
    int parent; short action; // 復元用
};

static std::vector<Trap> traps;

static bool OverGap(float x)
{
    const float m = R * GAP_MARGIN;
    for (auto& t : traps) if (t.GetType() == TRAP_GAP && x >= t.GetX() + m && x <= t.GetGapEnd() - m) return true;
    return false;
}

// 罠の角度は累積 timeScale（W）だけで決まるので、W を指定して判定する
static std::vector<TrapData> datas;
static bool Hit(float px, float py, float W)
{
    for (size_t i = 0; i < datas.size(); i++)
    {
        TrapData d = datas[i];
        d.phase = d.phase + d.p2 * W;
        // Trap::Update と同じ正規化はしなくても sin/cos は同じ
        Trap t; t.Init(d);
        if (t.CheckHit(px, py, R)) return true;
    }
    return false;
}

// 1 フレーム。戻り値 false = ミス
static bool Step(St& s, float& W, int frame, bool jumpTrig, bool slowPressed)
{
    // Hud::Update
    if (s.exh && s.en >= Config::SLOW_ENERGY_MIN_START) s.exh = false;
    const bool slowing = slowPressed && !s.exh && s.en > 0.0f;
    if (slowing) { s.en -= F; s.slowUsed += F; if (s.en <= 0.0f) { s.en = 0.0f; s.exh = true; } }
    else { s.en += Config::SLOW_ENERGY_RECHARGE * F; if (s.en > Config::SLOW_ENERGY_MAX) s.en = Config::SLOW_ENERGY_MAX; }
    const float target = slowing ? Config::SLOW_TIME_SCALE : Config::NORMAL_TIME_SCALE;
    s.ts += (target - s.ts) * Config::TIME_SCALE_LERP;

    // Game::UpdatePlayer
    const bool held = s.hold > 0;
    if (jumpTrig) s.buf = BUFFER; else if (s.buf > 0) s.buf--;
    if (s.grounded) s.coyote = COYOTE; else if (s.coyote > 0) s.coyote--;
    float vy = s.vy;
    if (s.buf > 0 && s.coyote > 0) { vy = JUMP_POWER; s.buf = 0; s.coyote = 0; s.grounded = false; s.cut = true; s.jumps++; }
    if (s.cut && !held && vy > 0.0f) { vy *= JUMP_CUT; s.cut = false; }
    if (vy <= 0.0f) s.cut = false;
    if (s.hold > 0) s.hold--;
    vy -= GRAVITY;
    const float nx = (frame + 1) * RUN_SPEED;
    float ny = s.y + vy;
    s.grounded = false;
    if (!OverGap(nx) && ny <= R && ny > R - FALL_LIMIT) { ny = R; vy = 0.0f; s.grounded = true; }
    const bool fell = ny < R - FALL_LIMIT;
    s.y = ny; s.vy = vy;

    W += s.ts;
    if (fell) return false;
    return !Hit(nx, ny, W);
}

struct Node { St s; float W; };

int main(int argc, char** argv)
{
    const int FULL = 30, SHORT = 6, SLOW_BLOCK = 6;
    int only = (argc > 1) ? atoi(argv[1]) : 0;
    const bool noSlow = (argc > 2) && strcmp(argv[2], "noslow") == 0; // 減速なしで解けるか
    for (int li = 0; li < Config::LEVEL_COUNT; li++)
    {
        if (only && li + 1 != only) continue;
        const LevelData& L = Config::LEVELS[li];
        traps.clear(); datas.clear();
        for (int i = 0; i < L.trapCount; i++) { Trap t; t.Init(L.traps[i]); traps.push_back(t); datas.push_back(L.traps[i]); }
        const int frames = static_cast<int>(std::ceil(L.portalX / RUN_SPEED));

        // ---- 何もしないとどこで死ぬか ----
        {
            St s{}; s.y = R; s.grounded = true; s.ts = 1; s.en = Config::SLOW_ENERGY_MAX; float W = 0;
            int f = 0; for (; f < frames; f++) if (!Step(s, W, f, false, false)) break;
            printf("L%d %-14s goal=%5.0f  no-input: %s at x=%.0f\n", li + 1, L.name, L.portalX, f < frames ? "DIES" : "SURVIVES", f * RUN_SPEED);
        }

        // ---- 探索 ----
        std::vector<std::vector<Node>> layers;
        std::vector<Node> layer;
        St s0{}; s0.y = R; s0.grounded = true; s0.ts = 1; s0.en = Config::SLOW_ENERGY_MAX; s0.parent = -1; s0.action = 0;
        layer.push_back({ s0, 0.0f });
        layers.push_back(layer);
        bool failed = false;
        for (int f = 0; f < frames; f++)
        {
            std::unordered_map<std::string, std::vector<int>> buckets;
            std::vector<Node> next;
            const auto& cur = layers.back();
            for (int idx = 0; idx < (int)cur.size(); idx++)
            {
                const Node& n = cur[idx];
                bool slowOpts[2] = { n.s.slowOn, !n.s.slowOn };
                const int nSlow = (f % SLOW_BLOCK == 0 && !noSlow) ? 2 : 1;
                const bool canJump = (n.s.grounded || n.s.coyote > 0) && n.s.hold == 0 && (f % 2 == 0);
                const int jumps[3] = { 0, FULL, SHORT };
                const int nJump = canJump ? 3 : 1;
                for (int a = 0; a < nSlow; a++) for (int b = 0; b < nJump; b++)
                {
                    Node m = n;
                    m.s.slowOn = slowOpts[a];
                    if (jumps[b]) m.s.hold = jumps[b];
                    if (!Step(m.s, m.W, f, jumps[b] != 0, m.s.slowOn)) continue;
                    if (m.s.jumps > 30 || m.s.slowUsed > 20) continue;
                    m.s.parent = idx; m.s.action = (short)(b * 2 + (m.s.slowOn ? 1 : 0));
                    char key[160];
                    snprintf(key, sizeof key, "%d|%d|%d|%d|%d|%d|%d|%d|%d", (int)lroundf(m.s.y), (int)lroundf(m.s.vy * 2),
                        (int)lroundf(m.W * 6), (int)lroundf(m.s.ts * 20), (int)lroundf(m.s.en * 3), m.s.exh, m.s.hold > 0, m.s.grounded, m.s.slowOn);
                    auto& bk = buckets[key];
                    bool dominated = false;
                    for (int o : bk) { const St& os = next[o].s; if (os.jumps <= m.s.jumps && os.slowUsed <= m.s.slowUsed + 1e-6f) { dominated = true; break; } }
                    if (dominated) continue;
                    // 既存のうち m に支配されるものは無効化（jumps を大きくして実質除外）
                    for (int o : bk) { St& os = next[o].s; if (m.s.jumps <= os.jumps && m.s.slowUsed <= os.slowUsed + 1e-6f) { os.jumps = 999; } }
                    bk.push_back((int)next.size());
                    next.push_back(m);
                }
            }
            next.erase(std::remove_if(next.begin(), next.end(), [](const Node& z) { return z.s.jumps == 999; }), next.end());
            // parent インデックスが消えた要素でずれないように：remove 前に parent を使っているので OK（parent は前の層を指す）
            if (next.empty()) { printf("   UNSOLVABLE: all paths die by x=%.0f\n", (f + 1) * RUN_SPEED); failed = true; break; }
            const size_t CAP = 40000;
            if (next.size() > CAP)
            {
                // 「ジャンプが少ない順」と「減速が少ない順」から半分ずつ残す（どちらの解も失わないように）
                std::vector<Node> a = next, b = next;
                std::sort(a.begin(), a.end(), [](const Node& p, const Node& q) { return p.s.jumps != q.s.jumps ? p.s.jumps < q.s.jumps : p.s.slowUsed < q.s.slowUsed; });
                std::sort(b.begin(), b.end(), [](const Node& p, const Node& q) { return p.s.slowUsed != q.s.slowUsed ? p.s.slowUsed < q.s.slowUsed : p.s.jumps < q.s.jumps; });
                a.resize(CAP / 2);
                b.resize(CAP / 2);
                a.insert(a.end(), b.begin(), b.end());
                next.swap(a);
            }
            layers.push_back(std::move(next));
        }
        if (failed) continue;

        // ---- パレート最適な結果 ----
        auto fin = layers.back();
        std::sort(fin.begin(), fin.end(), [](const Node& a, const Node& b) { return a.s.jumps != b.s.jumps ? a.s.jumps < b.s.jumps : a.s.slowUsed < b.s.slowUsed; });
        float best = 1e9f;
        printf("   pareto (jumps, slow):");
        std::vector<int> picks;
        for (int i = 0; i < (int)fin.size(); i++)
        {
            if (fin[i].s.slowUsed < best - 1e-4f) { best = fin[i].s.slowUsed; printf(" (%d, %.2f)", fin[i].s.jumps, fin[i].s.slowUsed); picks.push_back(i); }
        }
        printf("\n   parSlow=%.1f parJumps=%d  -> %s\n", L.parSlow, L.parJumps, [&] {
            for (auto& n : fin) if (n.s.jumps <= L.parJumps && n.s.slowUsed <= L.parSlow + 0.001f) return "3-STAR FEASIBLE";
            return "3-STAR NOT FEASIBLE"; }());
        // 最初の解の行動列（ジャンプした位置）
        for (int pi = 0; pi < (int)picks.size() && pi < 2; pi++)
        {
            std::string path;
            int idx = picks[pi];
            for (int L2 = (int)layers.size() - 1; L2 > 0; L2--)
            {
                const St& s = layers[L2][idx].s;
                const int b = s.action / 2;
                if (b) { char t[32]; snprintf(t, sizeof t, " %s@%d", b == 1 ? "J" : "j", (L2) * 8); path = t + path; }
                idx = s.parent;
            }
            printf("   path%d:%s\n", pi, path.c_str());
        }
    }
    return 0;
}
