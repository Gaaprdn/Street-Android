// FIFA Street, tahap 1: deteksi pertandingan (kosong).
// Deteksi NBA lewat nama file (D:\sfx\Enviro.ast = mulai, D:\fe\ldscreen.viv = selesai) dan bacaan memori NBA dibuang.
// Akibatnya InMatch() selalu false sampai tahap 7a menemukan penanda pertandingan hidup di XBE FIFA. Selama itu kontrol sentuh
// memakai tampilan menu dan ikon match tidak tampil (tahap 10 bergantung pada 7a).
#include <cstdint>
#include <string>

namespace kernel {
// dipanggil SDK pada tiap file yang dibuka game (weak, sdk/runtime/kernel/files.cpp). Tahap 1: tidak melakukan apa pun.
void NoteFileOpen(const std::string&) {}
}  // namespace kernel

namespace game {
// dipanggil tahap 7a nanti bila penanda "hidup" FIFA ketemu
void NoteMatchLive(bool) {}

bool InMatchFile() { return false; }

bool InMatch() { return false; }
}  // namespace game
