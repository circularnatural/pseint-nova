"""Icono plano de PSeInt (dos bloques de diagrama de flujo). Uso: python3 icono.py <carpeta_app>"""
import sys
from PIL import Image, ImageDraw, ImageFont

S = 1024
im = Image.new("RGBA", (S, S))
d = ImageDraw.Draw(im)
d.rounded_rectangle((32, 32, S - 32, S - 32), 200, fill=(31, 41, 55))
font = ImageFont.truetype("DejaVuSans-Bold.ttf", 210)
for y, text in ((200, "PSe"), (590, "Int")):
    d.polygon([(260, y), (880, y), (764, y + 250), (144, y + 250)], fill=(248, 250, 252))
    d.text((512, y + 128), text, font=font, fill=(29, 78, 216), anchor="mm")
for y0, y1 in ((80, 200), (450, 590), (840, 950)):
    d.line((512, y0, 512, y1 - 40), fill=(248, 113, 113), width=36)
    d.polygon([(458, y1 - 58), (566, y1 - 58), (512, y1)], fill=(248, 113, 113))

app = sys.argv[1]
for n in (16, 32, 64, 128):
    for folder in ("imgs", "imgs-hd"):
        im.resize((n, n), Image.LANCZOS).save(f"{app}/{folder}/icon{n}.png")
im.resize((256, 256), Image.LANCZOS).save(f"{app}/icono.png")
