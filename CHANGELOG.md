## 0.1.1

- Tombol tendang menyala saat meter Game Breaker penuh; menekannya menjadi L + tendang.
- Label Beta dihapus. Rilis dan cek pembaruan pindah ke PrdnID/Street-Android.

## 0.1.57 (Beta, belum dirilis)

- Kombo Gamebreaker saat tombol berapi-api diganti menjadi L + tendang (LT + B).

## 0.1.56 (Beta, belum dirilis)

- Saat tombol tendang berapi-api, menekannya mengirim kombo Gamebreaker (B + LT + RT). Belum teruji di HP.

## 0.1.55 (Beta, belum dirilis)

- Tombol tendang (B Shooting) menyala berapi-api seperti NBA Street selama meter Gamebreaker HOME penuh. Kombo otomatis B + LT + RT bawaan NBA dihapus.

## 0.1.54 (Beta, belum dirilis)

- Bawaan: RESOLUTION NATIVE, INTERFACE WIDTH FULL SCREEN, GRAPHICS QUALITY ORIGINAL. Setelan tersimpan tidak diubah; tekan DEFAULTS untuk memakainya.
- Baris THEME dan unggah gambar CUSTOM dihilangkan.

## 0.1.53 (Beta, belum dirilis)

- Kontrol match mengikuti FIFA Street 2: L, R, LT, RT, L3, R3 dan D-pad ada di Edit Layout (menyerang dan bertahan), bawaan tersembunyi, skin WHITE LINE. Pilih lalu SHOW.
- LT jadi tombol biasa (tombol Turbo geser dihapus). Sprint otomatis saat stik kiri didorong jauh; geser 4 arah di Y untuk trik.
- Tata letak tombol tambahan yang tersimpan direset ke bawaan (tersembunyi) sekali.

## 0.1.52 (Beta, belum dirilis)

- Getar HP dikuatkan: VERY LIGHT sebelumnya hanya 12% (amplitudo sekitar 7-30 dari 255) sehingga diduga tidak terasa. Kini tiap level punya amplitudo minimum (50, 80, 120, 170). Opsi VIBRATION di menu kontrol game tetap harus ON.

## 0.1.51 (Beta, belum dirilis)

- Menu, pick sides, select team, dan layar loading tidak lagi menumpuk di tengah layar: isinya sebelumnya hanya selebar 45% layar karena dimampatkan dua kali (game 0,75 untuk layar lebar, aplikasi 0,6). Bentuk HUD bawaan kini 16:9 (`hud_aspect`), jadi isi menu sekitar 80% lebar layar (1,78 kali lebih lebar dari sebelumnya) dan HUD pertandingan ikut. Berkas `layout.toml` lama yang menyimpan 1.3333 dibaca sebagai 16:9 sekali. Bila terlalu lebar atau sempit, ubah `hud_aspect` di `layout.toml` (1.3333 = cara lama, 2.5 = mati).

## 0.1.50 (Beta, belum dirilis)

- Diagnosis musik (hanya aktif bila GENERAL > HUD LOG ON, perilaku game tidak berubah): `hud_diag.log` kini memuat baris `ds:` (aliran DirectSound dibuat, di-flush, dilepas; tiap 2 detik jumlah suara, aliran aktif, jeda, dan paket) dan hitungan `ds_process`, `ds_selesai`, `ds_batal`, `ds_kering`, `ds_flush`, `ds_discont`. Dipakai untuk mencari kenapa musik EA Trax tidak terdengar dan lagu berganti tiap 1,5 detik.

## 0.1.49 (Beta, belum dirilis)

- Layar awal bertema FIFA Street: latar baru (lapangan jalanan dengan pemain, logo FIFA Street ikut di gambar) menggantikan latar sementara hijau; judul "FIFA STREET (USA)" dan deskripsi baru (recomp tidak resmi oleh Prdn. Team, tidak berafiliasi dengan EA atau FIFA, gunakan disc game resmi milikmu sendiri, tanpa file game). Semua layar `StreetScreen` (layar awal, impor, akses penyimpanan, dst.) ikut memakai latar ini.
- Nama aplikasi di launcher: "Street" (permintaan pengguna, sebelumnya "StreetV3").
- Ikon aplikasi: gambar pemain salto (adaptive icon, pose penuh masuk zona aman).
- Fitur layar awal dari NBA Street V3: banner pengumuman dari `notice.json` di repo GitHub (judul, isi, tombol, dan tautan bisa diganti tanpa build ulang; mis. "Ada voting game di Telegram" dengan tombol IKUT VOTING), baru tampil bila tidak ada update; banner "UPDATE TERSEDIA" memuat daftar perubahan dari rilis GitHub (maks 5 baris); plat path dengan tombol SALIN dihapus bila game sudah terpasang.

## 0.1.48 (Beta, belum dirilis)

- Menu depan, layar lisensi, logo dan layar non-pertandingan lain: TERUKUR dari 5 screenshot 0.1.47 masih melebar (teks, bendera, tombol), walau `hud_diag.log` 0.1.47 menunjukkan sebagian draw lolos syarat. Penyebab dugaan: teks dan ikon menu menulis depth, jadi tidak lolos syarat depth write mati. Perbaikan: di luar pertandingan (`InMatch()` false) `ext.y = 2` memampatkan SEMUA draw 2D di target 4:3 (titik di tepi tetap penuh, jadi latar tetap memenuhi layar, tanpa bar hitam). Di dalam pertandingan aturan 0.1.46 (depth write mati) tetap.
- VIDEO FILL (permintaan pengguna: video terpotong, perbanyak regang): kotak video kini DIUKUR dari vertex draw-nya (`PositionBox`), bukan angka tetap 75%/70%; bila gagal, tebakan dari ukuran tekstur (704x480 = penuh bingkai). Zoom dikurangi jadi cukup untuk memenuhi tinggi ditambah 8%, sisa lebar lewat regang (di layar 20:9 sekitar zoom 1,1 sampai 1,5 dan regang 1,4 sampai 1,5 pada 100%, tergantung video).
- Log baru `film:` tiap 2 dtk saat video dengan VIDEO FILL > 0: ukuran tekstur, kotak terukur atau tebakan, zoom, regang.

## 0.1.47 (Beta, belum dirilis)

- VIDEO FILL (pengaturan GRAPHICS, di bawah INTERFACE WIDTH; disimpan `video_fill` 0 sampai 100, langkah 25): video (FMV) tampil di tengah dengan bar hitam kiri-kanan; kini bisa diperbesar ke seluruh bingkai. Zoom (kedua sumbu, atas-bawah terpotong) dan regang (hanya lebar) digabung dengan porsi sama (rata-rata geometrik), jadi 100% di layar 20:9 sekitar zoom 1,8x dan regang 1,25x. ORIGINAL (0) sama seperti sebelumnya.
- Cara kerja: `native/vulkan.cpp` mengenali draw yang membaca tekstur YUY2/UYVY selebar >= 320 sebagai kuad video dan mengirim skala x/y lewat `DrawConstants::ext.w/.z`; shader (`HudSqueeze`, `HudSqueezeClip`) menskalakan x dan y klip di sekitar tengah. Garam shader dinaikkan (`kHudSqueezeSalt`).
- DUGAAN/BELUM DIUJI: ukuran kuad video (75% lebar dan 70% tinggi bingkai 4:3) diukur dari satu screenshot video 640x448; video lain (704x480, logo EA) mungkin sedikit meleset sehingga 100% belum tepat memenuhi layar. Menu TIDAK diberi bar hitam (permintaan pengguna): tetap memakai pemampatan HUD dari 0.1.45/0.1.46.

## 0.1.46 (Beta, belum dirilis)

- Tahap 7c (perbaikan): `native/vulkan.cpp` `DrawConstants::ext.y` kini menyala bila faktor < 1 dan depth WRITE mati (sebelumnya juga menuntut depth TEST mati). TERUKUR dari hud_diag.log 0.1.45: `tanpa_depth=0` dan `xrhw=0` pada semua draw di menu dan match, jadi tidak ada draw HUD yang lolos dan HUD tetap melebar penuh (cocok dengan screenshot).
- Baris `hudk:` menambah `zen=` dan `zwrite=` (jumlah draw dengan depth test / depth write menyala dalam 2 dtk) untuk memeriksa dugaan di atas.
- DUGAAN/BELUM DIUJI: HUD FIFA memakai proyeksi ortografis (w tepat 1) lewat program vertex atau fixed-function dengan depth write mati. Bila HUD masih melebar, kirim baris `hudk:` baru: zwrite mendekati `draw` berarti syarat depth harus dilepas sepenuhnya; zen/zwrite kecil berarti HUD tidak ortografis w=1 dan perlu penelusuran program vertex.

## 0.1.45 (Beta, belum dirilis)

- Tahap 7c (HUD dan menu widescreen): lapisan 2D game (HUD pertandingan dan menu) kini dimampatkan ke tengah supaya bentuknya tetap 4:3 saat bingkai dilebarkan; latar dan lapisan layar penuh (titik di tepi) tetap penuh. Sebelumnya mekanisme ini (`HudSqueeze` di `native/vulkan.cpp`) mati karena terkunci di `MatchRenderTweaks()`; kini faktornya `touch::HudSqueeze()` (= bentuk HUD `hud_aspect` dibagi bentuk bingkai, 1 = mati), berlaku di menu dan match. Trik render NBA lain (potong render target, refleksi, tabel FX, HudPhase) tetap mati.
- Sentuhan menu (`FePointer`, `native/touch.cpp`) dikoreksi: titik sentuh di x ditarik balik sesuai faktor pemampatan supaya mengenai tombol yang digambar.
- Baris `hudk:` di hud_diag.log kini tercatat tiap 2 dtk di mana pun faktor < 1 (bukan hanya di match).
- Mematikan: `hud_aspect = 2.5` di layout.toml, atau INTERFACE WIDTH = ORIGINAL (4:3).
- DUGAAN/BELUM DIUJI: game sudah diberi tahu layar lebar saat boot (`app::Widescreen()` bila bingkai >= 3:2); bila FIFA sendiri sudah memampatkan 2D di mode itu, hasilnya terlalu sempit dan `hud_aspect` perlu dinaikkan. Video (FMV) dan lapisan 2D yang tidak digambar lewat XYZRHW/program vertex w=0/ortografis tidak tersentuh.

## 0.1.44 (Beta, belum dirilis)

- Tahap 7b (aspek kamera): `src/game/camera_widen.cpp` kini menulis bentuk bingkai (`game::Aspect()`) ke dua float aspek kamera game, 0x289CCC (4:3) dan 0x289CC8 (16:9), tiap present. TERUKUR di XBE FIFA: fungsi 0xD73F0 mengembalikan salah satunya dan dipanggil dari 0x10FA34 (kamera [+0xC4]), 0x128A20 (thunk) dan 0x132E13 (proyeksi); kedua float tidak dirujuk kode lain. Tanpa hook baru, tanpa perlu rekompilasi.
- Pakai: INTERFACE WIDTH = FULL SCREEN (atau 16:9 / 18:9) di panel pengaturan. Bawaan tetap ORIGINAL (4:3), jadi tanpa mengubahnya tidak ada perbedaan.
- Belum: HUD pertandingan masih meregang (tahap 7c), konstanta 4:3 lain (0x2D724, 0x2ED3E0) tidak disentuh.

## 0.1.43 (Beta, belum dirilis)

- Tahap 6c (sebagian): skin sentuh pertandingan diganti skin FIFA dari pengguna (`tools/ref/fifa_skin_attack.jpg`, `fifa_skin_defend.jpg`, dipotong oleh `tools/fifa_art.py`). Serang: B Shooting, A Passing, X Crossing, Y Show Off. Bertahan: B Intercept, A Switch, X Tackle, Y Show Off. Gambar `m_*`, `d_*`, `wl_*`, `wld_*` (a, b, x, y) ditimpa.
- Keempat tombol ada di kanan. Y tidak lagi berbagi tempat dengan B dan tidak lagi hanya tampil saat bertahan; B tidak lagi disembunyikan saat bertahan. Y kini bisa digeser di editor tata letak match. Tempat bawaan Y: x 0.8420, y 0.4700 (di atas X, kiri B); A, B, X tidak berubah.
- Tata letak tersimpan (`match_version` 16): Y yang masih menumpuk di B ikut pindah ke tempat baru; Y yang sudah digeser sendiri dibiarkan.
- Tidak diubah: gambar Turbo (`t_*.png`, masih skin lama) dan cincin stik. `tools/nba_art.py` kini hanya membuat dua hal itu (tidak lagi menimpa A B X Y).

## 0.1.42 (Beta, belum dirilis)

- Tahap 7a (versi file): `InMatch()` kini benar dari saat game membuka `D:\DATA\frontend\ingame.big` (mulai memuat pertandingan) sampai membuka `preloadz.big` atau `frontend\feman.big` (kembali ke menu depan). Terukur dari hud_diag.log 0.1.38 (satu sesi). Akibat: kontrol sentuh memakai tampilan match, ikon match tampil, dan binding gamepad kustom aktif di pertandingan.
- Batasan: menyala sejak layar loading dan tetap menyala di menu jeda (jeda belum terdeteksi, tahap 6b). Tulisan tombol match masih basket sampai 6c.
- Trik render turunan NBA (pemampatan HUD 4:3, pemotongan render target sekunder, refleksi kubus, tabel FX, HudPhase) dipindah ke `game::MatchRenderTweaks()` yang selalu false, supaya menyalakan `InMatch()` tidak mengubah gambar 3D FIFA yang sudah dikonfirmasi. 7b/7c/7d akan menyalakannya satu per satu setelah diukur.

## 0.1.41 (Beta, belum dirilis)

- Tahap 5 (video dan audio) selesai: pengguna mengonfirmasi video dan audio normal di HP. Hanya dokumen, tidak ada perubahan perilaku aplikasi.

## 0.1.40 (Beta, belum dirilis)

- Tahap 4 (boot) selesai: pengguna mengonfirmasi game masuk lapangan 3D dan bertahan lebih dari 60 detik tanpa crash. Hanya dokumen, tidak ada perubahan perilaku aplikasi.

## 0.1.39 (Beta, belum dirilis)

- Tahap 4a: folder data disc FIFA Street adalah `DATA` (terukur dari hud_diag.log 0.1.38: `D:\DATA\datafile.big`, `database\*.adf`, `AUDIO\...`, `femovies\*.mad`). `HasGameData` (native/game_files.cpp) kini mencari `DATA`, bukan `NFS`; teks pesan di `game_info.cpp` ikut. Dampak: `default.xbe` lepas hanya dianggap game bila folder `DATA` ada di sebelahnya; ISO tidak terpengaruh.

## 0.1.38 (Beta, belum dirilis)

- Tahap 3 (simbol): `tools/ensure_symbols.py` kini memuat 10 alamat yang dicari tangan di XBE FIFA (SHA-1 739a2fdb...): BeginPush 0x251B80, EndPush 0x251BA0, SetPalette 0x2539B0, Begin/End/GetResult VisibilityTest 0x253B00 / 0x253BA0 / 0x252C30, IsBusy 0x253AD0, `D3D_FvfShader` 0x2638D0, DSOUND SetEG 0x266D40 dan Pause 0x266DF4. Semuanya dari disassembly, tidak ada yang disalin dari NBA.
- `tools/check_symbols.py`: stream DSOUND (DirectSoundCreateStream, CDirectSoundStream_Process/Release/GetStatus/Flush) pindah ke DIKETAHUI_ABSEN karena FIFA tidak meng-link-nya; IsBusy dan D3D_FvfShader jadi WAJIB.
- Perlu rekompilasi (`build.bat` atau workflow) agar alamat masuk `game.toml`. Tidak ada perubahan kode host.

## 0.1.37 (Beta, belum dirilis)

- Tahap 2 (build pertama): workflow `build` dari XBE FIFA berhasil (`BUILD SUCCESSFUL`, APK release jadi). Rekompilasi: 14575 fungsi, 855378 instruksi. XDK terukur 5849 untuk semua library (XAPILIB, D3D8, XGRAPHC, DSOUND, XBOXKRNL, LIBCMT), jadi `layout.toml` SDK tidak diubah. `check_symbols.py`: 13 simbol wajib masih 0 (bahan tahap 3). Tidak ada perubahan perilaku aplikasi.

## 0.1.36 (Beta, belum dirilis)

- Tahap 1 (netralkan kode NBA): tidak ada lagi akses alamat NBA yang berjalan. Hook `NbaProjAspect` (0x2239F0) dihapus dari `tools/game_hooks.toml` dan `camera_widen.cpp` tinggal `WidenAspect()` kosong; `OVERRIDES` di `tools/ensure_symbols.py` dikosongkan (semua alamat NBA, nilai 0 sampai tahap 3); `possession_log.cpp` tidak lagi membaca 0x46701C, 0x45DC20, 0x45DD9C, 0x44CE50, 0x44CE58; `match_state.cpp` tidak lagi mendeteksi pertandingan lewat Enviro.ast/ldscreen.viv; `text_patch.cpp` tidak lagi mendeteksi menu pause lewat ovl.viv@8889088.
- Akibat sementara (sampai tahap 6b, 7a, 8): `InMatch()` selalu false, `MatchPaused()` selalu false, `GamebreakerReady()` selalu false (B tidak lagi jadi kombo B+LT+RT), serang/bertahan tidak berganti otomatis (tetap serang). Kontrol sentuh memakai tampilan menu.
- Salinan workflow di root zip: `build.yml` (XBE_SHA1 FIFA 739a2fdb..., APK FifaStreet.apk, rilis PrdnID/FifaStreet-Android) dan `ekstrak.yml` (Street.zip). Pindahkan ke `.github/workflows/` (timpa). Tanpa ini workflow masih memeriksa SHA-1 NBA dan akan menolak XBE FIFA.

## 0.1.35 (Beta, belum dirilis)

- Perubahan workflow dikirim sebagai salinan di root zip (ekstrak.yml, build.yml), karena ekstrak melewati .github/. Pindahkan ke .github/workflows/ (timpa yang lama). Tidak ada perubahan perilaku aplikasi.

## 0.1.34 (Beta, belum dirilis)

- Nama zip serah-terima diganti dari StreetV3.zip ke Street.zip (.github/workflows/ekstrak.yml, ATURAN_AI.md, CLAUDE.md, ROADMAP.md, HAPUS.txt). Tidak ada perubahan perilaku aplikasi.

## 0.1.33 (Beta, belum dirilis)

- Package diganti dari Recomp.PrdnID.NbaStreetV3 ke Recomp.PrdnID.FifaStreet: folder Java, kelas FifaStreetActivity, nama JNI, AndroidManifest, app/build.gradle, folder data PrdnID/FifaStreet (HddDir, LogDir), file pengaturan fifastreet.toml, nama executable Linux. Ini aplikasi BARU di HP: save, log, dan pengaturan NBA lama tidak ikut pindah, dan aplikasi NBA yang terpasang tidak tertimpa.
- Dihapus: StreetDialog.java dan GlassDialog.java (sudah tidak dipakai sejak 0.1.27) dan lima gambar NBA tak terpakai di assets/street (lewat HAPUS.txt).

## 0.1.32 (Beta, belum dirilis)

- Tahap 0 selesai: ci/default.xbe.enc dan default.xbe.enc dibuat dari XBE FIFA Street (SHA-1 739a2fdb2bacee23b92726cc3b3b18b9f83cf664); secret XBE_KEY harus diisi key baru.
- Repo rilis dan cek update jadi PrdnID/FifaStreet-Android; rilis otomatis dilewati (peringatan) bila repo itu belum ada.
- Ikon launcher dan latar layar awal diganti gambar sementara (teks polos); tools/fifa_placeholder_art.py.
- Package Recomp.PrdnID.NbaStreetV3 dan folder PrdnID/NbaStreetV3 tetap sementara.

## 0.1.31 (Beta, belum dirilis)

- Tahap 0, identitas proyek: judul aplikasi dan layar awal jadi FIFA Street (USA); config/game.toml, README, build.bat, build.sh, settings.gradle ikut. Workflow build.yml: XBE_SHA1 = 739a2fdb2bacee23b92726cc3b3b18b9f83cf664 (FIFA Street, title 0x45410072), nama APK FifaStreet.apk.
- Belum diganti: package Recomp.PrdnID.NbaStreetV3, folder PrdnID/NbaStreetV3, repo rilis, ci/default.xbe.enc, ikon dan gambar latar.

## 0.1.30 (Beta, belum dirilis)

- Layar awal: judul di atas kini "NBA Street V3 (USA)"; deskripsi tinggal "Unofficial Recomp by PRDN Studios" (baris nama game di deskripsi dihapus); path game dan SALIN tetap.
- Rilis otomatis: .github/workflows/build.yml membaca versi dari src/common/version.h, membangun APK dengan versi itu (-PversionName, -PgithubRepo=PrdnID/NSV3-Android), lalu membuat rilis v<versi> di https://github.com/PrdnID/NSV3-Android bila belum ada, berisi NbaStreetV3.apk dan catatan dari CHANGELOG.md.

## 0.1.29 (Beta, belum dirilis)

- Layar awal: tombol utama LANJUT (dan IMPOR GAME) dibesarkan: tulisan 20 -> 30, ikon 26 -> 36, tinggi tombol 62 -> 82.
- Deskripsi layar awal diganti: "NBA Street V3 (USA)" / "Unofficial Recomp by PRDN Studios", lalu path folder game di plat dengan tombol SALIN (kini juga tampil saat game sudah ada, bukan hanya saat game belum ada).
- Link update: cek pembaruan dan tombol UNDUH di banner kini memakai https://github.com/PrdnID/NSV3-Android (bawaan app/build.gradle: defaultGithubRepo; workflow rilis tetap bisa menimpanya lewat -PgithubRepo).

## 0.1.28 (Beta, belum dirilis)

- Pesan dari sisi native (game gagal dimulai; rilis game berbeda dari build, Ya/Tidak) tidak lagi memakai kotak sistem: tampil di skin StreetScreen yang sama (native/update.cpp: host::Message, Activity: showNativeMessage). Pilihan aman (Tidak) jadi tombol utama.
- Path folder game kini di plat gelap dengan tombol SALIN (layar awal tanpa game dan layar akses penyimpanan).

## 0.1.27 (Beta, belum dirilis)

- Semua layar di luar game kini satu skin (StreetScreen, gaya screenshot layar awal): progres impor dengan bilah dan persen, konfirmasi BATAL (Batalkan impor? / Lanjutkan Impor), impor gagal, impor selesai, bukan disc image Xbox (data game salah), akses penyimpanan, update tersedia, tidak ada update, kredit, tawaran laporan bug dan game macet.
- Setelah impor berhasil, layar awal kembali dengan tombol LANJUT (game tidak lagi mulai sendiri).
- Dihapus: StreetDialog, GlassDialog, gambar lama bg_import/bg_message/bg_street/dlg_access_id/import_fill, skrip tools/street_art.py, message_art.py, import_art.py.

## 0.1.26 (Beta, belum dirilis)

- Layar awal baru bergaya screenshot (StreetScreen.java): artwork lapangan penuh, judul NBA Street V3, keterangan port, tombol GITHUB (github.com/PrdnID) dan DONASI (sociabuzz.com/prdnid), banner UPDATE TERSEDIA dengan tombol UNDUH. Tombol utama LANJUT memulai game; native kini menunggu tombol itu (nativeStartGame). Tanpa file game, layar yang sama menampilkan "Letakkan file game (Region) di <folder>" dan tombol utamanya IMPOR GAME.
- Tahap 1 dari 2. Tahap 2: layar impor (progres), batalkan impor, gagal impor, data game salah, dan akses penyimpanan dipindah ke StreetScreen; StreetDialog dan GlassDialog dihapus.

## 0.1.25 (Beta, belum dirilis)

- Tempat dan ukuran bawaan D-pad dan A B X Y menu disamakan dengan screenshot pengguna: D-pad lebih kecil (skala 1.08 -> 0.81), A B X Y sedikit lebih besar (1.21 -> 1.466) dengan jarak antar tombol dirapatkan (x0.8). Tengah keduanya tidak berubah. Layout tersimpan yang masih di tempat bawaan lama ikut pindah; yang sudah kamu atur sendiri tidak diubah (RESET di halaman D-PAD memakai yang baru).

## 0.1.24 (Beta, belum dirilis)

- Layout menu (di luar match) kini punya tombol L, R, L2, R2, L3, R3 dan dua stik analog. Semuanya tersembunyi dari bawaan. Untuk memunculkan: Edit Layout, halaman D-PAD, ketuk tombolnya (tampil samar), tekan SHOW; geser dan ubah ukuran seperti tombol lain. Setelah tampil, ada di menu depan, submenu, menu pause, dan layar logo NBA. L dan R memakai tombol White dan Black, L2 dan R2 memakai LT dan RT, L3 dan R3 klik stik; stik kiri dan kanan bekerja di menu.
- Nama tombol di editor dan pengaturan: LT menjadi L2, RT menjadi R2, WHITE menjadi L, BLACK menjadi R. Tombol Turbo di match tidak berubah (tetap tempat L2 di layout match).
- Tempat bawaan baru (hanya untuk RESET atau yang belum pernah dipakai): R2 dan R digeser ke x 0.74 supaya tidak menimpa SELECT/START/gerigi; stik di tengah bawah. Tombol RESET di halaman D-PAD mengembalikan juga tombol dan stik ini ke hidden.
- Halaman D-PAD Edit Layout kini mengedit layout menu, halaman ANALOG layout match (ganti halaman memindahkan tampilan editor).

## 0.1.23 (Beta, belum dirilis)

- Baris SKIP MOVIES dihapus dari GENERAL, beserta pengaturan `skip_movies` (tidak ada kode lain yang memakainya).
- Pilihan CUSTOM di GRAPHICS QUALITY dihapus beserta semua barisnya (BLOOM, SHADOWS, REFLECTIONS, WATER DROPS, EFFECT DETAIL, TEXTURE DETAIL, TEXTURE COLOR, ANISOTROPIC FILTER, ANTI-ALIASING) dan pengaturan `gfx_*`. Sisa pilihan: LOW, MEDIUM, HIGH, ULTRA, MAX, ORIGINAL. Pengaturan lama CUSTOM dibaca sebagai ORIGINAL. THEME CUSTOM di TOUCH CONTROLS tidak berubah.

## 0.1.22 (Beta, belum dirilis)

- Pengaturan baru GENERAL > VIBRATION: OFF, VERY LIGHT (bawaan), LIGHT, MEDIUM, STRONG. Mengatur kekuatan getar motor HP saat game bergetar (kontrol sentuh); getar sangat pelan jadi bawaan. Getar stik fisik yang tercolok tidak berubah. Opsi VIBRATION di menu kontrol game sendiri tetap harus ON agar game mengirim getar.

## 0.1.21 (Beta, belum dirilis)

- Tombol Turbo di pertandingan dipindah ke bawah scoreboard (sebelumnya menimpa skor dan bar turbo HUD). Layout.toml lama yang Turbo-nya masih di tempat bawaan lama ikut pindah otomatis; posisi yang sudah kamu atur sendiri tidak diubah (RESET di Edit Layout juga memakai posisi baru).

## 0.1.20 (Beta, belum dirilis)

- Ikon aplikasi diganti dengan gambar STREET V3 dari pengguna (adaptive icon: gambar utuh di zona aman, latar buram dari gambar yang sama; PNG lama di mipmap-* ikut diganti).
- Koreksi: menu PAUSE di dalam pertandingan (Resume Game, Trick Book, Options, dst.) kini memakai tombol menu (D-pad, A B X Y), bukan tombol match. Pause dikenali dari game membuka overlay pause (ovl.viv), karena flag pause lama tidak pernah berubah. Start menutup menu pause.
- hud_diag.log mencatat baris `jeda: v3 menu_pause=.. sebab=..` tiap pause dibuka atau ditutup.

## 0.1.19 (Beta, belum dirilis)

- Tata letak bawaan disamakan dengan screenshot pengguna (2400x1080): match (stik kiri, Turbo di kiri atas stik, Steal/Block/Switch, stik SKILL, tiga tombol atas) dan menu (D-pad, berlian A B X Y). Pengguna yang sudah punya layout.toml perlu menekan RESET di Edit Layout.

## 0.1.18 (Beta, belum dirilis)

- Perampingan: 11 gambar sentuh yang tidak dipakai (xc_back, xc_start, xc_logo, xc_lt, xc_rt, xc_black, xc_white, xc_ls_ring, xc_ls_knob, xc_rs_ring, xc_rs_knob) dibuang dari aset APK. Tidak ada perubahan perilaku.

## 0.1.17 (Beta, belum dirilis)

- Koreksi: ikon dan tombol tampilan match (stik, Turbo, Block, Steal, Switch, dll.) muncul di menu dan layar lain di luar pertandingan. Kini tampilan match hanya dipakai saat pertandingan benar-benar berjalan (status pertandingan di game terbaca), bukan hanya karena file pertandingan pernah dibuka.
- Pilihan MATCH LAYOUT ON dibuang (memaksa tampilan match di semua layar); hanya AUTO dan OFF. Pilihan tersimpan ON dibaca sebagai AUTO.
- hud_diag.log mencatat baris `match:` setiap InMatch() berubah (untuk diagnosis).

## 0.1.16 (Beta, belum dirilis)

- COLOR STYLE tinggal empat pilihan: ORIGINAL, REALISTIC, MODERN, VIVID. SMOOTH, FILM, dan COLORFUL dihapus. VIVID baru: MODERN dengan saturasi dan vibrance lebih tinggi. Pilihan lama SMOOTH, FILM, atau COLORFUL yang tersimpan dibaca sebagai ORIGINAL; REALISTIC dan MODERN tetap sama.

## 0.1.15 (Beta, belum dirilis)

- Baris BRIGHTNESS dihapus dari menu GRAPHICS (halaman biasa dan CUSTOM). COLOR STYLE tidak berubah. Nilai "brightness" lama di nbastreetv3.toml diabaikan.

## 0.1.14 (Beta, belum dirilis)

- Koreksi: menu pause masih menampilkan kontrol match (stik, Turbo, Block, Steal, Switch). Menu pause kini dikenali dari adegan menu game (Sub/Menu) sehingga memakai D-pad dan A B X Y menu.

## 0.1.13 (Beta, belum dirilis)

- Koreksi: di layar tanpa adegan khusus di luar match (mis. logo NBA) D-pad dan A B X Y muncul di tempat layout bawaan yang tidak bisa diatur di mana pun. Kini semua layar di luar match memakai tempat menu yang diatur di Edit Layout halaman D-PAD.

## 0.1.12 (Beta, belum dirilis)

- Koreksi 0.1.11: D-pad grafiti lama dan A B X Y berwarna masih tampil di layar logo dan layar lain di luar match. Kini D-pad dan A B X Y memakai gambar Xbox Classic di semua layar di luar match (logo, menu, submenu, pause, Edit Layout). Gerigi, START, SELECT tetap white line. Match tetap white line attack/defense.

## 0.1.11 (Beta, belum dirilis)

- Tema WHITE LINE kini punya 3 jenis gambar: match attack, match defense, dan menu. Gambar menu = Xbox Classic (D-pad utuh dan A B X Y) di menu, submenu, dan pause. Gerigi, START, SELECT tetap white line. CUSTOM tetap memakai gambar pengguna.

## 0.1.10 (Beta, belum dirilis)

- Tema XBOX CLASSIC dihapus. Pilihan tema tinggal WHITE LINE (yang dipakai sekarang) dan CUSTOM; START, BACK, dan gerigi memakai skin white line. Pilihan tersimpan lama "xbox_classic" dibaca sebagai WHITE LINE.
- Menu pause dan semua submenunya (Controller Layout, Options, dst.) kini memakai tampilan menu: D-pad dan A B X Y, bukan kontrol match.
- Edit Layout, halaman D-PAD: mengatur posisi dan ukuran D-pad serta A B X Y yang tampil di menu dan pause.

## 0.1.9 (Beta, belum dirilis)

- Koreksi 0.1.8: skin XBOX CLASSIC dan tombol bawaan (D-pad, A X Y B, START, BACK, logo Xbox) hanya berlaku di luar match: menu, pause, submenu, dll. Saat match, tata letak dan skin match yang lama dipakai lagi (stik kiri, stik SKILL, A B X Y busur, turbo, START, BACK, gerigi; tanpa D-pad).
- Tata letak match tersimpan di HP direset sekali ke bawaan lama yang dipulihkan.

## 0.1.8 (Beta, belum dirilis)

- Skin baru XBOX CLASSIC (dari gambar pengguna) jadi tema bawaan untuk semua tombol sentuh: A, B, X, Y, WHITE, BLACK, BACK, START, D-pad utuh, stik kiri dan kanan, LT, RT, dan logo Xbox sebagai tombol pengaturan (roda gigi). Baris THEME punya pilihan XBOX CLASSIC / WHITE LINE / CUSTOM; tata letak lama yang menyimpan WHITE LINE pindah ke XBOX CLASSIC sekali.
- Bawaan yang tampil hanya D-pad, A X Y B, START dan BACK (di match dan di menu), ditambah logo Xbox. LT, RT, BLACK, WHITE dan kedua stik tersembunyi; Edit Layout menampilkan semuanya (pilih tombol lalu HIDE/SHOW, seret, atau + / -). Tata letak match yang tersimpan sebelum ini diganti satu kali oleh bawaan baru.
- Turbo (LT) di match memakai garis LT yang berubah kuning lalu merah menurut tingkatnya.

## 0.1.7 (Beta, belum dirilis)

- Di luar match tombol sentuh disederhanakan: hanya D-pad dan A B X Y dengan skin white line yang sama dengan tombol match (plus roda gigi pengaturan). START, SELECT, dan tombol besar A Select tidak tampil di luar match.

## 0.1.6 (Beta, belum dirilis)

- Tombol serang/bertahan tidak lagi terbalik: penentu utama kini rumus game sendiri (tim pemegang bola != tabel[slot], 0x17BF10) dengan tabel kontroler 0x45DC20, bukan nomor pemain / 3.

## 0.1.5 (Beta, belum dirilis)

- Tombol serang/bertahan: pemain pengguna kini dibaca dari tabel penetapan kontroler yang dipakai game sendiri (singleton 0x45DC20), bukan daftar kontroler online yang kosong saat offline (penyebab `pemainku=-1`, `manusia=0/0`). Baris log `bola: v5` menambah `sumber=`, `hum=`, `kontroler=`, `sisitabel=`, `game2=`.

## 0.1.4 (Beta, belum dirilis)

- Scoreboard/HUD pertandingan tetap 4:3 saat gambar diregangkan ke layar penuh: pemampatan HUD (HudSqueeze) kini juga menjangkau HUD yang digambar dengan proyeksi ortografis fixed-function (sebelumnya hanya program vertex dan XYZRHW). Bentuk HUD bisa disetel lewat `hud_aspect` di layout.toml (bawaan 1.3333 = 4:3).
- Baris log `hudk:` menampilkan `hud=` (bentuk HUD yang dipakai).

## 0.1.3 (Beta, belum dirilis)

- Tim pengguna dipelajari otomatis dari tombol A (umpan ke rekan), tanpa mengedit layout.toml; `my_team` hanya cadangan sebelum cukup data.

## 0.1.2 (Beta)

- Tombol match berganti otomatis: tim pengguna memegang bola (Pass) = tombol menyerang, lawan memegang bola (Switch) = tombol bertahan. Dibaca dari pemegang bola (nomor 0-2 tim 0, 3-5 tim 1); tim pengguna dianggap tim 0, ubah `my_team = 1` di layout.toml bila terbalik.

## 0.1.1 (Beta)

- 0.1.0 (Beta): proyek awal NBA Street V3, turunan dari basis port FIFA Street 2. Belum dikompilasi dan belum diuji.
- Panel TOUCH CONTROLS: baris CONTROL TYPE dihapus (selalu MODERN); baris pertama diturunkan agar tidak menempel pada tab.
- Tema LIQUID ORANGE dihapus (sisa WHITE LINE dan CUSTOM).
- Menu: D-pad dan A, B, X, Y skin white line tampil di menu depan dan submenu.
- START selalu di samping gerigi (ikon menu Xbox di luar match, bola pause di match); tombol lingkaran SELECT baru di sampingnya.
- Chip versi di panel menampilkan "v0.1.0 (Beta)".
