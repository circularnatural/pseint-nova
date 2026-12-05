#!/usr/bin/env python3
"""Genera los iconos planos de menus y del editor de diagramas en imgs-hd.

Uso: python3 iconos_nova.py src/bin
Grilla de 24x24, mismos colores que la barra principal (UiDarken los aclara en oscuro).
Tambien arma la barra de figuras (shapes.png) con los dibujos de imgs-hd/inst.
"""
import glob
import os
import sys

from PIL import Image, ImageDraw, ImageFont

TINTA, AZUL, VERDE, ROJO, AMBAR, BLANCO = "#334155", "#2563EB", "#16A34A", "#DC2626", "#F59E0B", "#FFFFFF"
K = 40  # pixeles por unidad de grilla (se reduce al guardar)


class Lienzo:
    def __init__(self):
        self.im = Image.new("RGBA", (24 * K, 24 * K))
        self.d = ImageDraw.Draw(self.im)

    def linea(self, color, *v, w=2.0, cerrar=False):
        p = [(v[i] * K, v[i + 1] * K) for i in range(0, len(v), 2)]
        if cerrar:
            p += p[:2]
        self.d.line(p, fill=color, width=int(w * K), joint="curve")
        r = w * K / 2
        for x, y in p:
            self.d.ellipse((x - r, y - r, x + r, y + r), fill=color)

    def forma(self, color, *v, w=2.0):
        self.linea(color, *v, w=w, cerrar=True)

    def relleno(self, color, *v):
        self.d.polygon([(v[i] * K, v[i + 1] * K) for i in range(0, len(v), 2)], fill=color)
        self.linea(color, *v, w=1.5, cerrar=True)

    def circulo(self, color, x, y, r, w=2.0):
        e = r + w / 2
        self.d.ellipse(((x - e) * K, (y - e) * K, (x + e) * K, (y + e) * K), outline=color, width=int(w * K))

    def punto(self, color, x, y, r):
        self.d.ellipse(((x - r) * K, (y - r) * K, (x + r) * K, (y + r) * K), fill=color)

    def arco(self, color, x, y, r, desde, hasta, w=2.0):
        e = r + w / 2
        self.d.arc(((x - e) * K, (y - e) * K, (x + e) * K, (y + e) * K), desde, hasta, fill=color, width=int(w * K))


def hoja(c, color=TINTA):
    c.forma(color, 6, 3, 14, 3, 19, 8, 19, 21, 6, 21)
    c.linea(color, 14, 3, 14, 8, 19, 8)


def disco(c):
    c.forma(TINTA, 4, 4, 16, 4, 20, 8, 20, 20, 4, 20)
    c.linea(TINTA, 8, 4, 8, 9, 15, 9, 15, 4)
    c.linea(TINTA, 7, 20, 7, 13, 17, 13, 17, 20)


def lupa(c):
    c.circulo(TINTA, 10, 10, 6)
    c.linea(TINTA, 14.5, 14.5, 20, 20, w=2.5)


def globo(c):
    c.forma(TINTA, 3, 4, 21, 4, 21, 17, 11, 17, 6, 21, 6, 17, 3, 17)


def nuevo(c):
    hoja(c)
    c.linea(AZUL, 9, 15, 16, 15)
    c.linea(AZUL, 12.5, 11.5, 12.5, 18.5)


def abrir(c):
    c.forma(AMBAR, 3, 6, 9, 6, 11, 8, 20, 8, 20, 19, 3, 19)
    c.linea(AMBAR, 3, 11, 20, 11)


def guardar_como(c):
    disco(c)
    c.punto(BLANCO, 18, 18, 5.5)
    c.linea(AZUL, 15, 21, 16, 17.5, 20.5, 13, 22.5, 15, 18.5, 20, 15, 21, w=1.8)


def deshacer(c):
    c.linea(AZUL, 9, 5, 4, 10, 9, 15)
    c.linea(AZUL, 4, 10, 14, 10)
    c.arco(AZUL, 14, 15, 5, -90, 90)
    c.linea(AZUL, 14, 20, 10, 20)


def rehacer(c):
    c.linea(AZUL, 15, 5, 20, 10, 15, 15)
    c.linea(AZUL, 20, 10, 10, 10)
    c.arco(AZUL, 10, 15, 5, 90, 270)
    c.linea(AZUL, 10, 20, 14, 20)


def cortar(c):
    c.circulo(TINTA, 6.5, 18, 3)
    c.circulo(TINTA, 17.5, 18, 3)
    c.linea(TINTA, 8.5, 15.8, 17, 4)
    c.linea(TINTA, 15.5, 15.8, 7, 4)


def copiar(c):
    c.forma(TINTA, 9, 8, 20, 8, 20, 21, 9, 21)
    c.linea(TINTA, 5, 16, 4, 16, 4, 3, 15, 3, 15, 4.5)


def pegar(c):
    c.linea(TINTA, 9, 5, 5, 5, 5, 21, 19, 21, 19, 5, 15, 5)
    c.forma(TINTA, 9, 3, 15, 3, 15, 7, 9, 7)
    c.linea(AZUL, 8.5, 12, 15.5, 12)
    c.linea(AZUL, 8.5, 16, 15.5, 16)


def duplicar(c):
    copiar(c)
    c.linea(AZUL, 11.5, 14.5, 17.5, 14.5)
    c.linea(AZUL, 14.5, 11.5, 14.5, 17.5)


def eliminar(c):
    c.linea(ROJO, 4, 6, 20, 6)
    c.linea(ROJO, 9, 6, 9, 3.5, 15, 3.5, 15, 6)
    c.linea(ROJO, 6, 6, 7, 21, 17, 21, 18, 6)
    c.linea(ROJO, 10, 10, 10, 17)
    c.linea(ROJO, 14, 10, 14, 17)


def indentar(c):
    for y, x in ((5, 4), (10, 12), (14, 12), (19, 4)):
        c.linea(TINTA, x, y, 20, y)
    c.linea(AZUL, 4, 9, 7.5, 12, 4, 15)


def comentar(c):
    globo(c)
    c.linea(VERDE, 8.5, 14, 11, 7)
    c.linea(VERDE, 13, 14, 15.5, 7)


def descomentar(c):
    comentar(c)
    c.linea(ROJO, 3, 21, 21, 3, w=2.2)


def buscar(c):
    lupa(c)


def anterior(c):
    lupa(c)
    c.linea(AZUL, 12.5, 7.5, 9, 10, 12.5, 12.5)


def siguiente(c):
    lupa(c)
    c.linea(AZUL, 8, 7.5, 11.5, 10, 8, 12.5)


def reemplazar(c):
    c.linea(TINTA, 4, 8, 18, 8)
    c.linea(TINTA, 14, 4, 18, 8, 14, 12)
    c.linea(AZUL, 20, 16, 6, 16)
    c.linea(AZUL, 10, 12, 6, 16, 10, 20)


def ejecutar(c):
    c.relleno(VERDE, 7, 4, 20, 12, 7, 20)


def pasos(c):
    c.relleno(VERDE, 4, 5, 13, 12, 4, 19)
    c.linea(VERDE, 18, 5, 18, 19, w=3)


def flujo(c):
    c.forma(AZUL, 8, 2.5, 16, 2.5, 16, 7.5, 8, 7.5)
    c.linea(TINTA, 12, 7.5, 12, 10.5)
    c.forma(AZUL, 12, 10.5, 18, 15, 12, 19.5, 6, 15)
    c.linea(TINTA, 18, 15, 21, 15, 21, 21.5)
    c.linea(TINTA, 12, 19.5, 12, 21.5)


def ayuda(c):
    c.circulo(AZUL, 12, 12, 9)
    c.arco(AZUL, 12, 9.5, 3, 180, 45)
    c.linea(AZUL, 14.1, 11.6, 12, 13.5, 12, 14.5)
    c.punto(AZUL, 12, 17.5, 1.4)


def acerca_de(c):
    c.circulo(AZUL, 12, 12, 9)
    c.linea(AZUL, 12, 11, 12, 17)
    c.punto(AZUL, 12, 7.5, 1.5)


def referencia(c):
    c.linea(TINTA, 12, 6, 9, 4, 3, 4, 3, 19, 9, 19, 12, 21, 15, 19, 21, 19, 21, 4, 15, 4, 12, 6, 12, 21)
    c.linea(AZUL, 6, 9, 9, 9)
    c.linea(AZUL, 15, 9, 18, 9)


def ejemplos(c):
    abrir(c)
    c.relleno(VERDE, 10, 13, 15, 15, 10, 17)


def updates(c):
    c.arco(AZUL, 12, 12, 8, -30, 230)
    c.linea(AZUL, 20, 3.5, 19, 8.5, 14, 7.5)


def verificar(c):
    c.circulo(VERDE, 12, 12, 9)
    c.linea(VERDE, 7.5, 12.5, 10.5, 15.5, 16.5, 9, w=2.4)


def subtitles(c):
    globo(c)
    c.linea(AZUL, 7, 8.5, 17, 8.5)
    c.linea(AZUL, 7, 12.5, 13, 12.5)


def input_(c):
    c.forma(TINTA, 3, 7, 21, 7, 21, 18, 3, 18)
    c.linea(AZUL, 7, 10, 7, 15)
    c.linea(TINTA, 10, 15, 17, 15)


def fuentes(c):
    c.linea(TINTA, 3, 19, 9, 5, 15, 19)
    c.linea(TINTA, 5.5, 14, 12.5, 14)
    c.circulo(AZUL, 18, 16, 3)
    c.linea(AZUL, 21, 12.5, 21, 19)


def lenguaje(c):
    for y, x in ((6, 15), (12, 8), (18, 13)):
        c.linea(TINTA, 3, y, 21, y)
        c.punto(BLANCO, x, y, 3)
        c.circulo(AZUL, x, y, 2.4)


def imprimir(c):
    c.linea(TINTA, 7, 9, 7, 3, 17, 3, 17, 9)
    c.linea(TINTA, 7, 18, 3, 18, 3, 9, 21, 9, 21, 18, 17, 18)
    c.forma(AZUL, 7, 14, 17, 14, 17, 21, 7, 21)


def html(c):
    hoja(c)
    c.linea(AZUL, 10.5, 12, 8.5, 14.5, 10.5, 17)
    c.linea(AZUL, 14.5, 12, 16.5, 14.5, 14.5, 17)


def exp_cpp03(c):
    hoja(c)
    c.arco(AZUL, 11, 15, 3, 50, 310)
    c.linea(AZUL, 15, 13.5, 15, 16.5, w=1.5)
    c.linea(AZUL, 13.5, 15, 16.5, 15, w=1.5)


def salir(c):
    c.linea(TINTA, 13, 4, 4, 4, 4, 20, 13, 20)
    c.linea(ROJO, 10, 12, 20, 12)
    c.linea(ROJO, 16.5, 8, 20.5, 12, 16.5, 16)


def cerrar(c):
    c.linea(ROJO, 6, 6, 18, 18, w=2.6)
    c.linea(ROJO, 18, 6, 6, 18, w=2.6)


def seleccionar(c):
    for x, y, dx, dy in ((4, 4, 1, 1), (20, 4, -1, 1), (4, 20, 1, -1), (20, 20, -1, -1)):
        c.linea(TINTA, x, y + 4 * dy, x, y, x + 4 * dx, y)
    c.forma(AZUL, 9, 9, 15, 9, 15, 15, 9, 15)


def arriba(c):
    c.linea(AZUL, 12, 20, 12, 5)
    c.linea(AZUL, 6, 11, 12, 5, 18, 11)


def abajo(c):
    c.linea(AZUL, 12, 4, 12, 19)
    c.linea(AZUL, 6, 13, 12, 19, 18, 13)


# --- barra de la ventana de ayuda ---
def indice_lateral(c):
    c.forma(TINTA, 3, 4, 21, 4, 21, 20, 3, 20)
    c.linea(TINTA, 10, 4, 10, 20)
    for y in (8, 12, 16):
        c.linea(AZUL, 5.5, y, 7.5, y)


def inicio(c):
    c.linea(TINTA, 3, 11.5, 12, 4, 21, 11.5)
    c.linea(TINTA, 6, 10, 6, 20, 18, 20, 18, 10)
    c.forma(AZUL, 10, 14, 14, 14, 14, 20, 10, 20)


def atras(c):
    c.linea(AZUL, 20, 12, 5, 12)
    c.linea(AZUL, 11, 6, 5, 12, 11, 18)


def adelante(c):
    c.linea(AZUL, 4, 12, 19, 12)
    c.linea(AZUL, 13, 6, 19, 12, 13, 18)


def fijar(c):
    c.forma(AZUL, 9, 3, 15, 3, 14.5, 10, 17.5, 14, 6.5, 14, 9.5, 10)
    c.linea(TINTA, 12, 14, 12, 21)


AYUDA = dict(
    tree=indice_lateral, indice=inicio, anterior=atras, siguiente=adelante, atop=fijar,
    copiar=copiar, buscar=lupa,
)


# --- barra del editor de diagramas ---
def sub(c):
    c.forma(AZUL, 3, 3, 14, 3, 14, 9, 3, 9)
    c.linea(TINTA, 8.5, 9, 8.5, 17.5, 11, 17.5)
    c.forma(TINTA, 11, 14, 21, 14, 21, 21, 11, 21)


def zoom(c):
    lupa(c)
    c.linea(AZUL, 7, 10, 13, 10)
    c.linea(AZUL, 10, 7, 10, 13)


def fullscreen(c):
    for x, y, dx, dy in ((4, 4, 1, 1), (20, 4, -1, 1), (4, 20, 1, -1), (20, 20, -1, -1)):
        c.linea(TINTA, x, y + 5 * dy, x, y, x + 5 * dx, y)
        c.linea(AZUL, x + 1 * dx, y + 1 * dy, x + 5 * dx, y + 5 * dy)


def style(c):
    c.forma(AZUL, 3, 3, 21, 3, 21, 21, 3, 21)
    c.linea(TINTA, 3, 9, 21, 9)
    c.linea(TINTA, 3, 9, 12, 15, 21, 9)
    c.linea(TINTA, 12, 15, 12, 21)


def crop(c):
    c.linea(TINTA, 3, 7, 21, 7)
    c.linea(TINTA, 3, 12, 16, 12)
    for x in (5, 10, 15):
        c.punto(AZUL, x, 18, 1.8)


def colors(c):
    c.circulo(TINTA, 12, 12, 9)
    for x, y, col in ((8, 9, ROJO), (15, 8, AMBAR), (16.5, 14, VERDE), (9, 15.5, AZUL)):
        c.punto(col, x, y, 2.2)


MENU = dict(
    abajo=abajo, abrir=abrir, acerca_de=acerca_de, anterior=anterior, arriba=arriba, ayuda=ayuda,
    buscar=buscar, cerrar=cerrar, comentar=comentar, copiar=copiar, cortar=cortar,
    descomentar=descomentar, deshacer=deshacer, duplicar=duplicar, ejecutar=ejecutar,
    ejemplos=ejemplos, eliminar=eliminar, exp_cpp03=exp_cpp03, flujo=flujo, fuentes=fuentes,
    guardar=disco, guardar_como=guardar_como, html=html, imprimir=imprimir, indentar=indentar,
    input=input_, lenguaje=lenguaje, nuevo=nuevo, pasos=pasos, pegar=pegar,
    reemplazar=reemplazar, referencia=referencia, rehacer=rehacer, salir=salir,
    seleccionar=seleccionar, siguiente=siguiente, subtitles=subtitles, updates=updates,
    verificar=verificar,
)
DIAGRAMA = dict(
    sub=sub, save=disco, zoom=zoom, fullscreen=fullscreen, style=style, comments=comentar,
    crop=crop, colors=colors, run=ejecutar, debug=pasos, help=ayuda, close=cerrar,
)


def guardar_png(dibujo, lado, ruta):
    c = Lienzo()
    dibujo(c)
    c.im.resize((lado, lado), Image.LANCZOS).save(ruta)


def barra_figuras(hd, lado):
    """Nueve celdas de arriba hacia abajo, en el orden de ShapesBar::ProcessMouse."""
    W, H = 544, 2048
    celda = H / 9
    barra = Image.new("RGBA", (W, H))
    nombres = [None, "asignar", "escribir", "leer", "si", "segun", "mientras", "repetir", "para"]
    for i, nombre in enumerate(nombres):
        if nombre:
            fig = Image.open(f"{hd}/inst/52/{nombre}.png").convert("RGBA")
        else:  # comentario: no tiene boton en la ventana principal
            fig = Image.new("RGBA", (680, 416))
            d = ImageDraw.Draw(fig)
            d.rounded_rectangle((60, 90, 620, 326), 30, fill=BLANCO, outline="#16A34A", width=18)
            for x in (150, 230):
                d.line((x, 270, x + 60, 146), fill="#16A34A", width=30)
            d.line((350, 208, 540, 208), fill="#94A3B8", width=30)
        f = min(W * 0.92 / fig.width, celda * 0.92 / fig.height)
        fig = fig.resize((int(fig.width * f), int(fig.height * f)), Image.LANCZOS)
        barra.alpha_composite(fig, ((W - fig.width) // 2, int(i * celda + (celda - fig.height) / 2)))
    barra.save(f"{hd}/flow/{lado}/shapes.png")
    px = barra.load()  # en oscuro las lineas y el texto sueltos se aclaran
    for y in range(H):
        for x in range(W):
            r, g, b, a = px[x, y]
            if r < 70 and g < 85 and b < 110:
                px[x, y] = (203, 213, 225, a)
            elif 90 < r < 180 and g < 70 and b < 70:
                px[x, y] = (252, 129, 129, a)
            elif i == 8 and y > 8 * celda and x < W * 0.38 and b > 150 and r < 90 and g < 130:
                px[x, y] = (125, 180, 255, a)  # i, 1, N del Para, sobre el fondo
    barra.save(f"{hd}/flow/{lado}/shapes_dark.png")


def barra_nassi(hd, lado):
    """Figuras de Nassi-Shneiderman, redibujadas al doble. Mismo orden de celdas que barra_figuras."""
    W, H = 544, 2048
    celda = H / 9
    barra = Image.new("RGBA", (W, H))
    d = ImageDraw.Draw(barra)
    grande, chica = (ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", n) for n in (60, 40))
    MARINO, ROJIZO = "#000080", "#800000"

    def caja(x0, y0, x1, y1, fondo, borde):
        d.rectangle((x0, y0, x1, y1), fill=fondo, outline=borde, width=5)

    def texto(x, y, s, color=MARINO, fuente=grande, ancla="mm"):
        d.text((x, y), s, font=fuente, fill=color, anchor=ancla)

    def flecha(x0, y0, x1, y1):
        d.line((x0, y0, x1, y1), fill="#0000FF", width=6)
        dx, dy = (1 if x1 > x0 else -1) * 22, (1 if y1 > y0 else -1) * 22
        d.polygon(((x1, y1), (x1 - dx, y1), (x1, y1 - dy)), fill="#0000FF")

    for i in range(9):
        y = int(i * celda)
        medio = y + celda / 2
        if i < 4:
            fondo, borde, s = (("#FFFFFF", "#808080", "// Bla..."), ("#FFFFD8", "#999900", "A\u2190B+i"),
                               ("#E6FFE6", "#009900", "Escribir ..."), ("#FFE6F0", "#CC0066", "Leer ..."))[i]
            caja(90, medio - 40, 454, medio + 40, fondo, borde)
            texto(272, medio, s, "#808080" if i == 0 else MARINO)
            if i == 2:
                flecha(420, medio - 30, 478, medio - 88)
            if i == 3:
                flecha(478, medio - 88, 420, medio - 30)
        elif i in (4, 5):
            caja(82, y + 30, 462, y + 134, "#D9E5F2", "#336090")
            caja(82, y + 134, 462, y + 200, "#FFFFFF", "#000000")
            if i == 4:
                d.line((82, y + 30, 282, y + 134, 462, y + 30), fill="#336090", width=5)
                d.line((282, y + 134, 282, y + 200), fill="#000000", width=5)
                texto(272, y + 66, "x")
                texto(116, y + 108, "Si", ROJIZO, chica)
                texto(430, y + 108, "No", ROJIZO, chica)
                for x in (182, 372):
                    texto(x, y + 158, "...")
            else:
                d.line((82, y + 30, 388, y + 134, 462, y + 30), fill="#336090", width=5)
                for x in (156, 232, 388):
                    d.line((x, y + 134, x, y + 200), fill="#000000", width=5)
                texto(326, y + 66, "x")
                for x, s in ((119, "1"), (194, "2"), (256, "3")):
                    texto(x, y + 112, s, MARINO, chica)
                texto(428, y + 112, "...", ROJIZO, chica)
                for x in (119, 194, 300, 424):
                    texto(x, y + 158, "...")
        else:
            fondo, borde, s = (("#F2CCFF", "#A000C0", "Mientras ..."), ("#CCB3FF", "#400099", "Hasta que..."),
                               ("#F2CCFF", "#A000C0", "Para ..."))[i - 6]
            caja(82, y + 30, 462, y + 190, fondo, borde)
            if i == 7:
                caja(154, y + 30, 462, y + 108, "#FFFFFF", "#000000")
                texto(272, y + 150, s)
            else:
                caja(154, y + 108, 462, y + 190, "#FFFFFF", "#000000")
                texto(96, y + 68, s, ancla="lm")
    barra.save(f"{hd}/flow/{lado}/shapes_ns.png")


def barra_alternativa(hd, lado):
    """Entrada y salida "alternativas": la barra clasica con las celdas de Escribir y Leer cambiadas."""
    for sufijo, flecha_color, linea in (("", "#1E40AF", "#1E293B"), ("_dark", "#7DB4FF", "#CBD5E1")):
        barra = Image.open(f"{hd}/flow/{lado}/shapes{sufijo}.png").convert("RGBA")
        celda = barra.height / 9
        fuente = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 46)
        for i, s in ((2, "'Hola !'"), (3, "Dato1")):
            y = int(i * celda)
            barra.paste((0, 0, 0, 0), (0, y, barra.width, int((i + 1) * celda)))
            d = ImageDraw.Draw(barra)
            d.line((272, y + 12, 272, y + 215), fill="#991B1B", width=7)
            if i == 2:  # pantalla: punta a la izquierda, redondeada a la derecha
                forma = [(110, y + 114), (160, y + 64), (390, y + 64), (428, y + 80), (440, y + 114),
                         (428, y + 148), (390, y + 164), (160, y + 164)]
            else:  # ingreso manual: borde superior inclinado
                forma = [(120, y + 92), (424, y + 56), (424, y + 164), (120, y + 164)]
            d.polygon(forma, fill=BLANCO)
            d.line(forma + forma[:2], fill=linea, width=7, joint="curve")
            d.text((272, y + 116), s, font=fuente, fill="#1D4ED8", anchor="mm")
            punta, cola = ((482, y + 24), (428, y + 78)) if i == 2 else ((428, y + 78), (482, y + 24))
            d.line((cola, punta), fill=flecha_color, width=8)
            dx, dy = (26 if punta[0] > cola[0] else -26), (26 if punta[1] > cola[1] else -26)
            d.polygon((punta, (punta[0] - dx, punta[1]), (punta[0], punta[1] - dy)), fill=flecha_color)
        barra.save(f"{hd}/flow/{lado}/shapes_alt{sufijo}.png")


def pestana(hd, lado):
    """Pestana cerrada de la barra de figuras, como "Comandos y Estructuras" de la ventana principal."""
    W, H = 136, 1100
    fuente = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 66)
    for sufijo, tinta in (("", "#1E293B"), ("_dark", "#F1F5F9")):
        im = Image.new("RGBA", (W, H))
        d = ImageDraw.Draw(im)
        d.line((68, 14, 122, 68, 68, 122, 14, 68, 68, 14, 122, 68), fill=AMBAR, width=15, joint="curve")
        texto = Image.new("RGBA", (H - 170, W))
        ImageDraw.Draw(texto).text((0, W // 2), "Comandos y Estructuras", font=fuente, fill=tinta, anchor="lm")
        im.alpha_composite(texto.rotate(-90, expand=True), (0, 170))
        im.save(f"{hd}/flow/{lado}/commands{sufijo}.png")


def ayuda_rapida(c):  # boton de la barra: panel inferior con un signo de pregunta
    c.forma(TINTA, 3, 4, 21, 4, 21, 20, 3, 20)
    c.linea(TINTA, 3, 13, 21, 13)
    c.arco(AZUL, 12, 7.5, 1.8, 180, 90, w=1.8)
    c.punto(AZUL, 12, 11.3, 0.9)
    c.linea(AMBAR, 7, 16.5, 17, 16.5)


def main(app):
    hd = os.path.join(app, "imgs-hd")
    for carpeta, lado in (("16", 64), ("24", 96)):
        for nombre, dibujo in MENU.items():
            guardar_png(dibujo, lado, f"{hd}/menu/{carpeta}/{nombre}.png")
    for carpeta, lado in (("20", 80), ("30", 120)):
        for nombre, dibujo in AYUDA.items():
            guardar_png(dibujo, lado, f"{hd}/ayuda/{carpeta}/{nombre}.png")
    for carpeta, lado in (("24", 192), ("32", 256)):
        guardar_png(ayuda_rapida, lado, f"{hd}/tools/{carpeta}/ayuda_rapida.png")
        guardar_png(ayuda_rapida, int(carpeta), f"{app}/imgs/tools/{carpeta}/ayuda_rapida.png")
    for carpeta in ("24", "32"):
        for nombre, dibujo in DIAGRAMA.items():
            guardar_png(dibujo, 128, f"{hd}/flow/{carpeta}/tb_{nombre}.png")
        barra_figuras(hd, carpeta)
        barra_nassi(hd, carpeta)
        barra_alternativa(hd, carpeta)
        pestana(hd, carpeta)
    faltan = {os.path.basename(f)[:-4] for f in glob.glob(f"{hd}/menu/*/*.png")} - set(MENU)
    if faltan:
        sys.exit(f"iconos de menu sin redibujar: {sorted(faltan)}")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "src/bin")
