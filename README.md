<div align="center">

<img src="docs/img/banner.svg" width="100%" alt="PSeInt Nova: la misma esencia, con una interfaz renovada">

<br>

[![Descargar](https://img.shields.io/badge/Descargar-PSeInt%20Nova-7C3AED?style=for-the-badge)](#-descargar)
[![Tu primer algoritmo](https://img.shields.io/badge/Aprender-tu%20primer%20algoritmo-2563EB?style=for-the-badge)](docs/PRIMER-ALGORITMO.md)
[![Dejar tu opinión](https://img.shields.io/badge/Dejar-tu%20opini%C3%B3n-0891B2?style=for-the-badge)](https://github.com/circularnatural/pseint-nova/issues/new/choose)

![Versión](https://img.shields.io/badge/versi%C3%B3n-0.9.0-6C7BFF)
![Base](https://img.shields.io/badge/base-PSeInt%2020250314-3FBF7F)
![Licencia](https://img.shields.io/badge/licencia-GPL%20v2-555)

[Por qué nace](#-por-qué-nace) · [Qué cambia](#-qué-cambia) · [Descargar](#-descargar) · [Hacia dónde va](#-hacia-dónde-va) · [Participar](#-participar)

</div>

## 🌠 Por qué nace

Quería practicar ejercicios y aprender pseudocódigo. Al abrir PSeInt en mi computadora, todo se veía **muy chico y anticuado**: había que forzar la vista, y eso se interponía con lo importante, que era estudiar.

De ahí sale **PSeInt Nova**: la herramienta de siempre, con una interfaz **intuitiva, moderna y amigable**.

> [!NOTE]
> [PSeInt](https://pseint.sourceforge.net/) es obra de **Pablo Novara**: permite escribir algoritmos en español, ejecutarlos paso a paso y verlos como diagramas de flujo. Nova parte de la versión 20250314 y no es una versión oficial.

<div align="center">
<img src="docs/img/oscuro.png" width="880" alt="PSeInt Nova en tema oscuro, con un algoritmo que promedia notas">
</div>

## 🏠 Como en casa

**El funcionamiento de PSeInt se respeta al 100 %.** Si ya usabas la app original, no vas a encontrar todo cambiado de lugar: los extras de Nova viven aparte, en su propio menú **Nova**.

## ✨ Qué cambia

<table>
<tr>
<td width="50%" valign="top"><h3>🔍 Se lee mejor</h3>Interfaz escalable al 100, 125, 150 o 170 %, con zoom propio en los paneles.</td>
<td width="50%" valign="top"><h3>🌗 Claro u oscuro</h3>Dos temas, a un clic desde la barra.</td>
</tr>
<tr>
<td valign="top"><h3>🎨 Nítido</h3>Iconos nuevos en alta resolución, pensados para las pantallas actuales.</td>
<td valign="top"><h3>🧩 Rediseñado</h3>Editor de diagramas, ayuda, pantalla de inicio y "Acerca de".</td>
</tr>
</table>

Además, Nova guarda su configuración aparte (`~/.pseint/config-nova`): no pisa la de un PSeInt ya instalado.

<div align="center">
<img src="docs/img/claro.png" width="880" alt="PSeInt Nova en tema claro">
</div>

El menú **Nova** suma plantillas, formateo, ayuda con los errores, autoguardado y modo presentación: ver los [cambios de cada versión](CHANGELOG.md).

## 📦 Descargar

Entrá a [**la última versión**](https://github.com/circularnatural/pseint-nova/releases/latest) y bajá **un solo archivo**: el de tu computadora.

| Tengo... | Bajá el archivo que termina en | Estado |
|---|---|---|
| 💻 **PC o notebook con Windows** (la más común) | `windows-x64.zip` | Experimental: probada con Wine, todavía no en un Windows real |
| 📱 **Equipo Windows con procesador ARM** (Surface Pro / Laptop con Snapdragon y similares) | `windows-arm64.zip` | Experimental: todavía sin probar en un equipo |
| 🐧 **Linux** de 64 bits | `linux-x86_64.tar.gz` | Probada en Ubuntu y Debian |

> [!IMPORTANT]
> **No es una app para celulares:** no funciona en Android, iPad ni iPhone. "ARM" acá significa computadoras y tablets **con Windows**.
>
> ¿No sabés qué tiene tu Windows? Abrí **Configuración → Sistema → Información** y mirá "Tipo de sistema": si dice **x64**, es la primera fila; si dice **ARM**, la segunda. No hay versión para Windows de 32 bits.

**¿Y los otros archivos de la página?**

- `.sha256`: sirve para comprobar que la descarga no se dañó. **No hace falta bajarlo.**
- `Source code (zip)` y `Source code (tar.gz)`: son el código fuente, para programadores. **No traen el programa listo para usar.**

### Abrirlo en Windows

1. Clic derecho sobre el `.zip` → **Extraer todo**. (No lo abras desde adentro del zip.)
2. Entrá a la carpeta que se creó.
3. Doble clic en `wxPSeInt` (o `wxPSeInt.exe`).

El programa no está firmado: Windows puede mostrar una advertencia o directamente bloquearlo (Smart App Control). Si te pasa, contalo en un issue.

### Abrirlo en Linux

Descomprimilo (clic derecho → Extraer) y, en una terminal, desde la carpeta donde quedó:

```bash
./PSeInt-Nova-*-linux-x86_64/pseint-nova
```

Incluye wxWidgets; necesita GTK 3 y glibc 2.36 o posterior (Debian 12, Ubuntu 24.04 o más nuevos).

Es portable: no se instala. Para quitarlo, borrá la carpeta.

## 🎓 Empezá a programar

¿Nunca escribiste un algoritmo? La guía [**Tu primer algoritmo**](docs/PRIMER-ALGORITMO.md) te lleva de cero a un programa que decide si aprobaste, en pocos minutos.

## 🚀 Hacia dónde va

Son ideas, todavía sin fecha:

- [ ] Probar y pulir la versión para Windows.
- [ ] Retos y lecciones para practicar.
- [ ] Mensajes de error con sugerencias para corregirlos.
- [ ] Corrección de errores de tipeo en el editor.
- [ ] Más temas.

## 💬 Participar

Nova busca ser algo nuevo que sume, y ojalá **inspire otra forma de mejorar** el software con el que aprendemos. Sirve para cualquiera que se beneficie de una interfaz modernizada, y crece con lo que cuenten quienes la usan.

- **¿Algo se ve mal o falla?** [Abrí un issue](https://github.com/circularnatural/pseint-nova/issues/new/choose), con tu sistema y una captura si podés.
- **¿Tenés una idea?** También va como issue.
- **¿Querés meter mano?** Empezá por las [notas de desarrollo](docs/DESARROLLO.md). Se compila con `./build.sh` (requiere `libwxgtk3.2-dev`).

## 🤖 Cómo se hizo

PSeInt Nova fue creado con ayuda de **inteligencia artificial**, a partir del código libre de PSeInt.

## Créditos y licencia

PSeInt es obra de **Pablo Novara**. PSeInt Nova es un trabajo derivado de **Circular Natural**. Ambos se distribuyen bajo [GNU GPL v2](LICENSE).
