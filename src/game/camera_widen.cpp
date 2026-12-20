// FIFA Street, tahap 7b: aspek kamera pertandingan.
// TERUKUR di default.xbe FIFA (SHA-1 739a2fdb...): fungsi 0xD73F0 memberi aspek kamera. Bila salah satu byte [[0x2ECDF8]+0x2DAC]
// atau [..+0x2DAD] menyala ia mengembalikan float di 0x289CC8 (16:9), kalau tidak float di 0x289CCC (4:3). Pemanggilnya:
// 0x10FA34 (menyimpan ke kamera [+0xC4]), 0x128A20 (thunk ke 0xD73F0), 0x132E13 (pembagi di perhitungan proyeksi).
// Kedua float itu ada di .rdata dan tidak dirujuk kode lain (xref: hanya 0xD7409 dan 0xD7410), jadi menulis keduanya dengan bentuk
// bingkai (game::Aspect(): 4:3, 16:9, 18:9, atau layar penuh) membuat kamera cocok dengan bingkai tanpa menyentuh bendera widescreen game.
// DUGAAN/BELUM: kamera yang dibuat sebelum present pertama tetap 4:3; konstanta 4:3 lain (0x2D724 untuk fov 45 dan global lazy
// di 0x2ED3E0 lewat 0x131380) tidak disentuh, jadi adegan 3D menu mungkin masih sempit; HUD belum dipampatkan (tahap 7c).
#include <cstdint>
#include <cstring>

#include "common/aspect.h"
#include "kernel/kernel.h"

namespace game {
namespace {
constexpr uint32_t kAspect169 = 0x289CC8;  // dipakai bila bendera widescreen game menyala
constexpr uint32_t kAspect43 = 0x289CCC;   // dipakai bila tidak

void PutFloat(uint32_t va, uint32_t bits) {
    uint32_t cur;
    std::memcpy(&cur, kernel::HostPtr(va), 4);
    if (cur != bits) kernel::W32(va, bits);
}
}  // namespace

void WidenAspect() {
    if (!kernel::g_base) return;
    const float a = Aspect();
    if (!(a >= 1.0f && a <= 4.0f)) return;
    uint32_t bits;
    std::memcpy(&bits, &a, 4);
    PutFloat(kAspect43, bits);
    PutFloat(kAspect169, bits);
}
}  // namespace game
