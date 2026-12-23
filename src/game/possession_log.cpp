// FIFA Street: tim pengguna memegang bola atau tidak (cara dari FIFA Street 2, alamat diukur di default.xbe SHA-1 739a2fdb...).
//   update state gerak 0x14E100: ecx = state, [state+4] = konteks, [konteks+4] = pemain yang dikendalikan
//   bola = [[pemain+0x9a8]+0x5d0]; pemegang bola = [bola+0x374] (0 = bola lepas); tim = [pemain+0x3e8]
// Game sendiri membandingkan [pemegang+0x3e8] dengan [pemain+0x3e8] di 0x14C9C2..0x14C9E4.
#include <atomic>
#include <chrono>
#include <cstdint>

#include "common/hudlog.h"
#include "cpu/x86_context.h"
#include "host.h"
#include "kernel/kernel.h"

namespace {
using kernel::R32;

std::atomic<int> g_role{-1};        // -1 belum ada, 0 menyerang, 1 bertahan
std::atomic<int64_t> g_move_ms{0};  // kapan state gerak terakhir jalan
constexpr int64_t kSilentMs = 800;

int64_t NowMs() {
    static const auto t0 = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count() + 1;
}

void Role(bool defending) {
    touch::SetDefending(defending);
    if (g_role.exchange(defending ? 1 : 0) != (defending ? 1 : 0))
        hudlog::Line("possession: %s", defending ? "DEFENSE" : "ATTACK");
}
}  // namespace

namespace game {
bool ReplayHudUp() { return false; }
// kiper memegang bola (juga saat trik): state gerak berhenti jalan, jadi kata "bertahan" yang terakhir akan tertinggal.
// Diam lebih dari kSilentMs = kembali menyerang; tick berikutnya dengan pemegang tim lawan menyetel bertahan lagi.
void SilentMeansAttack(int64_t last_move) {
    if (g_role.load() == 1 && NowMs() - last_move >= kSilentMs) Role(false);
}
bool PlayActive() {
    const int64_t t = g_move_ms.load();
    if (t) SilentMeansAttack(t);
    return true;  // tombol tetap selalu tampil selama pertandingan
}
bool HighlightUp(int64_t) { return false; }
void PauseOff(const char*) {}
void NotePauseOverlay() {}
bool MatchPaused() { return false; }
bool GamebreakerReady() { return false; }
void PauseNoteStart() {}
void PauseObservePad(bool, bool, bool, bool) {}
int PauseDepth() { return 0; }
void ResetPossessionRole() {  // pertandingan baru (src/game/match_state.cpp)
    g_role = -1;
    g_move_ms = 0;
    touch::ResetRole();
}
void PollPossession() {}  // tidak dipakai: peran diisi hook PossMoveA
void NotePadA(bool) {}
}  // namespace game

// hook 0x14E100 (tools/game_hooks.toml), tiap frame selama state gerak pemain yang dikendalikan
void PossMoveA(X86Context& ctx, uint8_t*) {
    g_move_ms = NowMs();
    const uint32_t context = R32(ctx.ecx + 4);
    const uint32_t player = context ? R32(context + 4) : 0;
    const uint32_t manager = player ? R32(player + 0x9a8) : 0;
    const uint32_t ball = manager ? R32(manager + 0x5d0) : 0;
    const uint32_t owner = ball ? R32(ball + 0x374) : 0;
    if (!owner) return;  // bola lepas atau di udara: kata tombol tetap
    Role(R32(owner + 0x3e8) != R32(player + 0x3e8));
}

void PossJuggle(X86Context&, uint8_t*) {}
void PossHudUpdate(X86Context&, uint8_t*) {}
