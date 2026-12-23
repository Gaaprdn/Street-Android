# Catatan bug dan riwayat

## Status
Versi 0.1.51 Beta. Port FIFA Street dari basis NBA Street V3: tahap 0 dikerjakan, tahap 1 dan 2 dikerjakan (APK jadi dari XBE FIFA), tahap 3 (simbol) terkonfirmasi, tahap 4 (boot) selesai (dikonfirmasi pengguna). Tahap 5 (video dan audio) selesai (dikonfirmasi pengguna). Tahap 6 (menu dan kontrol) berikutnya. Riwayat di bawah sebelum 2026-12-19 (0.1.31) adalah riwayat NBA.

## Riwayat
- 2026-12-21 (0.1.51, pengguna: tampilan jelek karena menu berkumpul di tengah; 4 screenshot HP 2400x1080): TERUKUR di screenshot (loading, select team, pick sides, main menu): isi depan menu dan layar loading berada di x 660 sampai 1740 = 1080 px = 0,45 lebar layar, latar mengisi penuh. Hitungan: faktor aplikasi 0,6 (hud 4:3 / bingkai 2,222, baris `hudk:` log 0.1.49) x 0,75 = 0,45 tepat; 0,75 = pemampatan anamorfik 16:9 -> 4:3 oleh game, karena app::Widescreen() sudah melapor layar lebar. Ini kasus (2) yang diantisipasi di catatan 0.1.45. Perubahan: `native/touch.cpp`: `g_hud_aspect` bawaan 16:9 (faktor 0,8, isi menu 1440 px bila game menaruhnya di 75% tengah buffer); kunci `hud_aspect_v` = 2 disimpan; berkas lama tanpa kunci itu dibaca 16:9 sekali, supaya nilai 1.3333 tersimpan tidak menimpa. Sentuhan menu ikut benar karena memakai `HudSqueeze()` yang sama. DUGAAN, BELUM DIUJI: HUD pertandingan juga dimampatkan 0,75 oleh game (di 0.1.46 tanpa pemampatan aplikasi HUD memanjang 40 sampai 2300 px, cocok), jadi 0,8 benar di match; video FMV diukur dari vertex jadi seharusnya ikut. Bila isi menu kini terlalu lebar atau terpotong, nilai yang tepat bisa 1.5 sampai 1.78; kirim screenshot menu dan baris `hudk:`. Diuji: tidak dikompilasi (butuh SDL3/NDK), perubahan hanya satu baris default, satu pembacaan dan satu kunci simpan. Dihapus: tidak ada file.
- 2026-12-21 (0.1.50, musik tidak mau play dan lagu berganti-ganti; hud_diag.log 0.1.49 800 dtk + rekaman layar 22 dtk): TERUKUR di rekaman: di menu Extras, banner lagu (pojok kiri bawah) muncul dengan lagu BERBEDA tiap sekitar 1,5 sampai 2 detik (Fou Ho, Shinjuku Drop, Ya Viene El Sol, Ya Lo Saben, Stand Up Tall, Happy, lalu ulang); rekaman tidak punya suara. TERUKUR di log: `Prime.mus` dibaca terus-menerus 62,6 sampai 203,9 dtk (sekitar 42 sampai 50 KB/s, puncak audio 0,3 sampai 0,4), tetapi lagu mulai lagi dari awal file di 171,7 dan 177,7 dtk dan melompat ke pos 70564608 di 197,8 dtk; SESUDAH 203,9 dtk TIDAK ADA bacaan `.mus` lagi sampai log berakhir (803 dtk), puncak audio 0,00 di 208 sampai 212, 248 sampai 260 dan 356 sampai 803 dtk, sementara game tetap jalan (frame 27292 di 802 dtk) dan video `nbast3.mad`/`nflst2.mad` dibaca di 264 sampai 352 dtk. Tidak ada baris `got` yang kurang dari `len` di 12 bacaan pertama tiap file. Artinya: game menganggap lagu sedang jalan dan menggantinya tiap beberapa detik, padahal tidak membaca data musik. DUGAAN, BELUM DIUJI: aliran DirectSound musik (src/sound/streams.cpp) berhenti menerima atau menyelesaikan paket, atau dibuang (Flush/Discontinuity) tiap kali, sehingga game melompat ke lagu berikutnya. Penyebab belum diketahui; log lama tidak mencatat panggilan aliran. Perubahan: HANYA pencatatan (src/sound/streams.cpp, src/sound/mixer.cpp): baris `ds:` saat aliran dibuat, di-flush, dilepas; tiap 2 dtk `ds: suara= stream= aktif= jeda= paket=`; hitungan `ds_process`, `ds_penuh`, `ds_selesai`, `ds_batal`, `ds_kering`, `ds_flush`, `ds_discont`, `ds_setfreq`. Diuji: mixer.cpp lolos `g++ -fsyntax-only` dengan header simbol kosong; streams.cpp hanya error simbol bawaan build (SYM_/HAS_), tanpa error dari baris baru. BELUM dibuild dan belum dijalankan di HP. Berikutnya: pengguna menjalankan game dengan HUD LOG ON dari menu depan sampai lagu berganti, kirim hud_diag.log (baris `ds:` dan `sum:`); baru sesudah itu perbaikan dipilih. Dihapus: tidak ada file.
- 2026-12-20 (0.1.49, permintaan pengguna: layar awal bertema FIFA Street, ikon salto, dan fitur layar awal dari zip NBA Street V3 termasuk notifikasi): TERUKUR dari kode: layar awal FIFA (`StreetScreen`) sudah punya GITHUB, DONASI, LANJUT dan banner update, tetapi belum punya `NoticeChecker` (pengumuman `notice.json`), banner dengan ikon opsional, daftar perubahan di banner update, dan masih menampilkan plat path SALIN. Perubahan: `NoticeChecker.java` baru, `StreetScreen.java` dan `FifaStreetActivity.java` disamakan dengan versi NBA Street V3 0.2.6 (nama diganti; `wantedBanner`: update didahulukan, pengumuman hanya bila tidak ada update; `bannerChanges`; tanpa `.path(...)` saat game ada). `assets/street/bg_start.jpg` = gambar latar dari pengguna + logo FIFA Street (diambil dari mockup pengguna dengan selisih piksel, UI mockup tidak ikut). Ikon: `ic_launcher_art.png` (gambar salto 336 px di tengah kanvas 432 dengan sisi diburamkan, supaya kepala dan kaki tidak terpotong topeng adaptif), `ic_launcher_fg.png` tidak diubah (transparan tidak dipakai, ikon dari lapisan latar), `mipmap-*/ic_launcher.png`. Teks: `start_title` kapital, `start_text` di values dan values-in. Belum dibuild, belum diuji di HP.
  DUGAAN: `notice.json` masih berisi tautan contoh `https://t.me/GANTI_DENGAN_LINK_KAMU`, ganti dengan tautan Telegram sebenarnya; raw.githubusercontent menyimpan cache sekitar 5 menit. Pengumuman hanya tampil di layar awal, bukan notifikasi Android di luar aplikasi. `app_name` di `strings.xml` diubah dari "StreetV3" menjadi "Street" (permintaan pengguna).
- 2026-12-20 (0.1.48, dari hud_diag 0.1.47 + 5 screenshot): TERUKUR di screenshot: menu depan, pick sides, select team, layar lisensi, logo EA BIG masih melebar (bendera Korea, teks menu, lencana rating); logo EA BIG dengan VIDEO FILL terpotong banyak (atas dan bawah), pengguna minta lebih banyak regang. Dugaan penyebab menu: teks dan ikon menu menulis depth sehingga lolos 'depth write mati' hanya sepertiga draw; kode `hudk:` log 0.1.47 sama dengan 0.1.46. Perbaikan: ext.y=2 di luar match (semua draw 2D di target 4:3). Video: kotak diukur dari vertex (PositionBox, v0 sebagai posisi, DUGAAN: posisi sudah berupa piksel layar), cadangan dari ukuran tekstur; zoom = tinggi kotak ditutup + 8%, sisanya regang. DUGAAN logo 704x480 mengisi seluruh bingkai (dari tingkat pemotongan di screenshot; tidak diukur). Belum dikompilasi, belum diuji di HP. Bila menu masih melebar kirim hud_diag.log (baris hudk: dan film:) dan screenshot.
- 2026-12-20 (0.1.47, VIDEO FILL, permintaan pengguna: video zoom dan regang digabung; menu tanpa bar hitam): TERUKUR dari screenshot 0.1.45: video diperkecil ke tengah (x 660 sampai 1738, y 160 sampai 915 dari 2400x1080), bentuk 1,43 (tekstur 640x448), karena kuad video ikut dimampatkan k=0,6; artinya kuad = 75% lebar dan 70% tinggi bingkai 4:3 (turunan, bukan dibaca dari game). TERUKUR dari hud_diag.log 0.1.46: menu kini punya draw yang lolos (tanpa_depth 118 dari 332), match 2,5 sampai 3 ribu dari 43 ribu; beberapa layar m=0 (39 sampai 43 dtk, 53 sampai 69 dtk) tetap tanpa_depth=0 karena semua draw menulis depth. Perubahan: options.h `video_fill`, aspect.h `VideoFill()`, menu.cpp baris VIDEO FILL, translations.cpp, game_info.cpp (simpan), vulkan.cpp (deteksi YUY2/UYVY >= 320 lebar, ext.z/.w, shader x dan y). Menu depan tidak diberi bar hitam (tetap pemampatan HUD). DUGAAN, belum diuji: (a) draw video memang lewat HudSqueeze (screenshot 0.1.45 menunjukkan ia terpampat); (b) video lain punya ukuran kuad sama; (c) tekstur video YUY2 saja yang dipakai (UYVY ikut dikenali). Belum dikompilasi (tanpa SDL3/Vulkan/NDK; translations.cpp lolos -fsyntax-only, kurung vulkan.cpp seimbang).
- 2026-12-20 (0.1.46, tahap 7c, dari hud_diag.log 0.1.45 + 6 screenshot): TERUKUR: (1) log 68 dtk, match mulai 30,87 dtk (`ingame.big`), `k=0.600 aspek=2.222 hud=1.333` benar, `di4:3` hampir = `draw` (game menggambar ke target 640x480), tetapi `xrhw=0` dan `tanpa_depth=0` di SEMUA baris (menu dan match). (2) Screenshot match: papan skor, bendera, bar COMBO memanjang dari tepi ke tepi layar (x 40 sampai 2300 dari 2400), jadi HUD belum dimampatkan; kamera 3D sudah benar (pemain tidak melebar, 7b OK). Menu: isi tidak 1440 px di tengah, jadi juga belum dimampatkan. Perbaikan: syarat ext.y tidak lagi menuntut depth test mati (hanya depth write mati). DUGAAN, belum diuji: HUD memakai w=1 ortografis. Dugaan lama soal bar nama tim kosong DICABUT: tidak terbukti FIFA Street menampilkan nama tim di HUD match (pengguna mempertanyakan, bukti tidak ada). Overlay kecil di kanan layar (video call/PiP) bukan bagian game. Belum dikompilasi (tanpa SDL3/Vulkan/NDK), belum diuji di HP.
- 2026-12-20 (0.1.45, tahap 7c): pengguna minta semua widescreen dibereskan, termasuk HUD dan menu (kalimat terpotong di kata "dengan"). TERUKUR di kode: mekanisme pemampatan 2D (`HudSqueeze`, `HudSqueezeClip`, `DrawConstants::ext`) sudah ada tetapi `HudSqueezeFactor()` mengembalikan 1 selama `MatchRenderTweaks()` false; main.cpp sudah melaporkan widescreen ke game (`app::Widescreen()` = bingkai >= 1.5). Perubahan: `native/vulkan.cpp` (`HudSqueezeFactor` = `touch::HudSqueeze()`, log `hudk:` saat faktor < 1), `native/touch.cpp` (`touch::HudSqueeze()`, koreksi x di `FePointer`), `native/host.h`, `version.h`, `CHANGELOG.md`.
  Diuji: `camera_widen.cpp` lolos `-fsyntax-only` (sesi 0.1.44); `touch.cpp` dan `vulkan.cpp` TIDAK dikompilasi (butuh SDL3/Vulkan/NDK), perubahannya kecil. BELUM: dilihat di HP. DUGAAN yang menentukan: (1) 2D FIFA digambar lewat XYZRHW atau program vertex dengan w=0 atau ortografis tanpa depth; bila tidak, HUD tetap meregang; kirim baris `hudk:` (draw/di4:3/xrhw/tanpa_depth) untuk memeriksa. (2) Game tidak memampatkan 2D sendiri di mode widescreen; bila ya, HUD terlalu sempit, naikkan `hud_aspect` (mis. 1.78). (3) Penanda dalam dunia yang digambar XYZRHW (bila ada) ikut bergeser. Dihapus: tidak ada file.
- 2026-12-20 (0.1.44, tahap 7b): pengguna mengunggah default.xbe FIFA (SHA-1 739a2fdb... cocok) dan minta sekalian fix widescreen. TERUKUR lewat `tools/xbe_tool.py`: float 4/3 hanya ada di 0x289CCC (.rdata, tepat di sebelah 16/9 di 0x289CC8) dan hanya dirujuk 0xD7409 di fungsi 0xD73F0 (`if [[0x2ECDF8]+0x2DAC] atau [+0x2DAD]: fld [0x289CC8] else fld [0x289CCC]`); pemanggilnya 0x10FA34 (simpan ke kamera [esi+0xC4]), 0x128A20 (thunk jmp), 0x132E13 (fdiv dalam proyeksi). Perubahan: `src/game/camera_widen.cpp` menulis `Aspect()` ke kedua float tiap present; `version.h`, `CHANGELOG.md`, `ROADMAP.md`.
  Diuji: `g++ -fsyntax-only` camera_widen.cpp lolos. BELUM: tidak dibuild dan tidak dilihat di HP. DUGAAN: nilai konstanta ditulis setelah kamera dibuat tidak berpengaruh, tetapi kamera pertandingan dibuat saat loading, jauh setelah present pertama. Konstanta 4:3 lain TIDAK disentuh: imm32 di 0x2D724 (fov 45, aspek 4/3 ke fungsi 0x1978E0) dan global lazy 0x2ED3E0 (diisi 0x131380); fungsi 0xD73C0 (mengembalikan 0x278898 atau 0x28AE6C) bukan aspek kamera yang diperiksa. HUD tidak dipampatkan (7c). Dihapus: tidak ada file.
- 2026-12-20 (0.1.43, tahap 6c sebagian): pengguna mengirim skin FIFA (serang dan bertahan, 1344x756) dan screenshot match FIFA Street 2 hanya sebagai CONTOH peletakan; minta keempat tombol di kanan. Pemetaan dari pengguna (bukan tebakan): serang B Shooting, A Passing, X Crossing, Y Show Off; bertahan B Intercept, A Switch, X Tackle, Y Show Off.
  Perubahan: `tools/fifa_art.py` (baru), `tools/ref/fifa_skin_*.jpg` (baru), `tools/nba_art.py` (hanya turbo dan cincin), 16 PNG di `app/src/main/assets/touch/` (`m_`, `d_`, `wl_`, `wld_` + a b x y), `native/touch.cpp` (Y punya tempat sendiri di kMatch, Y/B selalu tampil, Y bisa digeser di editor, migrasi `match_version` 16), `src/common/version.h`, `CHANGELOG.md`, `ROADMAP.md`.
  Diuji: gambar tombol dilihat satu per satu (8 gambar, huruf dan warna lencana benar); `touch.cpp` TIDAK dikompilasi (butuh SDL3/imgui/NDK), perubahannya hanya hapus dua kondisi, satu `return`, satu angka tempat, dan blok migrasi. BELUM: tampilan di HP belum dilihat. DUGAAN: tempat Y (0.8420, 0.4700) tidak menimpa HUD; jarak ke X dan B dihitung cukup, bukan dilihat di layar.
  Belum: (1) skin bertahan hanya tampil bila MATCH BUTTONS = DEFENSE; `g_defending` belum diisi (tahap 8). (2) Turbo (`lt`) masih skin NBA dan gestur geser; keputusan sprint FIFA di 6d. (3) Tulisan lain di aplikasi yang masih basket belum dicek. Dihapus: tidak ada file.
- 2026-12-20 (0.1.42, tahap 7a versi file): pengguna melapor di lapangan masih tampil tombol menu: benar, `InMatch()` stub false sejak tahap 1. TERUKUR dari hud_diag_1.log (0.1.38, 2755 baris): pertandingan mulai = `frontend\ingame.big` dibuka di 38.28 dtk (lalu `stadium\dyckman.big`, `models.big`, `aptanims\ig.viv`); kembali ke menu di 150.7 dtk = `FE_SFX.ABK`, `preloadz.big`, `feman.big`, `feart.big` dibaca ulang (preloadz.big tidak dibaca antara 9.86 dan 150.74). Baris `open` di log hanya mencatat sekali per nama (hudlog::Once), jadi pembukaan ulang tidak terlihat; DUGAAN: NtCreateFile dipanggil tiap kali sehingga NoteFileOpen melihatnya (pola baca pos=0/16/64 sama dengan pemuatan awal).
  Perubahan: `src/game/match_state.cpp` (penanda file), `src/common/options.h` + `native/vulkan.cpp` (6 titik trik render NBA pindah ke `MatchRenderTweaks()` = false; 5 titik hanya-log tetap `InMatch()`).
  Diuji: `g++ -fsyntax-only` match_state.cpp lolos; vulkan.cpp tidak dikompilasi (butuh NDK/Vulkan), perubahannya hanya ganti nama fungsi di 6 baris. RISIKO: bila pembukaan ulang file tidak terlihat NoteFileOpen, InMatch() tetap true setelah keluar pertandingan (cek: ikon match tampil di menu depan). Belum: label tombol match masih basket (6c butuh pemetaan tombol FIFA dari pengguna). Dihapus: tidak ada file.
- 2026-12-20 (0.1.41, tahap 5): pengguna melapor (lisan, tanpa log) video dan audio normal semua. Tahap 5 dicentang; tidak ada log baru, jadi tidak terukur. Dihapus: tidak ada file.
- 2026-12-20 (0.1.40, tahap 4): pengguna melapor (lisan, tanpa log) sudah masuk lapangan 3D dan bertahan lebih dari 60 detik tanpa crash. Tahap 4 dicentang. Tidak diperiksa lewat log (permintaan pengguna), jadi fps dan kesehatan BeginPush/EndPush/SetPalette di adegan 3D belum terukur. Dihapus: tidak ada file.
- 2026-12-20 (0.1.39, tahap 3 dikonfirmasi + tahap 4a): TERUKUR dari log-dan-simbol.zip: `check_symbols.py` pada game.toml hasil build = WAJIB KOSONG tidak ada (259 simbol, 115 bernilai 0); 10 alamat tahap 3 terbaca, Play 0x266D94 dan Stop 0x266DB8 cocok dengan pasangan .XTLID (membenarkan pembacaan tabel). TERUKUR dari hud_diag.log (0.1.38, 2213 baris, 145 dtk): game boot, memuat save dan database, memutar video intro dan audio, pad terbaca; tidak ada crash/error di log. Folder data disc = `DATA` (bukan `NFS`): `HasGameData` diganti (native/game_files.cpp), teks game_info.cpp dan CLAUDE.md ikut.
  114 baris `MISSING` untuk berkas opsional (tops/star/bott/*.axt/*.fel/usa.txt): DUGAAN berkas pengganti yang tidak ada di disc. Belum: adegan 3D pertandingan (m=0 terus; InMatch stub), crash_*.txt tidak ada. Dihapus: tidak ada file. Belum dikompilasi: perubahan 0.1.39 hanya string/kondisi sederhana.
- 2026-12-20 (0.1.38, tahap 3): TERUKUR di default.xbe FIFA (SHA-1 739a2fdb... cocok, XDK 5849, D3D_pDevice 0x261238) lewat `tools/xbe_tool.py` dan pencarian pola byte. Alamat (semua dicek isi fungsi dan pemanggilnya):
  BeginPush 0x251B80, EndPush 0x251BA0, SetPalette 0x2539B0, BeginVisibilityTest 0x253B00, EndVisibilityTest 0x253BA0, GetVisibilityTestResult 0x252C30,
  IsBusy 0x253AD0, D3D_FvfShader 0x2638D0, IDirectSoundBuffer_SetEG 0x266D40, IDirectSoundBuffer_Pause 0x266DF4. Rincian bukti di ROADMAP.md tahap 3.
  Catatan: 0x253C00 BUKAN GetVisibilityTestResult (menulis method 0x41710); yang benar 0x252C30 (dipanggil pembungkus 0x199BB0 setelah pembungkus Begin 0x199B70 dan End 0x199B90).
  Stream DSOUND (DirectSoundCreateStream, CDirectSoundStream_Process/Release/GetStatus/Flush): TIDAK di-link FIFA (id 0xB0004 tidak ada di .XTLID, tidak ada vtable stream), jadi masuk DIKETAHUI_ABSEN di `tools/check_symbols.py`.
  Perubahan: `tools/ensure_symbols.py` (OVERRIDES terisi, nilai dicetak hex), `tools/check_symbols.py`, `ROADMAP.md`, `CHANGELOG.md`, `src/common/version.h`.
  Diuji: kedua skrip lolos sintaks; `ensure_symbols.py` pada game.toml tiruan mengganti nilai 0 dan menambah nama hilang dengan alamat benar. DUGAAN/BELUM: `game.toml` hasil build nyata belum diperiksa (butuh `build.bat`/workflow); nilai SetEG/Pause hanya dicocokkan dengan pola thunk dan id XTLID dari XDK 5849 yang sama, bukan dengan hash signature; ukuran argumen BeginPush (host memberi ScratchPush(a[0]*4)) tetap perlu diamati saat tahap 4. Bila `check_symbols.py` masih melaporkan WAJIB KOSONG untuk DirectSoundCreate dll., kirim game.toml supaya ditinjau (mungkin juga tidak di-link).
  Dihapus: tidak ada file.
- 2026-12-20 (0.1.37, tahap 2): TERUKUR dari log workflow: run pertama gagal di cek secret keystore (4 secret kosong, bukan kode); run kedua `BUILD SUCCESSFUL` (6m15s), APK jadi. XBE FIFA: title 45410072, entry 0x15BA1E, XDK 5849 semua library, 14575 fungsi, 312 jump table; tidak diimplementasikan: bound, das, into, outsd (masing-masing 1-2 instruksi). `game.toml`: 259 simbol, 125 bernilai 0 (kebanyakan jaringan/Bink/DSOUND opsional). Alamat D3D FIFA di 0x25xxxx (NBA 0x35xxxx), jadi tidak ada offset tetap yang bisa dipakai; `D3D_pDevice` = 0x261238 terukur. WAJIB KOSONG (13): BeginPush, EndPush, SetPalette, BeginVisibilityTest, EndVisibilityTest, GetVisibilityTestResult, IDirectSoundBuffer_SetEG, IDirectSoundBuffer_Pause, DirectSoundCreateStream, CDirectSoundStream_Process/Release/GetStatus/Flush. DUGAAN: daftar WAJIB dan DIKETAHUI_ABSEN di `tools/check_symbols.py` diturunkan dari NBA; perlu ditinjau di tahap 3 (stream DSOUND mungkin memang tidak di-link FIFA). Belum: APK belum dipasang/diuji di HP.
- 2026-12-20 (0.1.36, tahap 1): TERUKUR: `g++ -fsyntax-only` lolos untuk `possession_log.cpp`, `match_state.cpp`, `text_patch.cpp`, `camera_widen.cpp`; `ensure_symbols.py` dengan OVERRIDES kosong jalan (menambah nama hilang bernilai 0); grep literal alamat 0x1xxxxx-0x6xxxxx di `src/`, `native/`, `sdk/runtime/cpu` di luar komentar tinggal konstanta umum (0x382010 mixer, 0x400000 flag layar). Semua fungsi yang dipakai pemanggil dipertahankan (daftar sama dengan sebelumnya, kecuali `NbaProjAspect` yang dihapus). Perilaku sementara: InMatch/MatchPaused/GamebreakerReady selalu false, serang/bertahan tetap serang. BELUM: touch.cpp/input.cpp/menu.cpp tidak dikompilasi (butuh SDL3), APK belum dibuat. DUGAAN: tahap 2 butuh `build.yml` baru dipasang di `.github/workflows/` (salinan di root zip); repo yang diunggah masih memeriksa SHA-1 NBA. Dihapus: tidak ada file. Street.zip sebelumnya (0.1.31-0.1.35) tampaknya belum dipasang di repo yang diunggah (ROADMAP/build.yml di sana masih NBA), jadi isinya digabung ke zip ini.
- 2026-12-19 (0.1.30): judul layar awal "NBA Street V3 (USA)", deskripsi tinggal Unofficial Recomp by PRDN Studios; build.yml (.github diubah ATAS PERMINTAAN pengguna) ditambah langkah rilis otomatis ke PrdnID/NSV3-Android. Belum dijalankan. Catatan: ekstrak.yml melewati .github/ di zip, jadi build.yml harus dipasang manual (commit langsung). Perlu secret RELEASE_TOKEN bila repo sumber bukan NSV3-Android.
- 2026-12-19 (0.1.29): LANJUT dibesarkan, deskripsi layar awal + path game, repo update PrdnID/NSV3-Android. Belum dibuild/diuji di HP; DUGAAN: region "(USA)" ditulis tetap (belum dibaca dari XBE). Tidak ada file dihapus.
- 2026-12-17 (tahap 0): basis dari FIFA Street 2; ganti nama ke NbaStreetV3; kosongkan hook dan override;
  repo cek pembaruan dikosongkan; XBE terenkripsi FIFA dan dokumen lama dibuang.

- 2026-12-17 (tahap 1): 12 file src/game diganti fungsi kosong; tambalan 0x000AB3B4 di dispatch.cpp dibuang;
  DumpGuest (touch.cpp, F9) tidak lagi membaca rentang image FIFA. d3d8.cpp: tidak ditemukan alamat FIFA literal.
  Terukur: src/game dan dispatch.cpp terkompilasi (g++ x86-64, image_symbols.h kosong); 106 simbol sama dengan
  sebelumnya. Belum: touch.cpp tidak dikompilasi (butuh SDL3), APK belum dibuat.

- 2026-12-17 (tahap 2a): workflow baru (hanya manual, tanpa rilis); build.bat tidak lagi menyembunyikan error,
  output rekompilasi ke recomp.log. Terukur: YAML terbaca; nama JNI cocok dengan package. Belum: workflow dan
  build.bat belum pernah dijalankan.

- 2026-12-17 (tahap 2b): ci/default.xbe.enc dibuat. Terukur: hasil dekripsi SHA-1 d7676ac8... (cocok). Kunci hanya
  diberikan ke pengguna (secret XBE_KEY), tidak disimpan di repo.

- 2026-12-17: zip diganti nama jadi StreetV3.zip; default.xbe.enc dan keystore di luar zip. Workflow mengekstrak zip\n  dan jalan otomatis saat zip diunggah. Belum pernah dijalankan.

- 2026-12-18 (0.1.1 Beta): panel TOUCH CONTROLS tanpa CONTROL TYPE, baris pertama diturunkan, tema LIQUID ORANGE dihapus; menu depan
  memakai D-pad + ABXY skin white line; START selalu di samping gerigi (ikon Xbox di luar match), SELECT lingkaran baru.
  Aturan 8-10 ditambah di ATURAN_AI.md.

- 2026-12-18 (0.1.2 Beta): hud_diag.log (0.1.1) terukur: pemegang bola terbaca (0-5, tim 0/1) tetapi pemainku=-1 dan manusia=0/0
  (daftar kontroler di list+0xDA0 tidak terbaca), jadi pegang=-1 terus dan tombol menyerang/bertahan tidak pernah berganti.
  Perbaikan: tim pengguna cadangan = my_team (layout.toml, bawaan 0). DUGAAN: pengguna ada di tim 0; kalau terbalik set my_team = 1.
  Belum diuji di HP. Langkah berikutnya: cari alamat daftar kontroler (offset 0x21C / 0x290) di XBE NBA agar tim pengguna terbaca.

- 2026-12-18 (0.1.3 Beta): tim pengguna dipelajari otomatis (possession_log.cpp: LearnTick, NotePadA): A ditekan lalu pemegang bola berganti
  ke rekan satu tim dalam 0,8 dtk = satu suara; >= 3 suara dan unggul 2 = tim pengguna. Log baris bola: kolom suara=t0/t1 dan timku_dipakai.
  DUGAAN, belum diuji di HP. Sebelum cukup suara dipakai my_team (bawaan 0).

- 2026-12-18 (0.1.4 Beta, scoreboard masih lebar, permintaan pengguna): pengguna melapor scoreboard belum berubah. Semua perubahan 0.1.1-0.1.3
  (StreetV3.zip) digabung dengan repo yang memuat HUD squeeze; native/vulkan.cpp diubah di atas repo itu.
  Terukur (default.xbe SHA-1 d7676ac8...): game mengisi struktur mode layarnya 640x480 (0x21B158: [+0x40]=0x280, [+0x44]=0x1E0), jadi
  uji target 4:3 di HudSqueeze benar. Terukur: 0x212183 dipanggil di 0xDC2FA, 0x12EF06, 0x13B524, 0x1DDC2F, 0x21A6A3 dan hasilnya dites bit 0;
  string "widescreen" 0x3CC4B4 dipakai 0x12EF1F. DUGAAN (belum dibuktikan): 0x212183 = pembaca bendera video (bit 0 = widescreen);
  0x122320 memanggil virtual [+0x40] tiap objek di daftar dengan argumen (3, bendera, 0), mungkin mengabari tiap paket FNG;
  isi skrip FNG tidak bisa dibaca dari XBE. Game memakai FVF XYZRHW di beberapa tempat
  (0x211028 FVF 0x144, 0x4E55A, 0x15EC3F, ...), jalur mana yang menggambar scoreboard BELUM terukur.
  Terukur dari kode: HudSqueeze hanya menyentuh program vertex (w == 0, atau w == 1 tanpa depth) dan XYZRHW; HUD fixed-function ortografis
  (tanpa XYZRHW) tidak pernah dipampatkan. Perubahan: HudSqueezeClip (native/vulkan.cpp) memampatkan x klip untuk jalur itu
  (tanpa depth, w = 1, target 4:3, bukan di tepi); kHudSqueezeSalt dinaikkan agar cache shader lama dibuang. Baru: `hud_aspect` di
  layout.toml (native/touch.cpp, touch::HudAspect; bawaan 1.3333, batas 1.0-2.5): faktor = hud_aspect / aspek bingkai. Baris `hudk:` memuat hud=.
  DUGAAN, belum dikompilasi (tanpa NDK/Vulkan/glslang) dan belum diuji di HP: apakah scoreboard NBA memakai salah satu jalur itu.
  Bila masih lebar: kirim hud_diag.log (baris `hudk:` saat bertanding: k harus < 1, tanpa_depth > 0; k = 1.000 berarti InMatch() atau aspek
  yang salah). Bila HUD justru terlalu sempit (game sudah menyesuaikan HUD untuk widescreen 16:9 lewat skrip FNG), naikkan hud_aspect
  di layout.toml (coba 1.7778).

- 2026-12-18 (0.1.4, build GitHub gagal, dari log pengguna): `possession_log.cpp:240: use of undeclared identifier 'InMatch'`. Penyebab terukur:
  NotePadA (0.1.3, belum pernah dikompilasi) memanggil InMatch() di namespace game, tetapi file itu tidak meng-include common/options.h.
  Perbaikan: deklarasi `bool InMatch();` di namespace game dalam possession_log.cpp. Terukur: g++ -std=c++20 -fsyntax-only src/game/possession_log.cpp
  lolos. Log hanya memuat error itu; build berhenti di sana, jadi file yang dikompilasi sesudahnya belum tentu bersih. Nomor versi tetap 0.1.4
  (build 0.1.4 pertama tidak menghasilkan APK).

## Perlu diingat untuk tahap berikutnya
- Tahap 4: native/game_files.cpp mencari folder `NFS` di samping default.xbe (warisan basis). Ganti dengan folder
  data asli disc NBA Street V3, kalau tidak game hasil ekstrak tidak terdeteksi.
- Kontrol sentuh: deteksi adegan/pertandingan mati, jadi yang tampil tata letak pad biasa.
- WidenAspect kosong: di layar lebar gambar bisa melebar (tahap 7).

## Terukur
- XBE: title 0x45410058, XDK 5849 (sama dengan FIFA Street 2), D3D8 bukan LTCG, SHA-1 d7676ac8...

## Belum diverifikasi
- Dialog, ikon, gambar tombol, terjemahan, `GameImporter`, dan `UpdateChecker` masih warisan FIFA.

- 2026-12-17 (perbaikan dari hud_diag.log): log menunjukkan m=0 sepanjang 73 detik padahal draw naik ke 30-57 ribu/frame.
  Penyebab terukur: InMatch() stub selalu false (src/game/match_state.cpp). Akibatnya input.cpp:557 memakai pemetaan menu
  saat bermain, kontrol sentuh tidak masuk tampilan pertandingan, overlay FPS mati.
  Perbaikan (DUGAAN, belum dikompilasi penuh/diuji di HP): InMatch() true saat D:\sfx\Enviro.ast dibuka, false saat
  D:\fe\ldscreen.viv dibuka. Hanya match_state.cpp dikompilasi (g++ -fsyntax-only). Kalau m= di log baru tidak cocok
  dengan layar, ganti dua nama file itu.
  Font/teks tidak muncul: Lock2DSurface dengan D3DLOCK_NOOVERWRITE tidak memanggil MarkDirty (hanya BlockOnResource yang
  memanggil), jadi strip teks P8 yang ditulis CPU tidak diunggah ulang tepat waktu. Sekarang MarkDirty dipanggil di sana
  (src/d3d/d3d8.cpp). DUGAAN, belum diuji. Penyebab lain yang belum dicek: tes alpha/blend teks, palet P8.
  Belum diperbaiki: hook HUD dan fe_probe masih stub kosong (butuh alamat XBE NBA, tahap 7); MatchPaused() selalu false.

- 2026-12-17 (tahap 3, simbol): game.toml yang dikirim hanya placeholder (tanpa [symbols]) dan xbe_symbols tidak bisa
  dibangun di sandbox (tanpa Zydis/toml++/jaringan), jadi daftar [symbols] hasil build BELUM diperiksa.
  Terukur (default.xbe SHA-1 d7676ac8... cocok), dicari dengan disassembly (tools/xbe_tool.py):
  - D3D_pDevice = 0x362518.
  - D3DDevice_SetPalette 0x353A60: menyimpan palet ke [pDevice + stage*4 + 0xF98] (cocok dengan layout CDevice_Palettes).
  - D3DDevice_EndPush 0x356ED0: `mov eax,[esp+4]; mov ecx,[pDevice]; mov [ecx],eax; ret 4`.
  - D3DDevice_BeginPush 0x356EB0: `mov ecx,[pDevice]; push 0; call 0x35D780` (flush state), Count+1, `jmp 0x357380`
    (cadangkan dword, MakeSpace 0x357230 bila penuh, kembalikan [pDevice+0]); ret 4. Dipanggil dari kode game (xref 0x21BC51,
    0x22616C, 0x22633D, 0x22644C).
  - Visibility test: SALAH, lihat koreksi di bawah. (Dulu dicatat tidak ada di image; pencarian saya memakai header 0x417C8
    padahal header aslinya 0x817C8.)
  Perubahan: tools/ensure_symbols.py (dua override baru), tools/check_symbols.py (baru), ROADMAP.md.
  DUGAAN, belum diuji di HP: dengan BeginPush/EndPush aktif, HLE `D3DDevice_BeginPush/EndPush` (src/d3d/d3d8.cpp) mulai
  berjalan; sebelumnya primitif inline dari EndPush tidak digambar. Host memberi ScratchPush(a[0]*4), sedangkan aslinya
  mencadangkan Count+1 dword; bila ada tulisan melewati batas, ubah ke (a[0]+1)*4.
  Belum dicek: simbol DSOUND dan sisanya dari xbe_symbols (butuh game.toml hasil build).

- 2026-12-17 (tahap 3c, DSOUND): dicari lewat disassembly default.xbe (tabel .XTLID, vtable stream, thunk this-adjust).
  Terukur:
  - IDirectSoundBuffer_SetEG 0x366049 (id 0xB0067, pemanggil 0x2CC99F) dan IDirectSoundBuffer_Pause 0x3660FD (id 0xB0057,
    pemanggil 0x2CD7E0 dan 0x2CD83D): thunk 0x1C byte, this -= 0x1C, lalu call 0x365E4A / 0x365631. Cocok dengan override
    di tools/ensure_symbols.py.
  - Tidak di-link game: IDirectSoundBuffer_Lock (0xB0056), IDirectSoundBuffer_Unlock (0xB007F),
    IDirectSoundBuffer_SetVolume (0xB007C), IDirectSoundStream_SetEG (0xB008C), CDirectSoundStream_SetVolume dan
    CDirectSoundStream_Pause. Tidak ada id-nya di .XTLID. Dari 263 entri .XTLID, 70 terpetakan ke nama signatures.toml.
  - Vtable stream mulai 0x3ED7A8, 8 slot: AddRef 0x36583C, Release 0x365883, GetInfo 0x3658D1, GetStatus 0x3659D0,
    Process 0x365A21, Discontinuity 0x365938, Flush 0x365985, destruktor 0x36729A. Tanpa slot Pause/SetVolume.
  - Wrapper 0x52 byte hanya 0x365F34, 0x365F86, 0x3665C0 (callee 0x23, 0x1D, 0x1D); CDirectSoundStream_SetVolume
    butuh callee 0x1C (dengan callee 0x98 di bawahnya), tidak ada.
  Perubahan: tools/check_symbols.py (Lock, Unlock, SetVolume, CDirectSoundStream_SetVolume dan _Pause pindah dari WAJIB
  ke DIKETAHUI_ABSEN), ROADMAP.md 3c, CATATAN_BUG.md.
  Batasan / belum diverifikasi: pembagian fungsi memakai linear-sweep, ukuran bisa meleset 1-2 byte (0x1D vs 0x1C),
  jadi cocokkan juga lewat hash signature. Nama di balik stub 0xB0090, 0xB0095, 0xB0096 belum dipetakan. Skrip belum
  dijalankan terhadap game.toml hasil build.

- 2026-12-17 (KOREKSI tahap 3, dari game.toml hasil build + xref di default.xbe):
  Terukur:
  - Visibility test ADA di image. D3DDevice_BeginVisibilityTest 0x353BB0 (menulis header 0x817C8, dua dword bernilai 1),
    EndVisibilityTest 0x353C50, GetVisibilityTestResult 0x352CE0. Dipanggil game di 0x21A179, 0x21A19E, 0x21A1CE.
    Catatan 3b sebelumnya salah: saya mencari header 0x417C8 (count 1), yang benar 0x817C8 (count 2).
  - Build run 50101076053: BUILD SUCCESSFUL, game.toml berisi nilai tak nol untuk ketiganya, dan check_symbols.py pada
    game.toml itu: WAJIB KOSONG tidak ada (259 simbol terbaca, 67 bernilai 0).
  - Lima fungsi DSOUND yang dipindah ke DIKETAHUI_ABSEN memang 0 di game.toml, termasuk CDirectSoundStream_Pause/SetVolume
    dan IDirectSoundStream_SetEG.
  Masalah: game.toml hasil build berisi D3DDevice_BeginPush = 0x357380, sedangkan override di repo ini 0x356EB0 dan
  keempat pemanggil game (0x21BC51, 0x22616C, 0x22633D, 0x22644C) memanggil 0x356EB0. 0x357380 hanya tujuan jmp dari
  0x356EC6 (pembantu cadangan dword), tanpa flush state. Berarti tools/ensure_symbols.py di repo berbeda dari yang saya
  kirim. Perbaikan: ubah ke 0x356EB0 di tools/ensure_symbols.py. Dampak nilai 0x357380 terhadap HLE BeginPush: DUGAAN,
  belum diuji.
  Belum diverifikasi: host stub visibility test kini aktif (sebelumnya 0 = nonaktif), perilakunya belum diuji di HP.
  Perubahan: tools/check_symbols.py (visibility masuk WAJIB, DIKETAHUI_ABSEN hanya DSOUND), CATATAN_BUG.md, ROADMAP.md.

- 2026-12-17 (3c-2): override D3DDevice_BeginPush di tools/ensure_symbols.py diubah 0x357380 -> 0x356EB0.
  Terukur (xref default.xbe): 0x356EB0 dipanggil 4 kali oleh game; 0x357380 dipakai internal D3D (6 call, 1 jmp).
  Belum diverifikasi: build ulang dan uji di HP.

- 2026-12-18 (tahap 5, diagnosis audio): native/audio.cpp menulis `audio: puncak game=.. keluar=..` ke hud_diag.log tiap
  2 detik (perlu HUD LOG aktif). game = campuran dari game sebelum musik aplikasi; keluar = yang diserahkan ke SDL.
  0.000 terus = mixer sunyi; > 0 tapi tidak terdengar = masalah di keluaran/volume HP. Belum dikompilasi, belum diuji di HP.
  Tahap 5 belum dicentang.

- 2026-12-18 (tahap 5 selesai): konfirmasi pengguna: suara sudah keluar dan video aman. ROADMAP.md tahap 5 dicentang.

- 2026-12-18 (tahap 6a, gamepad): pemetaan default warisan FIFA (L1/R1 = LT/RT, L2/R2 = White/Black) diganti mengikuti
  pad Xbox: L2/R2 = LT/RT, L1/R1 = White/Black. Turbo di Xbox ada di trigger (ulasan GameRevolution, bukan diukur di XBE).
  native/input.cpp: Read, LooseKey, MergeLoose, OutputCode, label halaman CONTROLLER, binding trigger tersimpan
  (id lama tetap dipakai). Tambah log `pad:` ke hud_diag.log (perlu HUD LOG aktif).
  Terukur: native/input.cpp lolos g++ -fsyntax-only (header SDL tiruan, bukan SDL asli). Belum diverifikasi: build APK dan uji di HP.

- 2026-12-18 (tahap 6a selesai): pengguna mengonfirmasi gamepad normal dan baik di HP. ROADMAP.md 6a dicentang.
  File terbaru tadinya berada di subfolder StreetV3/; disalin ke root (native/input.cpp, native/audio.cpp).
  Subfolder StreetV3/ boleh dihapus setelah zip ini ditimpakan.
- 2026-12-18 (tahap 6b, analisis hud_diag.log, belum ada kode): pembacaan D:\fe\ovl.viv pos=8889088 muncul sekitar
  50 ms setelah Start di 184.64, 197.97, 221.24 s. DUGAAN itu membuka menu jeda, tetapi tidak muncul pada Start
  lain, jadi tidak cukup andal untuk MatchPaused(). Perlu default.xbe untuk mencari alamat status jeda.

- 2026-12-18 (tahap 6b, analisis statis default.xbe SHA-1 d7676ac8..., belum ada kode):
  Kandidat status jeda: g = u32[0x46701C]; m = u32[g+8]; P = m+0x168; dijeda = u8[P+1] != 0.
  Bila g atau m nol, anggap tidak dijeda.
  Terbaca dari disassembly:
  - 0x12CB5C mengirim u8[P+1] ke menu sebagai "isLocallyPaused".
  - 0x183830 (fungsi 0x1837E0) menulis 1 ke P+1 dan indeks pemain ke P+0xC.
  - P+1 dinolkan di 0x180E6A, 0x180EA6, 0x1815C8, 0x181635, 0x18168E, 0x18378B.
  - 0xFB9C1 membaca u8[m+0x169] (= P+1).
  - u32[0x46701C] diisi di 0x18D8FD dan dinolkan di 0x18D972; u32[g+8] dinolkan di 0x18D94F.
  Belum diverifikasi: nilai saat berjalan di HP, jeda offline lewat 0x1837E0, perilaku saat hitung mundur lanjut.
  Dibutuhkan untuk kode: src/game/possession_log.cpp (tempat MatchPaused) dan cara host membaca memori game.

- 2026-12-18 (tahap 6b, kode): MatchPaused() di src/game/possession_log.cpp membaca u8[[[0x46701C]+8]+0x169]; log
  `jeda: 0/1` ke hud_diag.log tiap berubah. native/input.cpp dan native/audio.cpp disertakan lagi karena versi root repo
  masih lama (yang terbaru ada di subfolder StreetV3/, boleh dihapus).
  Terukur: possession_log.cpp lolos g++ -fsyntax-only. Belum diverifikasi: build APK dan uji di HP.

- 2026-12-18 (tahap 6b, hasil hud_diag.log): pertandingan, Start ditekan berulang (70.6-90.1 s). Terukur: tidak ada satu pun
  baris `jeda:`, dan `menu=0` juga pada baris pad saat Start dilepas. ovl.viv pos=8889088 terbaca ~50 ms setelah sebagian
  Start (DUGAAN: menu jeda terbuka). Belum diketahui apakah APK yang diuji sudah memuat kode 6b.
  Dicek ulang di default.xbe: penulis u8[P+1]=1 (0x1837E0) dipanggil dengan P sebagai this; P = m+0x168.
  Perubahan: src/game/possession_log.cpp menulis `jeda: v2 paused= owner= g= m=` (baris pertama dan tiap perubahan).
  Belum diverifikasi: build APK dan uji di HP. 6b belum dicentang.

- 2026-12-18 (tahap 6c, kontrol sentuh NBA): gambar sepak bola diganti (tools/nba_art.py): A PASS/SWITCH, B SHOOT/BLOCK,
  X TRICK/STEAL, Y PICK/REBOUND, lencana stik kanan TRICK, pil TURBO LT/RT. native/touch.cpp: LT/RT tampil di pertandingan;
  gestur geser Y (kombo FIFA) dan turbo otomatis stik kiri dimatikan. menu.cpp: overlay "FIFA STREET" jadi "NBA STREET".
  Sumber pemetaan tombol: panduan PS2/GameCube di web dipadankan ke pad Xbox (DUGAAN, bukan diukur di XBE).
  Belum dikompilasi (header SDL tidak ada), belum diuji di HP.
- 2026-12-18 (tahap 6b, dugaan): P+1 kemungkinan hanya jeda online (pesan di sekitarnya "You have no pauses left",
  "You must have the ball to pause"). Bila log v2 tetap paused=0, cari jalur jeda offline (CGamePauseTask, 0x6C842).

- 2026-12-18 (tahap 6c, skin pengguna): tombol pertandingan dan cincin stik dipotong dari tools/ref/nba_skin_*.jpg
  (tools/nba_art.py); Y tidak ada di skin, dibuat dengan gaya sama (Pick/Rebound). Tiga tombol turbo di native/touch.cpp:
  hijau = LT (tempat lt), kuning = LT+RT (tempat rt), merah = LT+RT+L3 (tempat l3). kMatchVersion 9 (tata letak
  pertandingan kembali ke bawaan). Gambar bertahan (d_*) hanya tampil bila MATCH BUTTONS = DEFENSE, karena deteksi
  penguasaan bola belum ada. Belum dikompilasi, belum diuji di HP.
- 2026-12-18: skin bertahan baru: Block di Y (d_y), tombol B disembunyikan saat DEFENSE. Belum dikompilasi/diuji.
- 2026-12-18: ROADMAP.md (6d-6h) dan HANDOFF_AI.md dibuat untuk sesi berikutnya. Tidak ada perubahan kode.
- 2026-12-18 (tahap 6g, permintaan pengguna): turbo jadi satu tombol; geser atas = kuning, geser kanan = merah, gambar
  berganti warna. Tombol rt dan l3 disembunyikan di pertandingan. Latch 1,5 detik (dari usulan, belum diuji).
  kMatchVersion 10. Belum dikompilasi, belum diuji di HP.
- 2026-12-18 (6g): panah geser di tombol turbo (atas kuning, kanan merah). Belum dikompilasi/diuji.
- 2026-12-18: APK dengan turbo 1 tombol berhasil dibuild dan tampil di HP (screenshot pengguna, Pixel 7a). Gestur belum
  dikonfirmasi. Tata letak bawaan diambil dari screenshot; Y disembunyikan saat menyerang dan menggantikan B saat
  bertahan; kMatchVersion 11 (belum dibuild). Pergantian otomatis (6h) belum: butuh default.xbe untuk alamat
  penguasaan bola.
- 2026-12-18 (tahap 6h, analisis default.xbe SHA-1 d7676ac8..., DUGAAN): pergantian serang/bertahan otomatis di
  src/game/possession_log.cpp. Terbaca: 0x18FA0 mengembalikan objek [[0x44CE50]+0x15C]+0x104[+0x18C]; pemain +0x284
  nomor, +0x28C (kemungkinan tim; diisi 0x284A0/0x4D368); 0x17BCB0 membaca entri kontroler (+0x288 tim, +0x290 jumlah).
  Belum diverifikasi: apakah objek itu pemegang bola, arti +0x28C, hasil di HP. Kirim hud_diag.log (baris "bola:").
  Kalau terbalik atau salah, pilih ATTACK/DEFENSE di MATCH BUTTONS.

- 2026-12-18 (tahap 6h v2, permintaan pengguna: "tim memegang bola atau tidak", bukan serang/bertahan): ikon tombol tidak berubah
  karena deteksi lama (a) hanya dipanggil lewat MatchPaused(), yang tidak jalan bila InMatch() salah (tebakan nama file), dan
  (b) membandingkan tim pemegang bola dengan +0x288 entri kontroler (arti belum pasti).
  Perubahan: src/game/possession_log.cpp (ReadBall/UpdateBall, PollPossession), native/input.cpp (Poll port 0 memanggil
  PollPossession tanpa InMatch), src/common/options.h, native/touch.cpp dan translations.cpp (label HAS BALL / NO BALL).
  Dasar (terbaca dari default.xbe SHA-1 d7676ac8...): game memeriksa "You must have the ball to pause" di 0x17BF10; pemegang bola =
  objek [[0x44CE50]+0x15C]+0x104[slot=+0x18C], +0x284 nomor pemain, +0x28C tim (ditulis 0x284A0). Tim pengguna diambil dari objek
  pemain bernomor sama dengan pemain pengguna ([G+4]+i*0x21C+0x294). Tim sama = pegang bola. Perubahan dipakai setelah 4 bacaan
  sama. Terukur: possession_log.cpp lolos g++ -fsyntax-only. DUGAAN, belum diuji di HP: arti +0x28C (tim). Kirim hud_diag.log
  (baris "bola: v2 pegang= pemegang= timpemegang= pemainku= timku=") bila ikon masih salah/terbalik.

- 2026-12-18 (ikon turbo, permintaan pengguna): turbo bawaan (tidak disentuh/level 0) harus PUTIH, bukan hijau; geser atas tetap
  kuning, geser kanan merah. Tambah aset app/src/main/assets/touch/t_white.png (t_green.png dengan warna dinetralkan, alfa sama),
  terdaftar di g_art dan dipakai di ArtOf (native/touch.cpp). t_green.png tidak lagi dipakai. Belum dikompilasi/diuji di HP.

- 2026-12-18 (tahap 7, layar penuh gepeng, permintaan pengguna): bingkai game 4:3 diregangkan host ke bentuk layar (FULL SCREEN),
  sedangkan kamera game tetap beraspek 4:3 sehingga lapangan terlihat gepeng. WidenAspect() kosong sejak tahap 1.
  Terukur (default.xbe SHA-1 d7676ac8...): kamera = kelas dengan fov [+8] (45.0), aspek [+0xC] (4:3), flag widescreen [+0x64];
  0x1CE1A0/0x1CE450/0x1CE4E0 memanggil 0x2239F0(fov, aspek, near, far) dengan aspek 0x3FAAAAAB (4:3), atau 0x3FE38E39 (16:9) bila
  flag menyala. Perbaikan: [[hook]] at 0x2239F0 call NbaProjAspect (tools/game_hooks.toml, ditambahkan ke game.toml oleh
  tools/ensure_symbols.py di build.bat) mengganti aspek 4:3/16:9 itu dengan game::Aspect() (src/game/camera_widen.cpp). Aspek lain
  tidak disentuh; HUD 2D tetap meregang. WAJIB rekompilasi penuh (hook baru), bukan hanya gradlew. Belum dikompilasi/diuji di HP.
  Bila lapangan terlalu lebar/sempit atau ada kamera yang tetap gepeng: kirim screenshot dan sebutkan layar/menu-nya (pemanggil
  0x109e59, 0x1E757A, 0x1E7741, 0x22427C belum diperiksa).

- 2026-12-18 (warna, permintaan pengguna): warna bawaan game kekuningan dan gelap. Tambah COLOR STYLE "MODERN" (5) dan baris
  BRIGHTNESS (50-150%, langkah 5, bawaan 100; `Options::brightness`, disimpan `brightness` di nbastreetv3.toml).
  native/vulkan.cpp: shader present (kPresentHlsl) -> Style() kasus 5 (kurangi kuning, angkat bayangan, "definition" dari selisih
  tetangga, kurva S, vibrance) dan gamma lift post.x untuk brightness; post aktif juga bila brightness != 100.
  Juga: src/common/menu.cpp (baris di dua halaman GRAPHICS), options.h, game_info.cpp, translations.cpp, d3d8.cpp (baris log).
  Nilai look-nya perkiraan (DUGAAN selera), mudah disetel di Style() kasus 5. Belum dikompilasi (tanpa NDK/glslang), belum diuji di HP.

- 2026-12-18 (tahap 6h v3, tombol tidak berganti serang/bertahan): analisis disassembly default.xbe SHA-1 d7676ac8...
  Terukur: 0x17BF10 ("You must have the ball to pause"; true = boleh jeda = pegang bola), dipanggil 0x1837F4 dengan arg kontroler
  lokal ci = u32[list+0xD9C] (list = [[0x46701C]+4]). Rumus: mode u32[list+0xDA8]==1 -> ci == u32[mgr+0x44] (mgr = [0x44CE50]);
  selain itu h0/h1 = jumlah pemain manusia di sisi 0/1 (0x17BCB0, sisi = [kontroler+0x288], jumlah = +0x290); slot = [list+ci*0x21C+0x294];
  tabel = u32[0x45DC20+0x14+slot*4] (singleton 0xEC880, bendera dibuat = bit0 u8[0x45DD9C]); pemegang = 0x18FA0(-1).
  Satu manusia di satu sisi (h0==1 atau h1==1): pegang bola = u32[pemegang+0x28C] != tabel. Dua manusia sesisi: slot == u32[pemegang+0x284].
  Terukur: (v2 membandingkan +0x28C dengan +0x28C pemain bernomor sama, tebakan yang bisa salah bila +0x284 bukan nomor global.)
  Perubahan: src/game/possession_log.cpp memakai rumus game itu sebagai penentu utama; perbandingan tim v2 jadi cadangan. Log baru
  `bola: v3 pegang= game= tim= ... ci= mode= manusia=h0/h1 tabel=` (perlu HUD LOG). Lolos g++ -fsyntax-only.
  DUGAAN, belum diuji di HP: nilai saat berjalan (apakah singleton sudah dibuat sebelum jeda pertama; bila `tabel=-99` terus, bendera
  0x45DD9C belum menyala dan yang dipakai cadangan v2). Kirim hud_diag.log (baris "bola: v3") bila ikon masih tidak berganti.

- 2026-12-18 (tahap 6h v4, tombol tidak berganti, permintaan pengguna): v3 (rumus game + tabel 0x45DC20) tidak terbukti benar, jadi
  penentu utama diganti. Terukur (default.xbe SHA-1 d7676ac8..., disassembly 0x284A0-0x284EF): game menyimpan nomor pemain
  (hasil 0x14530) ke +0x284 lalu `idiv 3`; sisa disimpan ke +0x288 (urutan di dalam tim, BUKAN sisi), jadi tim = nomor / 3.
  Terukur (0x17BF10): slot pemain pengguna = u32[list + ci*0x21C + 0x294], dibandingkan dengan u32[pemegang+0x284], jadi slot itu
  juga nomor pemain 0..5. Perubahan: src/game/possession_log.cpp: pegang bola = (nomor pemegang / 3) == (slot pengguna / 3);
  rumus game (v3) dan perbandingan tim (v2) hanya cadangan bila nomor di luar 0..5. Log: `bola: v4 pegang= (dipakai=) nomor= game= ...`.
  Lolos g++ -fsyntax-only. Belum diverifikasi: build APK dan uji di HP. Bila ikon masih tidak berganti, kirim hud_diag.log (baris "bola: v4")
  dan pastikan MATCH BUTTONS = AUTO (bukan ATTACK/DEFENSE).

- 2026-12-18 (HUD tetap 4:3 di layar penuh, permintaan pengguna): game menggambar HUD ke bingkai 640x480 yang diregangkan host ke
  bentuk layar, jadi scoreboard melebar. native/vulkan.cpp: HudSqueeze() menyisipkan ke shader vertex (program vertex game dan
  XYZRHW) baris `q.x *= ext.x` untuk gambar layar-2D (oPos.w == 0, atau XYZRHW) pada target 4:3. ext.x = (4/3) / Aspect()
  (HudSqueezeFactor, hanya saat InMatch() dan aspek > 4:3; selain itu 1 = mati). Titik x dalam 0,4% dari tepi target dibiarkan,
  supaya fade, lapisan layar penuh dan latar tetap menutupi bingkai. kHudSqueezeSalt di VertexKey membuang cache shader lama.
  Akibat yang diketahui (DUGAAN, belum diuji di HP): seluruh HUD pertandingan (bukan hanya scoreboard) memampat ke tengah, menu
  jeda ikut; elemen yang menempel tepat di tepi kiri/kanan tidak ikut memampat (tetap menempel ke tepi). Bergantung pada
  InMatch() (tebakan nama file, lihat match_state.cpp): kalau tidak ada efek, cek `m=` di hud_diag.log.
  Tidak dikompilasi penuh (tanpa NDK/Vulkan/glslang di sandbox): HLSL yang disisipkan belum dikompilasi glslang.

- 2026-12-18 (permintaan pengguna): setelan MATCH BUTTONS dihilangkan dari menu (src/common/menu.cpp: baris enum kMatchRole dan
  case-nya dibuang). Mode peran selalu AUTO (g_role_mode = 0 di native/touch.cpp, tidak ada lagi yang mengubahnya), jadi tombol
  hanya mengikuti deteksi bola v4. Belum dikompilasi, belum diuji di HP.

- 2026-12-18 (ikon, permintaan pengguna): ikon aplikasi diganti gambar "STREETBALL V3" dari pengguna (dipotong ke kotak membulat).
  Ikon adaptif: latar = gambar yang diburamkan, depan = kotak membulat 288 px di tengah kanvas 432 px; ikon lama (mipmap-*) = kotak
  membulat. File: app/src/main/res/drawable-nodpi/ic_launcher_art.png, ic_launcher_fg.png, mipmap-*/ic_launcher.png.
  Belum dibuild, belum dilihat di HP.

- 2026-12-18 (tema pengaturan, permintaan pengguna): panel pengaturan memakai tema gelap seperti screenshot pengguna, digambar lewat kode
  (src/common/menu.cpp), bukan gambar set_bg/set_parts (file itu tidak dipakai lagi tetapi masih ada): panel abu gelap membulat,
  tab dalam pil putih dengan tab terbuka merah, garis tipis antar baris, label abu dan nilai putih, panah kotak membulat, ACCEPT berbingkai,
  DEFAULTS merah, "Port by PrdnID" dengan chip versi merah tua. Baris INSPIRATION dihapus dari CREDITS (nama "Rangga Casper" masih
  ada di kCreditNames tetapi tidak tampil). Belum dikompilasi (tanpa header ImGui di sandbox) dan belum dilihat di HP; ukuran dan
  posisi memakai koordinat gambar lama (1344x756), jadi mungkin perlu penyesuaian halus dari screenshot hasilnya.

- 2026-12-18 (hud_diag.log pengguna: scoreboard dan tombol tidak berubah): Terukur dari log: m=1 benar saat bertanding (22753 baris),
  tetapi TIDAK ada satu pun baris `bola:` atau `jeda:`. Penyebab: hudlog::On() selalu false di build resmi (src/common/hudlog.cpp:140),
  dan kode 6b/6h mengecek On() sebelum menulis, jadi lognya tidak pernah muncul (hudlog::Line sendiri tetap menulis, seperti baris
  `pad:`). Deteksinya sendiri mungkin sudah jalan; tidak bisa diketahui dari log itu. Perbaikan: possession_log.cpp menulis baris
  `bola: v4` dan `jeda:` tanpa cek On(). Belum diketahui apakah APK yang diuji sudah memuat HUD squeeze/v4 (log tidak mencatat versi build).
  HUD squeeze: scr2d sekarang juga true untuk program vertex dengan oPos.w == 1 bila draw tanpa depth test/write (ext.y), karena belum
  terbukti HUD NBA memakai w=0. Baris baru `hudk:` tiap 2 s saat bertanding: k, aspek, jumlah draw, draw di target 4:3, xrhw, tanpa_depth,
  ukuran surf. Kirim log baru: `hudk:` menunjukkan apakah squeeze aktif (k < 1) dan menyentuh draw; `bola:` menunjukkan deteksi bola.

- 2026-12-18 (0.1.5, tahap 6h v5, default.xbe SHA-1 d7676ac8... dari pengguna, disassembly objdump): PENYEBAB pemainku=-1 dan manusia=0/0.
  Terukur: daftar kontroler [[0x46701C]+4] (field +0xD9C/+0xDA0/+0xDA8, entri +0x288/+0x290/+0x294) diisi dari file config oleh
  0x1892A4/0x190202 (jumlah kontroler dari config, +0xD9C = indeks kontroler yang namanya cocok [x+0x1040]+0x310), dan rumus
  0x17BF10 ("You must have the ball to pause") serta 0x17BCB0 hanya memakainya untuk permainan online. Offline daftar itu kosong,
  jadi v3 dan v4 tidak pernah mendapat pemain pengguna dari sana.
  Terukur: penetapan kontroler offline ada di singleton 0x45DC20 (0xEC880, alamat tetap): u8[S+0x54+slot] = slot dipegang manusia
  (ditulis 0xD97C0 dari 0x12CFF4/0x12D029), u32[S+0x14C+slot*4] = indeks kontroler (dibaca 0x14DA90 untuk pad; -1 bila bukan manusia),
  u32[S+0x14+slot*4] = sisi (ditulis 0xDCF20). slot 0..5 = nomor pemain (0x14530: nomor = indeks + 3*tim; 0x284A0 menyimpan nomor ke
  +0x284, sisa bagi 3 ke +0x288, tim ke +0x28C), jadi tim = slot / 3.
  Terukur (0x1837F4-0x183874): 0x17BF10 true = jeda diizinkan (pegang bola); false menampilkan pesan di 0x18388C. Jadi rumus v3
  `tim pemegang != tabel[slot]` = pegang bola memang benar menurut game (tidak terbalik).
  Perubahan: src/game/possession_log.cpp memilih slot dengan u8[S+0x54+i] != 0 dan kontroler 0 (cadangan: slot manusia pertama), lalu
  pegang bola = (nomor pemegang / 3) == (slot / 3). Perbandingan rumus game memakai tabel dicatat sebagai `game2=` (pembanding saja).
  Lolos g++ -fsyntax-only. DUGAAN, belum diuji di HP: u8[S+0x54+slot] sudah terisi saat bertanding offline (diisi dari menu depan lewat
  callback Flash 0x12CF50). Kirim hud_diag.log (baris "bola: v5"): `sumber=1` dan `hum` bukan 00 berarti tabelnya terbaca benar;
  `sumber=0` berarti tabel kosong dan yang dipakai tetap cadangan (tim 0 / belajar dari tombol A).
- 2026-12-18 (scoreboard 4:3, TIDAK diubah di 0.1.5): bukan karena tidak dicoba, tetapi hook yang akurat belum ditemukan secara statis.
  Terukur: HUD pertandingan adalah film Flash (fe/hud.viv 0x143F04 dan fe/chyron.viv 0x1463F9, dimuat lewat 0x2076D0; objek film di
  [[0x45F1A0]+0x5B4]), bukan quad yang digambar game langsung. Game punya mode widescreen sendiri: bendera video EEPROM
  (ExQueryNonVolatileSetting 8, bit 0x10000, dibaca 0x212183) dikirim ke Flash sebagai variabel "widescreen" (0x12EF00) dan ke bendera
  kamera [cam+0x64] (0x1CE2DF). Host sudah melaporkan bendera itu saat Aspect() >= 1.5 (native/main.cpp Widescreen()), jadi tata letak
  widescreen milik HUD sudah aktif; pelebaran yang masih terlihat berasal dari peregangan bingkai 640x480 oleh host, yang hanya bisa
  diperbaiki di pembuatan matriks proyeksi Flash (belum ditemukan, kandidat: objek tampilan [0x44C8D4] dengan lebar [+0x20]=640.0 dan
  tinggi [+0x24]=480.0, ditulis 0x13DAB) atau di HudSqueeze (vulkan.cpp) yang sudah ada. Kirim baris `hudk:` dari hud_diag.log agar
  HudSqueeze bisa dinilai dengan data.

- 2026-12-18 (0.1.6, tombol masih terbalik, hud_diag.log 0.1.5 + screenshot pengguna): Terukur dari log: tabel 0x45DC20 terbaca benar
  (sumber=1 hum=01 kontroler=0 sisitabel=0, slot pemain 0). Terukur: saat pemegang=3..5 (timpemegang=1) numhas=0 tetapi game2=1,
  saat pemegang=0..2 (timpemegang=0) numhas=1 tetapi game2=0; screenshot (lawan memegang bola, tombol serang tampil) cocok dengan
  game2 sebagai kebenaran dan numhas terbalik. Kesimpulan: tim pemain pengguna menurut game = +0x28C pemain yang BERBEDA dari
  tabel[slot] (tabel[slot] menyimpan sisi lawan), jadi nomor/3 tidak bisa dipakai langsung. Perubahan: possession_log.cpp memakai
  game2 sebagai penentu utama; cadangan numhas dibalik bila sumber=1. DUGAAN, belum diuji di HP: berlaku di semua mode offline.
- 2026-12-18 (scoreboard, hud_diag.log 0.1.5): hudk: k=0.600 aspek=2.222 hud=1.333 draw~30000 di4:3=draw tanpa_depth~340 surf=640x480.
  Terukur: HudSqueeze aktif (k<1) tetapi di screenshot scoreboard masih melebar (kiri dan kanan terpisah jauh), jadi pemampatan tidak
  menyentuh draw HUD. di4:3 = draw berarti semua draw (3D juga) menuju target 640x480, jadi penghitung itu tidak membedakan HUD.

- 2026-12-18 (0.1.7, permintaan pengguna: di luar match hanya D-pad + A B X Y, skin white line sama dengan match): native/touch.cpp:
  ButtonShown: START dan SELECT (TopPill) hanya tampil saat g_look_match (di editor tetap lewat cabang editor); MenuStripsShown() selalu false
  (tombol besar A Select dan kodenya di DrawStrip/BigAHit tidak lagi aktif; tidak dihapus). Terukur dari kode: D-pad menu sudah memakai
  wl_dpad lewat SkinArt("md_dpad") dan A B X Y menu memakai wl_a/wl_b/wl_x/wl_y lewat SkinArt (MenuFace), yaitu gambar white line yang sama
  dengan tombol serang di match. Roda gigi pengaturan sengaja dipertahankan (satu-satunya jalan ke pengaturan). Belum dikompilasi
  (tanpa header ImGui/SDL di sandbox), belum dilihat di HP. Bila masih ada tombol lain di luar match, kirim screenshot dan nama layarnya.

- 2026-12-18 (0.1.8, permintaan pengguna: pakai skin Xbox Classic, semua tombolnya, bawaan hanya D-pad + A X Y B + START + BACK, sisanya di Edit Layout):
  Gambar: tools/xbox_classic_art.py memotong tools/ref/xbox_classic_set.jpg (garis putih, 1344x756) menjadi assets/touch/xc_*.png
  (xc_a/b/x/y/white/black, xc_back/start pil, xc_lt/rt pedal tegak, xc_logo, xc_dpad utuh, xc_ls/rs_ring + xc_ls/rs_knob). Terukur: tiap kotak
  tombol di gambar asli 88 px (bulat), 81x51 (pil), 89x132 (trigger), 148 (D-pad), 153 (stik), 243 (logo); lengan D-pad berjarak 0.56 jari-jari
  cakram dari tengah, tepi gambar 1.04 jari-jari (DrawClassicDpad: setengah ukuran gambar = 1.86 langkah).
  Kode (native/touch.cpp): tema kThemeXboxClassic (bawaan, simpan "skin_version"), SkinArt/ClassicArt/ArtOf memetakan semua kontrol ke xc_*;
  D-pad digambar satu cakram di bawah empat bantalan (menu: g_menu, match: tengah empat tempat layout); stik memakai cincin + bola (bola 0.56 dari
  cincin, geser 0.40); LT memberi warna kuning/merah menurut tingkat turbo. kMatch: bawaan D-pad, A, B(Y), X, START, BACK, logo Xbox tampil; LT, RT,
  L3, R3, BLACK, WHITE, kedua stik tersembunyi (kMatchVersion/kOldestMatch 13: tata letak match tersimpan diganti sekali; kXboxVersion 2).
  ButtonShown: START/BACK tampil di match dan di menu (membalik 0.1.7), BLACK/WHITE/RT boleh tampil bila tema XBOX CLASSIC, Edit Layout menampilkan semua
  kontrol skin (kecuali Y, yang berdiri di tempat B, dan L3/R3 yang tidak ada di gambar).
  DAMPAK yang perlu diketahui: stik kiri tersembunyi bawaan, jadi gerak di match lewat D-pad sampai stik dimunculkan di Edit Layout; LT (turbo) juga tersembunyi
  bawaan. RT yang disentuh menekan RT (turbo NBA memakai LT + RT + L3, jadi RT sendirian bisa ikut menyalakan sebagian turbo).
  Belum dikompilasi (tanpa header SDL3/ImGui/toml++ di sandbox; hanya tanda kurung dicek seimbang), belum dilihat di HP. Bila tampilan D-pad/pil meleset, kirim screenshot.
  File folder StreetV3/ dalam zip unggahan adalah salinan lama (0.1.0) dan tidak dipakai.


- 2026-12-18 (0.1.9, koreksi permintaan pengguna: match tidak boleh memakai D-pad/skin Xbox Classic; itu hanya untuk menu, pause, dan selain match): kMatch
  dipulihkan dari tabel float di libmain.so APK lama (05:49, sebelum 0.1.8): A B X Y, LT (0.1392,0.2148), RT, START, BACK, gerigi, L3 (turbo), stik kiri
  dan stik SKILL tampil; D-pad dan R3 tersembunyi; BLACK/WHITE (baru) tersembunyi. Classic() sekarang false saat g_look_match, jadi match memakai
  skin match/white line seperti sebelum 0.1.8 dan Edit Layout match kembali ke daftar lamanya. kMatchVersion/kOldestMatch 14: layout match tersimpan
  (termasuk bawaan 0.1.8 yang salah) diganti sekali. Nilai hidden LT/RT dari tabel lama diambil apa adanya. Belum dikompilasi, belum diuji di HP.

- 2026-12-18 (0.1.10, permintaan pengguna: hapus tema XBOX CLASSIC, sisa WHITE LINE + CUSTOM; menu pause pakai D-pad; Edit Layout D-pad mengatur tombol menu): native/touch.cpp:
  semua kode xc_* (SkinArt, ClassicArt, DrawClassicDpad, stik, tint turbo, kSkinVersion) dihapus; kThemeCount 2. WantMatch() sekarang juga false bila
  game::PauseDepth() > 0 atau game::FeMenuShown() (screenshot Controller Layout dari menu pause masih menampilkan stik dan Turbo karena MatchPaused()
  tidak melihat submenu pause). DUGAAN: FeMenuShown()/PauseDepth() benar untuk layar itu; belum diuji. MenuGroup/ButtonShown halaman D-PAD memuat A B X Y menu
  (kMenuDiamond) selain D-pad. File xc_*.png, tools/xbox_classic_art.py, tools/ref/xbox_classic_set.jpg tidak dipakai lagi dan boleh dihapus. Belum dikompilasi.

- 2026-12-18 (CATATAN pengguna, struktur skin): tema kontrol WHITE LINE punya 3 jenis gambar: (1) MATCH ATTACK (wl_*), (2) MATCH DEFENSE (wld_*),
  (3) MENU (gambar yang dikirim pengguna). BELUM JELAS: apakah "gambar menu" = gambar Xbox Classic (tools/ref/xbox_classic_set.jpg, xc_*.png) atau screenshot
  Controller Layout; sampai dikonfirmasi, JANGAN hapus xc_*.png dan tools/xbox_classic_art.py (HAPUS.txt 0.1.10 ditunda). Kode saat ini: menu memakai md_dpad dan d_*
  (wl_dpad, wld_*); belum ada set gambar menu terpisah.

- 2026-12-18 (0.1.11, konfirmasi pengguna: gambar MENU = gambar Xbox Classic): ArtOf: MenuFace memakai xc_a/b/x/y, D-pad menu satu gambar xc_dpad (setengah lebar 619*u = 0.157
  tinggi layar x skala; dugaan, lengan salib sejajar bantalan, belum dilihat di HP). Hanya xc_a, xc_b, xc_x, xc_y, xc_dpad dipakai; xc_back/start/logo/lt/rt/black/white/ls_*/rs_* boleh dihapus.
  Rencana skin: WHITE LINE = match attack (wl_*), match defense (wld_*), menu (xc_*). Belum dikompilasi.

- 2026-12-18 (0.1.12, screenshot layar NBA logo: D-pad grafiti FIFA Street 2 dan A B X Y kaca berwarna masih tampil; permintaan: ubah semua kecuali gerigi, START, SELECT):
  MenuSkin() = (bukan match, atau halaman D-PAD editor) dan tema bukan CUSTOM. ArtOf: A B X Y -> xc_*, dpad_* -> xc_dpad (FeIcon juga boleh pakai gambar); digambar satu cakram
  tengah empat bantalan, setengah lebar 3.3 x jari-jari bantalan (dugaan; belum dilihat di HP). Belum dikompilasi. Gambar graffiti dp_* dan a/b/x/y.png lama tidak dipakai lagi di luar CUSTOM.

- 2026-12-18 (0.1.12, screenshot halaman D-PAD di Edit Layout: A B X Y masih lingkaran polos berwarna dengan keterangan X/Y/ENTER/CLOSE): halaman itu mengatur tombol MENU (D-pad
  dan berlian A B X Y, g_menu[kMenuDpad]/[kMenuDiamond]), bukan tombol match; tombol ANALOG kembali ke halaman match. Gambar A B X Y di halaman itu Xbox Classic sejak 0.1.12 (ArtOf FeIcon +
  MenuSkin); screenshot kemungkinan dari build 0.1.11. Teks petunjuk diganti: "MENU BUTTONS: DRAG D-PAD OR A B X Y ...". Belum dikompilasi.

- 2026-12-18 (0.1.13, screenshot layar logo NBA: D-pad grafiti dan A B X Y di tempat kRacing (0.079,0.39) dan (0.917,0.507), padahal Edit Layout halaman D-PAD mengatur g_menu): SceneNow()==Off di luar match
  memakai tempat g_layout (kRacing), tidak bisa diedit. FeDpad dan MenuFace sekarang juga benar bila SceneNow()==Off dan !g_look_match, jadi PlaceOf memakai g_menu. DUGAAN: layar logo itu
  Scene::Off (bukan Clean/Skip); bila tombol masih di tempat lama, FrontScene() memberi adegan lain. Belum dikompilasi.

- 2026-12-18 (0.1.14, screenshot menu PAUSE (Resume Game, Trick Book, Options...) masih memakai stik, Turbo, Block, Steal, Switch): MatchPaused(), PauseDepth() dan FeMenuShown() tidak true untuk
  layar pause utama. Komentar di touch.cpp (bar bawah) mencatat menu pause = Scene::Sub, jadi WantMatch() sekarang false bila SceneNow() adalah Menu atau Sub (mode AUTO). DUGAAN: FrontScene()
  memberi Sub untuk layar pause; bila stik/Turbo masih tampil, log scene perlu dilihat (LOGR "scene:"). Belum dikompilasi.

- 2026-12-18 (warna, permintaan pengguna "hilangkan brightness"): baris BRIGHTNESS dan semua kodenya dibuang (versi 0.1.15). native/vulkan.cpp: gamma lift post.x dan
  `bright` di host dihapus, post aktif hanya bila FXAA atau COLOR STYLE. src/common/menu.cpp: kBrightnessLevels, enum, dua baris halaman GRAPHICS, case. options.h: `brightness`.
  game_info.cpp: kunci `brightness` di toml. translations.cpp: "BRIGHTNESS". d3d8.cpp: baris log. COLOR STYLE (0-5, termasuk MODERN) tidak diubah.
  Belum dikompilasi (tanpa NDK), belum diuji di HP. Perilaku kunci `brightness` lama di toml belum diverifikasi (dugaan: diabaikan).

- 2026-12-18 (warna, permintaan pengguna "sisakan Original, Realistis, Modern, Vivid"): versi 0.1.16. Nilai tersimpan `color_style` tetap 0, 4, 5, 6 (1 sampai 3 = SMOOTH/FILM/COLORFUL dibuang) supaya REALISTIC dan MODERN lama tidak bergeser.
  native/vulkan.cpp: Style() kasus 1-3 dibuang, kasus 6 VIVID = MODERN + saturasi/vibrance dan kontras sedikit lebih tinggi; nilai selain 0/4/5/6 dianggap 0. menu.cpp: kColorStyles {0,4,5,6}, nama 4 pilihan, nilai lama dinormalkan ke 0.
  translations.cpp: SMOOTH/COLORFUL dibuang, VIVID "Cerah" ditambah (REALISTIC tetap). options.h: komentar. Nilai VIVID perkiraan (DUGAAN selera), mudah disetel di Style() kasus 6.
  Belum dikompilasi (tanpa NDK), belum diuji di HP. Terjemahan FILM tidak ada di translations.cpp (tidak perlu dibuang).

- 2026-12-18 (konfirmasi pengguna, tanpa perubahan kode): semua item roadmap selesai: 2b-2 (secrets GitHub), 3 dan 3d, tahap 6 (6b-6h), tahap 7 (7c, 7d), 9, 10.
  Tahap 8 (save/load) tidak dipakai (dibatalkan). 7e (scoreboard 4:3) dibuang dari roadmap. Kode `hud_aspect`/HudSqueezeClip (0.1.4) tidak diubah; bila ingin dibuang juga, minta sesi terpisah.
  Terukur: hanya ROADMAP.md dan CATATAN_BUG.md yang berubah; versi tetap 0.1.16. Status hasil uji berasal dari pengguna, belum diperiksa log.

- 2026-12-18 (0.1.17, permintaan pengguna WAJIB: ikon match hanya muncul saat pertandingan; sebelumnya muncul di berbagai tempat kecuali match):
  AKAR MASALAH (terukur dari kode): InMatch() (src/game/match_state.cpp) hanya bendera dari nama file: true saat D:\sfx\Enviro.ast dibuka, false
  HANYA saat D:\fe\ldscreen.viv dibuka. Tidak ada jalur lain yang menurunkannya, dan FrontScene() (scene_state.cpp), PauseDepth() dan FeMenuShown() adalah stub
  (selalu Off/0/false), jadi touch.cpp WantMatch() tidak punya penyeimbang. Bila bendera tetap true di luar pertandingan (keluar dari match tanpa membuka
  ldscreen.viv, atau Enviro.ast dibuka adegan 3D non-match; log boot 73 dtk menunjukkan adegan 3D tanpa pertandingan), SyncLook() memakai tampilan match
  di menu. Penyebab kedua: layout.toml `match_look = "on"` (MATCH LAYOUT ON) memaksa tampilan match di semua layar.
  Perbaikan: (1) InMatch() = bendera file DAN status pertandingan hidup: possession_log.cpp UpdateBall (tiap bacaan pad port 0) memanggil
  game::NoteMatchLive(slot >= 0, pemegang 0..5, tim 0/1 terbaca); bila tak terbaca > 4000 ms InMatch() = false. Enviro.ast mengosongkan bukti hidup
  (match baru harus terbaca hidup dulu), ldscreen.viv tetap mematikan. (2) MATCH LAYOUT: ON dibuang (tinggal AUTO dan OFF); nilai tersimpan "on" dibaca AUTO
  (native/touch.cpp: muat layout dan StepMatchLook). (3) Baris `match: InMatch=.. file=.. umur_bacaan_ms=.. sebab_file=..` di hud_diag.log tiap
  InMatch() berubah (sebab_file 1 = Enviro.ast, 2 = ldscreen.viv).
  Terukur: g++ -std=c++20 -fsyntax-only lolos untuk match_state.cpp dan possession_log.cpp. touch.cpp TIDAK bisa dikompilasi di sini (tanpa SDL3/imgui/toml++);
  perubahannya dua blok kecil. DUGAAN, belum diuji di HP: (a) bacaan pemegang bola ([0x44CE50]) benar-benar tidak valid/nol di menu dan setelah match
  (bila memori lama tetap terbaca, ikon masih bisa bertahan <= sampai ldscreen.viv); (b) pemegang bola valid sepanjang match sehingga tampilan match tidak
  putus (toleransi 4 dtk). Bila ikon match masih muncul di menu: kirim hud_diag.log, lihat baris `match:` (InMatch=1 saat di menu dan umur_bacaan_ms kecil = memori
  lama masih terbaca, perlu bukti hidup lain). Bila ikon match TIDAK muncul saat bertanding: lihat `match:` (file=1 tetapi InMatch=0 = bacaan pemegang bola gagal).

- 2026-12-18 (0.1.18, permintaan pengguna: rampingkan proyek): terukur dari zip repo yang diunggah. (1) Folder `StreetV3-Android-main/` di dalam repo = salinan lama versi 0.1.0 (322 file, 25 MB);
  tidak ada satu pun file yang hanya ada di sana, 15 file yang beda semuanya versi lebih lama dari root. Penyebab: zip repo diekstrak ke folder induk (ekstrak.yml hanya `unzip -o`, tidak menghapus).
  (2) Folder `StreetV3/` = salinan lama CATATAN_BUG, ROADMAP, native/input.cpp (lebih lama dari root), native/audio.cpp (sama dengan root). (3) 11 gambar `xc_*.png` tidak disebut di kode
  mana pun (daftar seni touch.cpp hanya memuat xc_a, xc_b, xc_x, xc_y, xc_dpad); total 137 KB. Daftar hapus lengkap ada di HAPUS.txt; penghapusan harus manual di GitHub karena workflow tidak menghapus.
  Tidak diubah (sengaja): aset lain (semua ada di daftar seni touch.cpp atau dipakai menu.cpp), `tools/ref` (6,6 MB, bahan skrip pembuat gambar, bukan bagian APK), `default.xbe.enc` (wajib),
  stub src/game (masih dipanggil), `.github/`. Belum dikompilasi/diuji; perubahan kode: tidak ada (hanya aset dan dokumen).

- 2026-12-18 (permintaan pengguna: penghapusan otomatis): `.github/workflows/ekstrak.yml` baru (diberikan terpisah, TIDAK ada di StreetV3.zip karena token workflow tidak boleh mengubah workflow; pengguna menempelkannya manual
  lewat GitHub: .github/workflows/ekstrak.yml, ikon pensil). Setelah `unzip` ia membaca HAPUS.txt dan menghapus baris berformat `HAPUS: <path>`; path dilindungi/tidak valid dilewati (kosong, `.`, `/...`, memuat `..`, `.git*`, .github,
  src, native, app, sdk, tools, config, gradle*, build.gradle, settings.gradle, CMakeLists.txt, default.xbe.enc). Terukur di sandbox (git repo tiruan): 13 path terhapus, isi 37,0 MB menjadi 11,8 MB; path terlarang dilewati; YAML terbaca.
  Belum pernah dijalankan di GitHub Actions. Format HAPUS.txt berubah: hanya baris `HAPUS: ` yang diproses; tulis ulang HAPUS.txt tiap perampingan berikutnya.

- 2026-12-19 (0.1.19, permintaan pengguna: tombol bawaan sama dengan screenshot, ukuran dan posisi): TERUKUR dari 3 screenshot 2400x1080 (perkiraan piksel dari gambar, bukan dari layout.toml):
  match: stik kiri (350,793) r195 -> 0.1458/0.7343/0.1806; Turbo (540,440) r78 -> 0.225/0.4074/0.0722 (sebelumnya kanan, 0.775/0.5); A/X/Y(B)/stik SKILL sudah sama, hanya jari-jari A B X Y 0.087 -> 0.0815;
  tombol atas r 0.05 -> 0.0463. menu: D-pad (422,775) -> g_menu x 0.3907 y 0.7176 skala 1.08; berlian tengah (2098,710) langkah 157 px -> x 0.2796 y 0.6574 skala 1.21 (skala dari kFeDpadStep/kFeDiamondStep, DUGAAN +-5%).
  layout.toml lama tetap menang: tekan RESET di Edit Layout. Belum dikompilasi, belum diuji di HP.
  BELUM SELESAI: Options di menu PAUSE dalam match masih memakai tampilan match. FrontScene() stub Off, PauseDepth() 0, FeMenuShown() false, dan u8[m+0x169] (MatchPaused) belum pernah terbukti true.
  Options dari menu utama sudah memakai D-pad (bukan match). Perlu log `jeda:` / `match:` dari hud_diag.log saat di pause->Options, atau analisis XBE untuk flag pause yang benar.

- 2026-12-19 (0.1.20, permintaan pengguna: ganti ikon; cek posisi pause supaya tombol menu, bukan tombol match). TERUKUR dari hud_diag.log 0.1.19 (357 dtk, m=1 sejak 107 dtk):
  (1) `jeda: v2 paused=0` hanya satu baris, tidak pernah berubah, walau Start ditekan di 319,35, 320,28, 324,19 dtk. Jadi u8[[[0x46701C]+8]+0x169] BUKAN flag pause lokal (terbukti salah, bukan lagi dugaan).
  (2) Tiap Start yang membuka pause diikuti `read ovl.viv pos=8889088 len=152` lalu `len=61471` (319,42 dan 324,25 dtk) dan bacaan anims.viv; Start kedua (320,28, menutup) tidak membaca file. Enviro.ast tetap dibaca selama pause, `bola:` pemegang=0 dan audio game turun ke 0.023 (mulai 333 dtk) sepanjang pause kedua.
  Perbaikan: text_patch.cpp (kernel::PatchRead dipanggil SDK pada tiap pembacaan, tanpa syarat HUD LOG) memanggil game::NotePauseOverlay bila nama berakhir ovl.viv dan pos == 8889088; possession_log.cpp menyimpan g_pause_open (buka = itu; tutup = Start, A pada baris Resume tanpa kursor digeser, ldscreen.viv/Enviro.ast baru).
  A/B/atas/bawah dilacak lewat PauseObservePad (input.cpp, port 0): A pada baris lain = submenu (PauseDepth 1+), B turun satu tingkat. MatchPaused() kini true saat g_pause_open, jadi touch.cpp WantMatch() memilih tampilan menu (g_menu: D-pad, A B X Y).
  DUGAAN, belum diuji di HP: (a) B di tingkat atas TIDAK menutup pause (bila ternyata menutup, tampilan menu bertahan sampai Start); (b) "baris Resume = baris pertama dan kursor awal" (bila A pada Resume tidak menutup tampilan, tekan Start); (c) ovl.viv@8889088 hanya dibaca untuk menu pause (Trick Book/Options memakai halaman lain, mungkin membaca ovl.viv di posisi lain; tidak mempengaruhi karena submenu tetap dalam keadaan pause).
  Bila masih salah: kirim hud_diag.log baru, lihat baris `jeda: v3 menu_pause=..` dan `pad:` di sekitarnya.
  Ikon: app/src/main/res/drawable-nodpi/ic_launcher_art.png (latar buram), ic_launcher_fg.png (gambar 70% kanvas, tampak utuh di mask bulat/squircle), mipmap-*/ic_launcher.png (cadangan). Terukur: g++ -fsyntax-only lolos untuk possession_log.cpp, match_state.cpp, text_patch.cpp; input.cpp dan touch.cpp tidak bisa dikompilasi di sini (tanpa SDL3). Belum dibuild/diuji di HP.


- 2026-12-19 (0.1.21, permintaan pengguna 1 dari 4: posisi Turbo): dari screenshot 2400x1080, tombol Turbo (lt, y 0.2148, r 0.0722)
  menimpa angka skor dan bar turbo HUD (HUD sampai y ~0.24). Terukur dari screenshot: bawah angka skor sekitar y 258 px. Perubahan:
  native/touch.cpp kMatch lt y 0.2148 -> 0.34 (tepi atas tombol ~289 px, jarak ~30 px dari scoreboard); kMatchVersion 15 dengan migrasi:
  layout.toml lama yang lt-nya masih di (0.1392, 0.2148) ikut pindah, posisi buatan pengguna tidak disentuh. src/common/version.h 0.1.21, CHANGELOG.md.
  Belum dikompilasi (tanpa SDL/NDK), belum diuji di HP. Tugas berikutnya: 2 (getar), 3 (hapus SKIP MOVIES dan GRAPHICS CUSTOM), 4 (tombol L R L2 R2 L3 R3 + 2 analog di menu).

- 2026-12-19 (0.1.22, permintaan pengguna 2 dari 4: setelan getar): game mengirim getar lewat input::Rumble (native/input.cpp) ke motor HP
  lewat NbaStreetV3Activity.vibrate bila tidak ada stik fisik di port 0. Terukur dari kode: amplitudo = max(kiri,kanan)/257 dikirim apa adanya.
  Perubahan: Options::vibration (0 OFF, 1 VERY LIGHT = bawaan, 2 LIGHT, 3 MEDIUM, 4 STRONG; disimpan `vibration` di nbastreetv3.toml) dan
  game::VibrationPercent() (0, 12, 30, 60, 100 persen). Rumble menskalakan amplitudo (minimal 1); OFF menghentikan getar. Baris VIBRATION
  di GENERAL (menu.cpp, dua daftar baris), terjemahan Indonesia (translations.cpp). Stik fisik tidak diskalakan.
  Terukur: options.h lolos g++ -fsyntax-only. Belum dikompilasi penuh (tanpa SDL/NDK), belum diuji di HP.
  DUGAAN: HP tanpa kontrol amplitudo (hasAmplitudeControl false) memakai amplitudo bawaan, jadi tingkat tidak berpengaruh kecuali OFF.
  DUGAAN: VIBRATION di menu kontrol game harus ON (game hanya mengirim getar saat itu ON); belum dicek nilai bawaannya di game.

- 2026-12-19 (0.1.23, permintaan pengguna 3 dari 4: hapus SKIP MOVIES dan grafik CUSTOM): terukur dengan grep: `skip_movies` hanya dipakai
  menu.cpp, game_info.cpp, options.h (tidak ada kode game yang membacanya, jadi baris itu memang tidak berefek); CUSTOM grafik dipakai
  options.h (CustomQuality, SeedCustom, gfx_*), menu.cpp (baris kGfx*, kGraphicsCustomRows), game_info.cpp (9 binding gfx_*), translations.cpp.
  Semuanya dihapus; fungsi BloomOn, ShadowsOn, ReflectionsOn, WaterDropsOn, TextureDetailSkip, AnisoMode, SecondaryFull, TextureFull,
  QualityFxaa kini hanya membaca level lewat game::Quality(). Angka kualitas > 5 (6 = CUSTOM lama) dibaca ORIGINAL (2), yaitu nilai awal
  CUSTOM. THEME CUSTOM (kontrol sentuh) sengaja tidak disentuh: dibaca sebagai "grafik Custom" = GRAPHICS QUALITY. Bila yang dimaksud juga theme, bilang.
  Terukur: options.h lolos g++ -fsyntax-only; grep tidak menemukan sisa gfx_/skip_movies/CustomQuality/SeedCustom/kQualityCustom di src, native.
  Belum dikompilasi penuh (tanpa SDL/NDK/ImGui), belum diuji di HP.

- 2026-12-19 (0.1.24, permintaan pengguna 4 dari 4: L R L2 R2 L3 R3 dan 2 analog di tombol menu, hidden bawaan): terukur dari kode: tempat
  lt, rt, white, black, l3, r3, stick, rstick sudah ada di kRacing (layout menu) dan hidden, tetapi tidak pernah tampil di menu
  (XboxOnly menolak white/black bila g_xbox false; SceneShown Menu/Sub hanya D-pad dan A B X Y; DrawStick dan FingerDown menolak stik di adegan
  menu; halaman D-PAD editor hanya menampilkan D-pad dan A B X Y). Perubahan native/touch.cpp: MenuExtra, MenuExtraOrStick, MenuExtraOn;
  ButtonShown/SceneShown/Adjustable; DrawStick dan FingerDown memperbolehkan stik di adegan Menu/Sub (bila di-unhide, look menu); halaman D-PAD editor
  kini memakai layout menu (EditDown: SetEditLook saat ganti halaman), menampilkan, memilih, menggeser, mengubah ukuran, HIDE/SHOW dan RESET tombol
  ini; label LT/RT/BLACK/WHITE jadi L2/R2/R/L; FeLabel tidak membuat pil trigger di halaman D-PAD; kRacing: R2, R digeser ke x 0.74, stik ke
  (0.36, 0.76) dan (0.64, 0.76) r 0.15; migrasi `menu_extras_version` memindahkan hanya yang masih hidden.
  Pemetaan (DUGAAN dari catatan 6a, bukan diukur): L = White, R = Black, L2 = LT, R2 = RT, L3/R3 = klik stik.
  Belum dikompilasi (tanpa SDL/NDK/ImGui; hanya cek keseimbangan kurung), belum diuji di HP. Perlu dicek di HP: halaman D-PAD tampil dan SHOW
  bekerja, tombol muncul di menu depan/submenu/pause, stik menggerakkan menu, tombol match tidak berubah, layout.toml lama tidak rusak.

- 2026-12-19 (0.1.25 Beta): tempat bawaan menu: D-pad skala 0.81, A B X Y skala 1.466 dengan jarak dirapatkan (kFeDiamondTight 0.8) di native/touch.cpp. Belum dikompilasi (butuh SDL3) dan belum diuji di HP.

- 2026-12-19 (0.1.26 Beta, tahap 1): layar awal StreetScreen + LANJUT/IMPOR GAME; native menunggu nativeStartGame (native/main.cpp: WaitForStartButton). Belum dikompilasi dan belum diuji di HP. DUGAAN yang perlu dicek: (a) fokus D-pad/controller pada tombol utama, (b) layar tidak muncul dua kali saat app kembali dari pengaturan, (c) banner update muncul saat respons GitHub datang setelah layar tampil. Belum diubah (tahap 2): dialog akses penyimpanan, progres/batal/gagal impor, GameImporter, "data game salah".
- 2026-12-19 (0.1.27 Beta, tahap 2): semua dialog dipindah ke StreetScreen (progres impor, batal, gagal, selesai, akses, update, kredit, laporan bug/macet). DIHAPUS: StreetDialog.java, GlassDialog.java, assets/street/{bg_import,bg_message,bg_street,dlg_access_id}.jpg, import_fill.png, tools/{street_art,message_art,import_art}.py (hapus manual di repo bila zip ditimpa). Belum dikompilasi dan belum diuji di HP. DUGAAN yang perlu dicek: (a) bilah progres bergerak dan BATAL lalu Lanjutkan Impor kembali ke halaman progres, (b) dialog macet menutup sendiri saat game pulih (stuckDialog.dismiss), (c) layar penuh StreetScreen menutupi game saat dialog di dalam game (kredit, cek update), (d) tombol copy path lama hilang (path kini hanya teks). Belum diubah: kotak pesan native "The game failed to start" (native/main.cpp, SDL) masih bawaan sistem.
- 2026-12-19 (0.1.28 Beta): host::Message (native/update.cpp, host.h) memanggil NbaStreetV3Activity.showNativeMessage dan menunggu nativeMessageAnswered; dipakai main.cpp (gagal start) dan game_files.cpp AskOtherRelease (Android; PC tetap SDL). Belum dikompilasi dan belum diuji di HP. DUGAAN: thread game menunggu jawaban dengan benar, jawaban Ya/Tidak tidak terbalik (AskOtherRelease memanggil dengan urutan Tidak, Ya lalu membalik hasil), tombol SALIN menyalin path.

- 2026-12-19 (0.1.31 Beta, tahap 0 identitas FIFA Street): TERUKUR: `kImageSha1` di `native/game_files.cpp` tidak berisi nilai tetap; CMake menghitungnya dari XBE (`CMakeLists.txt` baris 43-44), jadi file itu tidak diubah. Diganti: config/game.toml (title 0x45410072, SHA-1 739a2fdb...), src/common/game_info.cpp (judul), build.yml (XBE_SHA1, APK_NAME FifaStreet.apk, nama artifact, judul rilis), README, build.bat, build.sh, CMakeLists (komentar), settings.gradle, strings.xml values dan values-in (start_title, storage_text), ATURAN_AI.md aturan 4, CLAUDE.md.
  BELUM: 0b `RELEASE_REPO` dan `defaultGithubRepo` (app/build.gradle) masih PrdnID/NSV3-Android (nama repo FIFA belum diberikan; hati-hati, rilis otomatis akan masuk ke repo NBA). 0c ci/default.xbe.enc dan default.xbe.enc masih NBA (butuh default.xbe FIFA dan XBE_KEY; workflow akan gagal di cek SHA-1 sampai diganti, itu benar). 0d package Recomp.PrdnID.NbaStreetV3 dan folder PrdnID/NbaStreetV3 sengaja TIDAK diganti sampai pengguna memutuskan. 0e ikon launcher dan assets/street/bg_*.jpg masih gambar NBA (butuh gambar dari pengguna). Teks `.missing` di game_info.cpp masih menyebut folder `NFS` (belum diverifikasi, tahap 4a).
  Sisa penanda NBA di kode (alamat, hook, nba_art.py, kelas NbaStreetV3Activity) adalah tahap 1, belum disentuh. Belum dikompilasi, belum diuji.

- 2026-12-19 (0.1.32 Beta, tahap 0 selesai): TERUKUR: default.xbe unggahan SHA-1 739a2fdb... dan title 0x45410072 cocok. ci/default.xbe.enc dibuat ulang dengan key BARU (openssl aes-256-cbc pbkdf2 iter 200000; uji dekripsi balik SHA-1 cocok); secret XBE_KEY di GitHub WAJIB diganti ke key itu (file `default.xbe.enc` di root sama isinya). Keputusan: package dan folder data tetap NbaStreetV3 (0d); RELEASE_REPO dan defaultGithubRepo = PrdnID/FifaStreet-Android (nama usulan saya, bukan dari pengguna); langkah rilis kini dilewati dengan peringatan bila repo belum ada. Ikon dan bg_start.jpg sementara. bg_import/bg_message/bg_street/dlg_access_id/import_fill sudah tidak dipakai kode StreetScreen (lihat 0.1.27) dan masih bergambar NBA: hapus manual. Belum diverifikasi: workflow lolos cek SHA-1 (belum dijalankan), build APK.

- 2026-12-19 (0.1.33 Beta, 0d: package diganti atas permintaan pengguna): TERUKUR dengan grep: tidak ada sisa `nbastreetv3` (kapital apa pun) di luar CATATAN_BUG.md dan CHANGELOG.md (riwayat dibiarkan). Diganti lewat sed seragam: NbaStreetV3Activity -> FifaStreetActivity, NbaStreetV3 -> FifaStreet, nbastreetv3 -> fifastreet di app/, native/, src/, sdk/runtime/kernel/files.cpp, CMakeLists.txt, build.sh, ATURAN_AI.md, CLAUDE.md, ROADMAP.md. Folder Java dipindah ke app/src/main/java/Recomp/PrdnID/FifaStreet; nama JNI kini Java_Recomp_PrdnID_FifaStreet_FifaStreetActivity_*. StreetDialog.java dan GlassDialog.java tidak ikut dipindah (hanya disebut di komentar). HAPUS.txt memuat folder Java lama dan 5 gambar NBA. Konsekuensi: aplikasi baru terpisah dari aplikasi NBA; save, log, pengaturan lama tidak pindah; folder di HP kini PrdnID/FifaStreet. Belum dikompilasi dan belum diuji: risiko nama JNI atau import yang terlewat (bila build gagal, kirim lognya).

- 2026-12-19 (0.1.34 Beta): nama zip jadi `Street.zip` atas permintaan pengguna. TERUKUR: `ekstrak.yml` hanya memicu bila `Street.zip` di-push (paths, cek keberadaan, unzip, rm, pesan commit). Karena ekstrak.yml ada di .github/ dan ekstrak melewati .github/ di zip, file itu WAJIB di-commit manual; sebelum itu, zip bernama Street.zip tidak memicu ekstrak. Tidak ada perubahan perilaku aplikasi.

- 2026-12-19 (0.1.35 Beta): atas permintaan pengguna, workflow dikirim di ROOT zip (`ekstrak.yml`, `build.yml`) agar ikut terekstrak; pengguna memindahkannya ke `.github/workflows/`. Isinya sama dengan salinan di .github/workflows/ repo kerja. Tidak ada perubahan perilaku aplikasi.

- 2026-12-24 (0.1.52, permintaan pengguna: aktifkan getar): TERUKUR (disassembly XBE FIFA): XInputSetState 0x27047F, dipanggil dari fungsi 0x1579F0; saat bergetar motor = 0x3FDC + tambahan (minimal amplitudo sekitar 63/255), bisa dinolkan oleh kondisi di fungsi itu. DUGAAN: VERY LIGHT 12% terlalu lemah untuk terasa. Perubahan: persen {0,45,60,80,100}, minimum {0,50,80,120,170}. Belum dikompilasi, belum diuji di HP. Bila STRONG tetap diam: cek VIBRATION di menu kontrol game, lalu catat apakah input::Rumble dipanggil.

- 2026-12-24 (0.1.53, permintaan pengguna): bagian match native/touch.cpp disalin dari FIFA Street 2 0.3.4 (tombol tersembunyi, skin wl_*, sprint otomatis, geser Y; kMatchVersion 17). Tidak dibawa: hapus SKIP film, hapus MATCH ROLE. Belum dikompilasi, belum diuji di HP. Gestur dan alamat penguasaan bola perlu diverifikasi di game.

- 2026-12-24 (0.1.54, permintaan pengguna): bawaan res_level = kResNative, aspect_ratio = 0; graphics_quality sudah ORIGINAL. Tema CUSTOM dimatikan (menu.cpp, touch.cpp). Belum dikompilasi.

- 0.1.55: TERUKUR (disassembly default.xbe): pengisi meter 0xF7440, pembaca 0xF74C0, nilai penuh 255. BELUM diverifikasi: build APK dan tes di HP. DUGAAN: tim pengguna = 0 (HOME).

- 0.1.56: DUGAAN: kombo B + LT + RT. TERUKUR: perintah aktivasi 0x28A90 dipicu event 0x33 (handler 0x1473B1, pengirim 0x5C7B6, disiapkan di 0x5C6A4 bila meter penuh). Tombol pemicunya belum ditemukan.

- 0.1.57: kombo Gamebreaker = LT + B (dari pengguna), menggantikan B + LT + RT. Belum dites di APK.

- 0.1.1: versi direset dari 0.1.57 (permintaan pengguna), label Beta dihapus, repo rilis PrdnID/Street-Android. Workflow baru: salinan build.yml di root zip. Belum dites di GitHub Actions.
