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
for n in (16, 32, 48, 64, 128):
    for folder in ("imgs", "imgs-hd"):
        im.resize((n, n), Image.LANCZOS).save(f"{app}/{folder}/icon{n}.png")
im.resize((256, 256), Image.LANCZOS).save(f"{app}/icono.png")

# Panel de variables: proceso y subproceso (los originales son dibujos chicos ampliados)
for name, text, color in (("proc", "Pro", (29, 78, 216)), ("sub", "Sub", (109, 40, 217))):
    for folder, n in (("16", 64), ("24", 96)):
        b = Image.new("RGBA", (384, 384))
        bd = ImageDraw.Draw(b)
        bd.rounded_rectangle((8, 8, 376, 376), 72, fill=color)
        bd.text((192, 192), text, font=ImageFont.truetype("DejaVuSans-Bold.ttf", 164), fill=(255, 255, 255), anchor="mm")
        b.resize((n, n), Image.LANCZOS).save(f"{app}/imgs-hd/vars/{folder}/{name}.png")

# Panel de variables: una etiqueta por tipo posible; "_def" (tipo declarado) lleva borde blanco
def etiqueta(draw_fn, colors, name, border=False):
    b = Image.new("RGBA", (384, 384))
    mask = Image.new("L", (384, 384))
    ImageDraw.Draw(mask).rounded_rectangle((8, 8, 376, 376), 72, fill=255)
    fill = Image.new("RGBA", (384, 384), colors[0])
    if len(colors) > 1:  # tipo ambiguo: dos colores en diagonal
        ImageDraw.Draw(fill).polygon([(384, 0), (384, 384), (0, 384)], fill=colors[1])
    b.paste(fill, (0, 0), mask)
    bd = ImageDraw.Draw(b)
    if border:
        bd.rounded_rectangle((18, 18, 366, 366), 64, outline="white", width=22)
    draw_fn(bd)
    for folder, n in (("16", 64), ("24", 96)):
        b.resize((n, n), Image.LANCZOS).save(f"{app}/imgs-hd/vars/{folder}/{name}.png")

def texto(*items):
    def f(bd):
        for t, x, y, size in items:
            bd.text((x, y), t, font=ImageFont.truetype("DejaVuSans-Bold.ttf", size), fill="white", anchor="mm")
    return f

ROJO, AMBAR, AZUL = (185, 28, 28), (180, 83, 9), (29, 78, 216)
for suf, border in (("", False), ("_def", True)):
    etiqueta(texto(("'A'", 192, 192, 160)), [ROJO], "car" + suf, border)
    etiqueta(texto(("42", 192, 192, 196)), [AMBAR], "num" + suf, border)
    etiqueta(texto(("V/F", 192, 192, 150)), [AZUL], "log" + suf, border)
etiqueta(texto(("42", 132, 128, 136), ("'A'", 244, 262, 120)), [AMBAR, ROJO], "car_num")
etiqueta(texto(("V/F", 142, 124, 112), ("'A'", 244, 262, 120)), [AZUL, ROJO], "log_car")
etiqueta(texto(("V/F", 142, 124, 112), ("42", 252, 262, 136)), [AZUL, AMBAR], "log_num")
etiqueta(texto(("?", 192, 192, 250)), [(71, 85, 105)], "desc")
def cruz(bd):
    for a, b in (((112, 112), (272, 272)), ((272, 112), (112, 272))):
        bd.line((a, b), fill="white", width=52)
etiqueta(cruz, [(220, 38, 38)], "error")

# Boton de la barra: mitad clara, mitad oscura (alternar tema)
t = Image.new("RGBA", (512, 512))
td = ImageDraw.Draw(t)
td.ellipse((56, 56, 456, 456), fill=(255, 255, 255))
td.pieslice((56, 56, 456, 456), 90, 270, fill=(245, 158, 11))
td.pieslice((56, 56, 456, 456), 270, 90, fill=(99, 102, 241))
td.ellipse((56, 56, 456, 456), outline=(100, 116, 139), width=24)
for folder, n in (("24", 192), ("32", 256)):
    t.resize((n, n), Image.LANCZOS).save(f"{app}/imgs-hd/tools/{folder}/tema.png")

# Botones de la barra: agrandar y achicar la letra del codigo
for nombre, mas in (("letra_mas", True), ("letra_menos", False)):
    t = Image.new("RGBA", (512, 512))
    td = ImageDraw.Draw(t)
    azul = (59, 130, 246)
    td.line(((48, 440), (176, 96), (304, 440)), fill=azul, width=52, joint="curve")
    td.line(((100, 316), (252, 316)), fill=azul, width=44)
    td.line(((316, 150), (468, 150)), fill=azul, width=48)
    if mas:
        td.line(((392, 74), (392, 226)), fill=azul, width=48)
    for carpeta in ("imgs", "imgs-hd"):
        for folder, n in (("24", 24 if carpeta == "imgs" else 192), ("32", 32 if carpeta == "imgs" else 256)):
            t.resize((n, n), Image.LANCZOS).save(f"{app}/{carpeta}/tools/{folder}/{nombre}.png")

# Boton de la barra: exportar el diagrama de flujo como imagen
t = Image.new("RGBA", (512, 512))
td = ImageDraw.Draw(t)
azul, verde = (59, 130, 246), (34, 197, 94)
td.rounded_rectangle((40, 48, 296, 192), radius=24, outline=azul, width=40)
td.line(((168, 192), (168, 296)), fill=azul, width=40)
td.polygon(((168, 280), (296, 372), (168, 464), (40, 372)), outline=azul, width=40)
td.line(((396, 216), (396, 396)), fill=verde, width=52)
td.line(((324, 332), (396, 408), (468, 332)), fill=verde, width=52, joint="curve")
td.line(((320, 468), (472, 468)), fill=verde, width=44)
for carpeta in ("imgs", "imgs-hd"):
    for folder, n in (("24", 24 if carpeta == "imgs" else 192), ("32", 32 if carpeta == "imgs" else 256)):
        t.resize((n, n), Image.LANCZOS).save(f"{app}/{carpeta}/tools/{folder}/exportar_flujo.png")
