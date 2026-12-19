"""Gambar SEMENTARA FIFA Street (teks polos, tanpa logo resmi): latar layar awal dan ikon launcher.
Ganti dengan artwork final di tahap 9c. Jalankan dari root repo: python tools/fifa_placeholder_art.py"""
from PIL import Image, ImageDraw, ImageFont
import os
FONT = "/usr/share/fonts/truetype/google-fonts/Poppins-Bold.ttf"
if not os.path.exists(FONT):
    FONT = "DejaVuSans-Bold.ttf"
RES = "app/src/main/res"

def gradient(w, h, top, bottom):
    im = Image.new("RGB", (w, h))
    d = ImageDraw.Draw(im)
    for y in range(h):
        t = y / (h - 1)
        d.line([(0, y), (w, y)], fill=tuple(int(top[i] + (bottom[i] - top[i]) * t) for i in range(3)))
    return im

def centered(d, text, size, cx, cy, fill):
    f = ImageFont.truetype(FONT, size)
    b = d.textbbox((0, 0), text, font=f)
    d.text((cx - (b[0] + b[2]) / 2, cy - (b[1] + b[3]) / 2), text, font=f, fill=fill)

# latar layar awal
w, h = 1492, 672
bg = gradient(w, h, (14, 40, 26), (28, 92, 48))
d = ImageDraw.Draw(bg)
line = (230, 240, 232)
d.rectangle([60, 330, w - 60, h - 40], outline=line, width=4)
d.line([(w // 2, 330), (w // 2, h - 40)], fill=line, width=4)
d.ellipse([w // 2 - 70, 420, w // 2 + 70, 560], outline=line, width=4)
centered(d, "FIFA STREET", 150, w // 2 + 4, 170 + 4, (0, 0, 0))
centered(d, "FIFA STREET", 150, w // 2, 170, (255, 255, 255))
bg.save("app/src/main/assets/street/bg_start.jpg", quality=90)

# ikon launcher (adaptif 432: latar + depan; zona aman tengah 66%)
art = gradient(432, 432, (14, 40, 26), (28, 92, 48))
art.save(f"{RES}/drawable-nodpi/ic_launcher_art.png")
fg = Image.new("RGBA", (432, 432), (0, 0, 0, 0))
fd = ImageDraw.Draw(fg)
centered(fd, "FIFA", 96, 216, 190, (255, 255, 255, 255))
centered(fd, "STREET", 62, 216, 262, (255, 210, 60, 255))
fg.save(f"{RES}/drawable-nodpi/ic_launcher_fg.png")
full = art.convert("RGBA")
full.alpha_composite(fg)
for dens, s in (("mdpi", 48), ("hdpi", 72), ("xhdpi", 96), ("xxhdpi", 144), ("xxxhdpi", 192)):
    full.resize((s, s), Image.LANCZOS).save(f"{RES}/mipmap-{dens}/ic_launcher.png")
