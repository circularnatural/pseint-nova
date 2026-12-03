<div align="center">

<img src="docs/img/banner.svg" width="100%" alt="PSeInt Nova: la misma esencia, con una interfaz renovada">

<br>

[![Descargar para Linux](https://img.shields.io/badge/Descargar-Linux-7C3AED?style=for-the-badge)](https://github.com/circularnatural/pseint-nova/releases/latest)
[![Descargar para Windows](https://img.shields.io/badge/Descargar-Windows-2563EB?style=for-the-badge)](https://github.com/circularnatural/pseint-nova/releases/latest)
[![Dejar tu opinión](https://img.shields.io/badge/Dejar-tu%20opini%C3%B3n-0891B2?style=for-the-badge)](https://github.com/circularnatural/pseint-nova/issues/new)

![Versión](https://img.shields.io/badge/versi%C3%B3n-0.8.0-6C7BFF)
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

## 📦 Descargar

Los paquetes están en [**Releases**](https://github.com/circularnatural/pseint-nova/releases).

| Sistema | Paquete | Estado |
|---|---|---|
| Linux x86_64 | `.tar.gz` portable | Versión 0.8.0, probada solo en Ubuntu 26.04 |
| Windows x64 | `.zip` portable | Versión 0.8.0, **experimental**: probada con Wine, todavía no en un Windows real |

Son portables: se descomprimen y se abren, sin instalar.

### Windows

1. Bajá `PSeInt-Nova-0.8.0-windows-x64.zip`.
2. Extraé **toda** la carpeta (clic derecho, "Extraer todo").
3. Abrí `wxPSeInt.exe`.

El programa no está firmado: Windows puede mostrar una advertencia o directamente bloquearlo (Smart App Control). Si te pasa, contalo en un issue.

### Linux

```bash
tar -xzf PSeInt-Nova-0.8.0-linux-x86_64.tar.gz
```

```bash
./PSeInt-Nova-0.8.0-linux-x86_64/pseint-nova
```

Incluye wxWidgets; necesita GTK 3 y glibc 2.38 o posterior. Para desinstalar, borrá la carpeta.

## 🚀 Hacia dónde va

Son ideas, todavía sin fecha:

- [ ] Probar y pulir la versión para Windows.
- [ ] Retos y lecciones para practicar.
- [ ] Mensajes de error con sugerencias para corregirlos.
- [ ] Corrección de errores de tipeo en el editor.
- [ ] Más temas.

## 💬 Participar

Nova busca ser algo nuevo que sume, y ojalá **inspire otra forma de mejorar** el software con el que aprendemos. Sirve para cualquiera que se beneficie de una interfaz modernizada, y crece con lo que cuenten quienes la usan.

- **¿Algo se ve mal o falla?** [Abrí un issue](https://github.com/circularnatural/pseint-nova/issues/new), con tu sistema y una captura si podés.
- **¿Tenés una idea?** También va como issue.
- **¿Querés meter mano?** Empezá por las [notas de desarrollo](docs/DESARROLLO.md). Se compila con `./build.sh` (requiere `libwxgtk3.2-dev`).

## 🤖 Cómo se hizo

PSeInt Nova fue creado con ayuda de **inteligencia artificial**, a partir del código libre de PSeInt.

## Créditos y licencia

PSeInt es obra de **Pablo Novara**. PSeInt Nova es un trabajo derivado de **Circular Natural**. Ambos se distribuyen bajo [GNU GPL v2](LICENSE).
