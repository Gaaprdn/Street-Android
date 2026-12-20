# ensure_symbols.py <game.toml> <host_symbols.txt>
# Kode host memakai SYM(Nama) untuk nama-nama di [symbols] dan [data]. xbe_symbols hanya menulis nama yang ada di
# database SDK; nama yang ditambahkan tangan untuk game ini (D3DDevice_Reset, SetPalette, BeginPush, ...) tidak
# ada di XBE baru. Skrip ini menambahkan nama yang hilang dengan nilai 0 ("tidak ada di image") supaya kode host
# tetap bisa dikompilasi. Nilai 0 berarti fungsi itu tidak dikenali dan harus dicari tangan untuk game ini.
import re, sys
# alamat yang dicari tangan di default.xbe FIFA Street (SHA-1 739a2fdb...); nilai 0 = tidak ada.
# Tahap 1 (0.1.36) mengosongkan tabel ini; tahap 3 (0.1.38) mengisinya lagi. Semua alamat NBA Street V3 dibuang (SetEG, SetPalette, Pause, BeginPush, EndPush, visibility test,
# IsBusy, FvfShader). Tahap 3 mengisi hanya dengan alamat yang sudah diverifikasi di XBE FIFA.
# Tahap 3 (0.1.38): semua alamat TERUKUR di XBE FIFA lewat disassembly (tools/xbe_tool.py), lihat CATATAN_BUG.md 0.1.38.
OVERRIDES = {
    'D3DDevice_BeginPush': 0x251B80,
    'D3DDevice_EndPush': 0x251BA0,
    'D3DDevice_SetPalette': 0x2539B0,
    'D3DDevice_BeginVisibilityTest': 0x253B00,
    'D3DDevice_EndVisibilityTest': 0x253BA0,
    'D3DDevice_GetVisibilityTestResult': 0x252C30,
    'D3DDevice_IsBusy': 0x253AD0,
    'D3D_FvfShader': 0x2638D0,
    'IDirectSoundBuffer_SetEG': 0x266D40,
    'IDirectSoundBuffer_Pause': 0x266DF4,
}
toml, names = sys.argv[1], sys.argv[2]
want = {}
for l in open(names, encoding='utf8'):
    l = l.strip()
    if not l or l.startswith('#'): continue
    sec, name = l.split()
    want.setdefault(sec, []).append(name)
lines = open(toml, encoding='utf8').read().split('\n')
have, cur = {}, None
for l in lines:
    m = re.match(r'\s*\[(\w+)\]\s*$', l)
    if m: cur = m.group(1); have.setdefault(cur, set()); continue
    k = re.match(r'\s*([A-Za-z_]\w*)\s*=', l)
    if k and cur: have[cur].add(k.group(1))
fixed = []
for i, l in enumerate(lines):
    m = re.match(r'(\s*)([A-Za-z_]\w*)(\s*=\s*)(0|0x0+)\s*(#.*)?$', l)
    if m and m.group(2) in OVERRIDES:
        lines[i] = '%s%s%s%s  # override tangan (ensure_symbols.py)' % (m.group(1), m.group(2), m.group(3), hex(OVERRIDES[m.group(2)]))
        fixed.append(m.group(2))
added = []
for sec, ns in want.items():
    miss = [n for n in ns if n not in have.get(sec, set())]
    if not miss: continue
    add = ['# ditambahkan ensure_symbols.py: tidak ditemukan di XBE ini (0)'] + [f'{n} = {hex(OVERRIDES[n]) if n in OVERRIDES else 0}' for n in miss]
    idx = next((i for i, l in enumerate(lines) if re.match(r'\s*\[%s\]\s*$' % sec, l)), None)
    if idx is None:
        lines += ['', f'[{sec}]'] + add
    else:
        end = next((i for i in range(idx + 1, len(lines)) if re.match(r'\s*\[', lines[i])), len(lines))
        lines[end:end] = add + ['']
    added += [(sec, n) for n in miss]
open(toml, 'w', encoding='utf8').write('\n'.join(lines))

# xbe_symbols menimpa config/game.toml, jadi [[hook]] ditaruh di tools/game_hooks.toml dan ditambahkan di sini.
import os
hp = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'game_hooks.toml')
if os.path.exists(hp):
    cur = open(toml, encoding='utf8').read()
    have_at = set(m.group(1).lower() for m in re.finditer(r'(?m)^\s*at\s*=\s*(0x[0-9A-Fa-f]+)', cur))
    blocks = re.split(r'(?m)^(?=\[\[hook\]\])', open(hp, encoding='utf8').read())
    add = []
    for b in blocks:
        if not b.startswith('[[hook]]'): continue
        m = re.search(r'(?m)^\s*at\s*=\s*(0x[0-9A-Fa-f]+)', b)
        if m and m.group(1).lower() not in have_at:
            add.append(b.rstrip() + '\n')
    if add:
        open(toml, 'a', encoding='utf8').write('\n# hook dari tools/game_hooks.toml\n' + '\n'.join(add))
    print('ensure_symbols: %d hook ditambahkan' % len(add))
print('ensure_symbols: %d nama ditambahkan, %d nilai 0 diganti override' % (len(added), len(fixed)))
for n in fixed: print('   (ganti 0)', n)
for s, n in added: print('  ', s, n)
