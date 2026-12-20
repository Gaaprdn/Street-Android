// FIFA Street, tahap 1: penguasaan bola, status jeda, dan meter (kosong).
// Semua pembacaan memori NBA dibuang (0x46701C, 0x45DC20, 0x45DD9C, 0x44CE50, 0x44CE58 dan offset struktur di dalamnya).
// Fungsi dipertahankan supaya pemanggilnya (native/input.cpp, native/touch.cpp, src/common/menu.cpp) tetap bisa dikompilasi.
// Pengganti dicari di XBE FIFA: jeda (tahap 6b), pemegang bola dan tim pengguna (tahap 8), "hidup" untuk InMatch() (tahap 7a).
#include <cstdint>

#include "cpu/x86_context.h"

namespace game {
bool ReplayHudUp() { return false; }
void SilentMeansAttack(int64_t) {}
bool PlayActive() { return true; }  // true = tombol main tetap tampil (sama seperti stub sebelumnya)
bool HighlightUp(int64_t) { return false; }
void PauseOff(const char*) {}
void NotePauseOverlay() {}
bool MatchPaused() { return false; }
void PauseNoteStart() {}
void PauseObservePad(bool, bool, bool, bool) {}
int PauseDepth() { return 0; }
void ResetPossessionRole() {}
void PollPossession() {}
// Gamebreaker adalah fitur NBA; padanan di FIFA dievaluasi di tahap 6d. Selama itu B tidak berubah jadi kombo.
bool GamebreakerReady() { return false; }
void NotePadA(bool) {}
}  // namespace game

void PossMoveA(X86Context&, uint8_t*) {}
void PossJuggle(X86Context&, uint8_t*) {}
void PossHudUpdate(X86Context&, uint8_t*) {}
