// FIFA Street, tahap 7a (versi file): deteksi pertandingan lewat nama file yang dibuka game.
// TERUKUR dari hud_diag.log 0.1.38 (satu sesi: menu, satu pertandingan sekitar 30 dtk, jeda, keluar ke menu):
//   mulai   = D:\\DATA\\frontend\\ingame.big dibuka (38.28 dtk; tidak dibaca sebelum itu), disusul stadium\\*.big, models.big, aptanims\\ig.viv
//   selesai = frontend dimuat ulang: preloadz.big (hanya dibuka di boot 9.85 dtk dan saat kembali ke menu 150.74 dtk), feman.big, FE_SFX.ABK
// Batasan (DUGAAN/BELUM): flag menyala sejak LOADING pertandingan (bukan saat bola mulai jalan) dan tetap menyala di menu jeda,
// karena jeda belum dideteksi (tahap 6b). Satu stadion (dyckman) dan satu mode teruji.
#include <atomic>
#include <cctype>
#include <cstdint>
#include <string>

namespace kernel {
namespace {
std::atomic<bool> g_in_match_file{false};

bool EndsWith(const std::string& s, const char* tail) {
    const size_t n = std::char_traits<char>::length(tail);
    return s.size() >= n && s.compare(s.size() - n, n, tail) == 0;
}
}  // namespace

bool MatchFlag() { return g_in_match_file.load(); }

// dipanggil SDK pada tiap file yang dibuka game (weak, sdk/runtime/kernel/files.cpp), thread mana pun
void NoteFileOpen(const std::string& raw) {
    std::string n = raw;
    for (char& c : n) c = c == '/' ? '\\' : char(std::toupper(static_cast<unsigned char>(c)));
    if (EndsWith(n, "\\FRONTEND\\INGAME.BIG")) g_in_match_file = true;
    else if (EndsWith(n, "\\PRELOADZ.BIG") || EndsWith(n, "\\FRONTEND\\FEMAN.BIG")) g_in_match_file = false;
}
}  // namespace kernel

namespace kernel { bool MatchFlag(); }

namespace game {
// dipanggil tahap 7a nanti bila penanda "hidup" di memori ketemu (belum ada)
void NoteMatchLive(bool) {}

bool InMatchFile() { return kernel::MatchFlag(); }

bool InMatch() { return kernel::MatchFlag(); }

// trik render turunan NBA (pemampatan HUD 4:3, pemotongan render target sekunder, refleksi kubus, tabel FX) belum diverifikasi
// untuk FIFA; tampilan 3D tanpa trik itu sudah dikonfirmasi pengguna (0.1.40). Nyalakan hanya di tahap 7 setelah diukur.
bool MatchRenderTweaks() { return false; }
}  // namespace game
