// FIFA Street, tahap 1: ganti teks judul dan deteksi menu pause lewat pembacaan file (kosong).
// Deteksi NBA (pembacaan D:\fe\ovl.viv di posisi 8889088 = menu pause terbuka) dibuang: posisi itu milik disc NBA.
// Penanda jeda FIFA dicari di tahap 6b.
#include <cstdint>
#include <string>

namespace kernel {
// dipanggil SDK pada tiap NtReadFile game. Tahap 1: isi buffer tidak diubah dan tidak ada yang dideteksi.
void PatchRead(const std::string&, uint8_t*, uint32_t, uint64_t) {}
}  // namespace kernel

namespace game {
bool TitleTextPatched() { return false; }
}  // namespace game
