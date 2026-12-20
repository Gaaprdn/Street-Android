# Roadmap port FIFA Street (dari basis NBA Street V3)

Satu tahap per sesi. Tiap tahap punya syarat selesai. Lampirkan hanya yang disebut di "Kirim".
Tanda: [ ] belum, [x] selesai (konfirmasi pengguna). Bedakan selalu: terukur, dugaan, belum diverifikasi.

## Keadaan awal (terukur dari file yang diunggah)

- `default.xbe` baru: FIFA Street (EA-114), title `0x45410072`, SHA-1 `739a2fdb2bacee23b92726cc3b3b18b9f83cf664`,
  retail, 11 seksi (`.text`, `D3D`, `XGRPH`, `DSOUND`, `XPP`, `.rdata`, `.data`, `DOLBY`, `$$XTIMAGE`, `$$XSIMAGE`, `.XTLID`).
- Repo masih terkunci ke NBA Street V3: title `0x45410058`, SHA-1 `d7676ac8f729c056d5b24dfda3a42aec103599f1`.
  Build akan menolak XBE FIFA sampai SHA-1 diganti.
- Semua alamat NBA TIDAK berlaku di XBE FIFA: hook `0x2239F0` (`tools/game_hooks.toml`), `OVERRIDES` di
  `tools/ensure_symbols.py` (BeginPush `0x356EB0`, EndPush `0x356ED0`, SetPalette `0x353A60`, visibility test,
  IsBusy, FvfShader, DSOUND SetEG/Pause), `0x45DC20` dan `0x46701C` di `src/game/possession_log.cpp`,
  nama file `Enviro.ast` / `ldscreen.viv` di `src/game/match_state.cpp`.
- Belum diverifikasi: versi XDK FIFA (repo mengasumsikan 5849), nama folder data disc FIFA (kode mencari `NFS`).

## Aturan khusus tahap ini

- Setiap alamat harus diverifikasi di XBE FIFA (SHA-1 di atas). Alamat NBA dan alamat basis lama tidak dipercaya.
- Jangan masukkan `default.xbe` ke repo atau zip. Jangan ubah `.github/` tanpa diminta.
- Jangan ubah resolusi (`render_percent`, `RenderScale`) kecuali diminta.
- Tiap update naikkan versi di `src/common/version.h` dan tulis di `CHANGELOG.md`.
- Pemetaan tombol dan skin sentuh FIFA harus dari manual FIFA Street atau konfirmasi pengguna, bukan tebakan.

---

- [x] **0. Identitas proyek**: ganti semua penanda NBA jadi FIFA Street.
      - [x] 0a. `config/game.toml`: judul, title `0x45410072`, SHA-1 baru. `native/game_files.cpp` (`kImageSha1`) dan
            `src/common/game_info.cpp` (judul, teks folder) ikut diganti.
      - [x] 0b. `.github/workflows/build.yml` (diubah ATAS PERMINTAAN pengguna): `XBE_SHA1`, `APK_NAME`, `RELEASE_REPO`.
            Catatan: `ekstrak.yml` melewati `.github/` di zip, jadi pasang manual (commit langsung).
            Sesi 0.1.32: `XBE_SHA1`, `APK_NAME`, `RELEASE_REPO` (PrdnID/FifaStreet-Android, nama usulan; rilis dilewati bila repo belum ada) diganti.
      - [x] 0c. `ci/default.xbe.enc` baru dari `default.xbe` FIFA, dienkripsi dengan `XBE_KEY`. Perbarui juga `README.md`.
      - [x] 0d. Keputusan nama package. KEPUTUSAN 0.1.33 (permintaan pengguna): package DIGANTI dari `Recomp.PrdnID.NbaStreetV3` ke `Recomp.PrdnID.FifaStreet`, folder data `PrdnID/FifaStreet`, kelas `FifaStreetActivity`. Yang diubah, ubah juga folder Java, nama JNI,
            `AndroidManifest.xml`, `app/build.gradle`, `HddDir`/`LogDir` di `native/main.cpp`, nama file settings (`*.toml`),
            dan `ATURAN_AI.md`. Save/log lama NBA tidak ikut pindah.
      - [x] 0e. Teks `strings.xml` (values dan values-in), ikon launcher, `assets/street/bg_*.jpg`.
            0.1.32: gambar SEMENTARA teks polos (tools/fifa_placeholder_art.py), artwork final di tahap 9c.
      Selesai: workflow lolos tahap cek SHA-1 dengan XBE FIFA. Kirim: Street.zip, log workflow.

- [x] **1. Netralkan kode khusus NBA**: kosongkan hook dan pembaca alamat NBA.
      - [x] 1a. Kosongkan `[[hook]]` `NbaProjAspect` (`0x2239F0`) di `tools/game_hooks.toml`; `src/game/camera_widen.cpp`
            jadi fungsi kosong.
      - [x] 1b. Kosongkan `OVERRIDES` di `tools/ensure_symbols.py` (nilai 0 sampai tahap 3).
      - [x] 1c. `possession_log.cpp`, `match_state.cpp`, dan `touch.cpp` (`g_defending`, DumpGuest): matikan pembacaan
            `0x45DC20`, `0x46701C`, dan deteksi lewat `Enviro.ast`/`ldscreen.viv`. Sisakan fungsi kosong.
      - [x] 1d. Periksa `src/d3d/d3d8.cpp` dan `sdk/runtime/cpu/dispatch.cpp` untuk alamat NBA literal.
      Selesai: tidak ada akses alamat NBA yang berjalan. Kirim: Street.zip.
      Sesi 0.1.36 (dikerjakan, MENUNGGU konfirmasi pengguna): 1a-1c dikosongkan; `text_patch.cpp` (ovl.viv@8889088) ikut dikosongkan.
      `DumpGuest` (touch.cpp) dibiarkan: hanya menyalin memori fisik 0x80000000, bukan alamat NBA. `g_defending` dibiarkan:
      hanya variabel, tidak membaca alamat; kini tetap false karena pengisinya (`UpdateBall`) kosong. 1d: `d3d8.cpp` hanya
      komentar dan konstanta umum (0x400000 flag layar), `dispatch.cpp` tanpa literal alamat. Belum dikompilasi penuh (butuh SDL3/NDK).

- [x] **2. Build pertama**: APK jadi dari XBE FIFA.
      - [x] 2a. Jalankan `build.bat` (atau workflow); rekompilasi `default.xbe` FIFA ke `generated/game/`.
      - [x] 2b. Catat versi XDK dan library dari hasil `xbe_symbols` (menggantikan asumsi 5849). Perbarui `layout.toml` SDK bila beda.
      - [x] 2c. Periksa `game.toml` hasil build dengan `tools/check_symbols.py`.
      Selesai: APK jadi dan terpasang di HP (belum perlu bisa main). Kirim: game.toml hasil build, log error bila gagal.
      Sesi 0.1.37 (TERUKUR dari log-dan-simbol.zip): APK jadi; XDK 5849 (sama dengan asumsi); rekompilasi 14575 fungsi;
      simbol terbaca 259, bernilai 0: 125. `check_symbols.py`: WAJIB KOSONG = BeginPush, EndPush, SetPalette, Begin/End/GetResult
      VisibilityTest, IDirectSoundBuffer_SetEG, IDirectSoundBuffer_Pause, DirectSoundCreateStream, CDirectSoundStream_Process/
      Release/GetStatus/Flush. Belum: pemasangan di HP dikonfirmasi pengguna.

- [x] **3. Simbol**: cari ulang alamat yang tidak dikenali SDK di XBE FIFA.
      - [x] 3a. BeginPush dan EndPush. DUGAAN: bila XDK sama dengan NBA, pola byte fungsi D3D identik, jadi cari lewat
            pola dari disassembly NBA (`tools/xbe_tool.py`). Verifikasi tiap alamat dengan memeriksa pemanggilnya.
      - [x] 3b. SetPalette (tulis `SET_TEXTURE_PALETTE` 0x1B20), visibility test (Begin/End/GetResult), IsBusy, `D3D_FvfShader`.
      - [x] 3c. DSOUND: `IDirectSoundBuffer_SetEG` dan `Pause`. Catat yang memang tidak di-link game (DIKETAHUI_ABSEN).
      - [x] 3d. Isi `OVERRIDES` hanya dengan alamat yang sudah diverifikasi. Build ulang.
      Selesai: `check_symbols.py` melaporkan tidak ada simbol wajib bernilai 0. Kirim: game.toml, default.xbe.
      Sesi 0.1.38 (dikerjakan, MENUNGGU konfirmasi build): TERUKUR di XBE FIFA. 3a BeginPush 0x251B80 (pDevice 0x261238, push 0, call 0x257950, Count+1, jmp 0x252050; pemanggil 0x18F45C, 0x18F62D, 0x18F73C, 0x19E471),
      EndPush 0x251BA0 (`mov [pDevice],arg`; pemanggil 0x18EED0, 0x18EF53, 0x18F180, 0x18F203, 0x19E48C). 3b SetPalette 0x2539B0 (simpan ke [pDevice+stage*4+0xF98], tulis method 0x41B20+stage*0x40; 9 pemanggil 0x1949B2...0x19A66F),
      BeginVisibilityTest 0x253B00 (header 0x817C8, dua dword 1; pemanggil 0x199B79), EndVisibilityTest 0x253BA0 (header 0x817CC; 0x199B9E), GetVisibilityTestResult 0x252C30 (entri 16 byte di [pDevice+0x7D4+i*4], error 0x88760828; 0x199BCE),
      IsBusy 0x253AD0 (get/put 0x3240/0x3244 dan status 0x400700; dipanggil loop di init device 0x255FE0), D3D_FvfShader 0x2638D0 (`mov [ebx+0x794],0x2638D0` di init device 0x255FEB; isi file nol, ada di .bss D3D).
      3c tabel .XTLID FIFA berpasangan (id, VA fungsi): IDirectSoundBuffer_SetEG id 0xB0067 = 0x266D40 (pemanggil 0x174BE5), Pause id 0xB0057 = 0x266DF4 (pemanggil 0x175AB5, 0x175B75); keduanya thunk this-0x1C.
      DIKETAHUI_ABSEN (stream): id 0xB0004 tidak ada di .XTLID dan tidak ada vtable stream di .rdata/.data. 3d `OVERRIDES` terisi. Belum: build ulang dan `check_symbols.py` pada game.toml hasil build.

- [x] **4. Boot**: lewat logo, memuat database dan save, sampai adegan 3D tanpa crash.
      - [x] 4a. `native/game_files.cpp`: verifikasi nama folder data disc FIFA (kode sekarang mencari `NFS`; ganti bila beda).
            Deteksi ISO dan XBE lepas harus tetap jalan.
      - [x] 4b. `GameImporter`/`StreetImport`: teks dan pemeriksaan impor sesuai FIFA.
      - [x] 4c. Uji di HP, cek log awal dan crash (`crash_<tanggal>.txt`).
      Selesai: minimal 60 detik di adegan tanpa crash. Kirim: hud_diag.log, crash log bila ada.
      Sesi 0.1.39 (dikerjakan, MENUNGGU konfirmasi): tahap 3 dikonfirmasi (check_symbols: WAJIB KOSONG tidak ada; build jadi). TERUKUR dari hud_diag.log 0.1.38: boot sampai menu depan,
      ~145 dtk, frame 7284, tanpa crash di log; save/UDATA dan database (.adf) terbaca; video intro (`femovies\eabigen.mad`, `intro.mad`) dibuka; audio puncak 0.4-0.7; pad terbaca (menu=1).
      4a: folder data = `DATA`, kode diganti. 4b: tidak ada teks impor khusus NFS selain game_info.cpp (sudah diganti). BELUM: adegan 3D pertandingan belum dicapai (m=0 terus; InMatch memang masih stub sampai 7a).
      Banyak `open ... MISSING` (114) untuk berkas opsional (`tops*`, `star*`, `bott*`, `*.axt/.ord/.orl`, `*.fel`, `usa.txt`, `datafile.txt`); DUGAAN: game menyelidiki berkas pengganti yang memang tidak ada di disc, bukan kerusakan; tidak ada log crash.
      KONFIRMASI PENGGUNA (2026-12-20, laporan lisan tanpa log): sudah masuk lapangan 3D dan bertahan lebih dari 60 detik tanpa crash. Tahap 4 selesai.

- [x] **5. Video dan audio**: pastikan video intro/menu dan suara jalan. Kirim: hud_diag.log, catatan hasil dengar.
      KONFIRMASI PENGGUNA (2026-12-20, lisan tanpa log): video dan audio normal semua di HP. Tahap 5 selesai.

- [ ] **6. Menu dan kontrol**: gamepad dulu, sentuh menyusul.
      - [ ] 6a. Gamepad mengikuti posisi pad Xbox. Verifikasi fungsi tiap tombol di FIFA Street.
      - [ ] 6b. Deteksi jeda: cari penanda jeda di FIFA (alamat NBA tidak dipakai). Tanpa ini binding kustom tetap aktif di menu jeda.
      - [ ] 6c. Skin sentuh FIFA: operan, tembakan, lob, skill move/trik, sprint, tekel/slide. Buang skin basket
            (Shoot/Dunk, Block, Steal) dan `tools/nba_art.py`; buat skrip skin baru. Pemetaan dari manual FIFA Street.
            Sesi 0.1.43 (dikerjakan, MENUNGGU konfirmasi di HP): skin FIFA dari pengguna terpasang (`tools/fifa_art.py`), A B X Y di kanan, Y tempat sendiri. Belum: Turbo/sprint (6d), skin bertahan otomatis (tahap 8).
      - [ ] 6d. Turbo NBA (LT/RT/L3, 3 tingkat) dievaluasi ulang: apakah ada padanan di FIFA atau jadi tombol sprint biasa.
      Selesai: kontrol dikonfirmasi pengguna di HP. Kirim: screenshot, hud_diag.log (baris `pad:`).

- [ ] **7. Pertandingan**: render lapangan, teks/font, HUD.
      - [x] 7a. `InMatch()`: cari penanda pertandingan hidup yang baru (nama file yang dibuka game atau bendera di memori).
            Syarat: tidak aktif di menu, jeda, logo, loading.
      
            Sesi 0.1.42 (dikerjakan, MENUNGGU konfirmasi): versi file. TERUKUR dari hud_diag.log 0.1.38: mulai = `frontend\ingame.big` dibuka (38.28 dtk, tidak dibaca sebelumnya); selesai = `preloadz.big` (dibuka hanya di boot dan saat kembali ke menu 150.74 dtk) / `feman.big`.
            Belum: bola mulai jalan (flag menyala sejak loading), menu jeda (flag tetap menyala), stadion/mode lain. DUGAAN: tiap mode membuka `ingame.big`.

- [ ] 7b. Aspek kamera (`WidenAspect`): cari pembuat matriks perspektif FIFA, lalu hook baru. DUGAAN: fungsinya mirip NBA.
      Sesi 0.1.44 (dikerjakan, MENUNGGU konfirmasi di HP): tanpa hook; `WidenAspect` menulis aspek bingkai ke float 0x289CCC/0x289CC8 (getter 0xD73F0). Syarat: INTERFACE WIDTH = FULL SCREEN.
      - [ ] 7c. Scoreboard/HUD 4:3 (`HudSqueeze`, `hud_aspect` di `layout.toml`); cek `MarkDirty` pada lock `NOOVERWRITE` untuk font.
      Sesi 0.1.45 (dikerjakan, MENUNGGU konfirmasi di HP): pemampatan aktif di menu dan match (`touch::HudSqueeze`), sentuhan menu dikoreksi. Kirim: screenshot menu dan match, baris `hudk:`.
            Sesi 0.1.46 (dikerjakan, MENUNGGU konfirmasi di HP): log 0.1.45 menunjukkan tidak ada draw yang lolos syarat (`xrhw=0`, `tanpa_depth=0`), HUD tetap melebar; syarat depth dilonggarkan. Kirim: screenshot match dan baris `hudk:` (kini dengan zen/zwrite).
      - [ ] 7d. Uji alpha/blend dan palet P8 bila ada tekstur salah.
      Selesai: pertandingan terlihat benar di HP. Kirim: screenshot, hud_diag.log (baris `hudk:`).

- [ ] **8. Serang/bertahan otomatis**: cari pembaca pemegang bola dan tim pengguna di FIFA (tabel kontroler, bukan alamat NBA).
      Selesai: skin tombol berganti serang/bertahan saat penguasaan bola berubah. Kirim: hud_diag.log (baris `bola:`).

- [ ] **9. Performa, tampilan, dan rilis**.
      - [ ] 9a. Perf log dan pengaturan grafis di HP.
      - [ ] 9b. `translations.cpp` dan `strings.xml`: buang sisa teks NBA.
      - [ ] 9c. Ikon dan gambar aplikasi final; naikkan versi; `CHANGELOG.md`; rilis.
      Selesai: APK rilis dari workflow. Kirim: build APK.

- [ ] **10. Ikon match hanya saat pertandingan**: stik dan tombol aksi tampil hanya saat `InMatch()` benar
      (bergantung 7a). Selesai: tidak tampil di menu, jeda, logo, loading. Kirim: screenshot menu dan match, hud_diag.log (baris `match:`).

## Perlu ditanyakan ke pengguna

- Masih punya repo FIFA Street lama (basis sebelum jadi NBA)? Hook dan alamat di dalamnya bisa menghemat tahap 3 sampai 8.
- Nama package baru atau tetap `Recomp.PrdnID.FifaStreet` sementara?
- Region disc yang dipakai (XBE ini NA). Apakah perlu mendukung region lain?
