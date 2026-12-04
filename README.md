<div align="center">

<img src="docs/img/banner.svg" width="100%" alt="PSeInt Nova: PSeInt, con una interfaz más cómoda para quien empieza. Edición no oficial, basada en PSeInt, de Pablo Novara (GPL v2)">

<br>

[![Descargar](https://img.shields.io/badge/Descargar-PSeInt%20Nova-374151?style=flat-square)](#-descargar)
[![Tu primer algoritmo](https://img.shields.io/badge/Aprender-tu%20primer%20algoritmo-374151?style=flat-square)](docs/PRIMER-ALGORITMO.md)
[![Dejar tu opinión](https://img.shields.io/badge/Dejar-tu%20opini%C3%B3n-374151?style=flat-square)](https://github.com/circularnatural/pseint-nova/issues/new/choose)

![Versión](https://img.shields.io/badge/versi%C3%B3n-0.9.3-4B5563)
![Base](https://img.shields.io/badge/base-PSeInt%2020250314-4B5563)
![Licencia](https://img.shields.io/badge/licencia-GPL%20v2-4B5563)

[Por qué existe](#-por-qué-existe) · [Qué cambia](#-qué-cambia) · [Descargar](#-descargar) · [Hacia dónde va](#-hacia-dónde-va) · [Participar](#-participar)

</div>

## ◆ Por qué existe

Empecé a practicar con PSeInt y en mi monitor me costaba leerlo: los títulos de los paneles, los dibujos de los comandos y los íconos se veían demasiado pequeños. Terminaba forzando la vista cuando lo que quería era concentrarme en el ejercicio.

Así que hice PSeInt Nova: PSeInt, con una interfaz más cómoda para quien empieza. Además, incluye algunas correcciones y ayudas puntuales. Lo comparto por si a otras personas les resulta útil.

No es una versión oficial. Si tu cátedra pide PSeInt, comprobá tus entregas en el original.

> [!NOTE]
> [PSeInt](https://pseint.sourceforge.net/), de Pablo Novara, permite escribir algoritmos en español, ejecutarlos paso a paso y verlos como diagramas de flujo. Nova parte de la versión 20250314.

<div align="center">
<img src="docs/img/oscuro.png" width="880" alt="PSeInt Nova en tema oscuro, con un algoritmo que promedia notas">
</div>

## ◆ Qué cambia

<table>
<tr>
<td width="50%" valign="top"><h3>Se lee mejor</h3>Interfaz escalable al 100, 125, 150 o 170 %, con zoom propio en los paneles.</td>
<td width="50%" valign="top"><h3>Claro u oscuro</h3>Dos temas, a un clic desde la barra.</td>
</tr>
<tr>
<td valign="top"><h3>Nítido</h3>Iconos nuevos en alta resolución, pensados para las pantallas actuales.</td>
<td valign="top"><h3>Rediseñado</h3>Editor de diagramas, ayuda, pantalla de inicio y "Acerca de".</td>
</tr>
</table>

Además, Nova guarda su configuración aparte (`~/.pseint/config-nova`): no pisa la de un PSeInt ya instalado.

<div align="center">
<img src="docs/img/claro.png" width="880" alt="PSeInt Nova en tema claro">
</div>

Las funciones agregadas (plantillas, formateo, ayuda con los errores, autoguardado, modo presentación) están en el menú **Nova**. Todas las diferencias con el PSeInt original, incluidas las que no están verificadas, están en el [registro de diferencias](docs/DIFERENCIAS.md); lo nuevo de cada versión, en los [cambios](CHANGELOG.md).

## ◆ Descargar

Entrá a [**la última versión**](https://github.com/circularnatural/pseint-nova/releases/latest) y bajá **un solo archivo**: el de tu computadora.

| Tengo... | Bajá el archivo que termina en | Estado |
|---|---|---|
| **PC o notebook con Windows** (la más común) | `windows-x64.zip` | Experimental: probada con Wine, todavía no en un Windows real |
| **Equipo Windows con procesador ARM** (Surface Pro / Laptop con Snapdragon y similares) | `windows-arm64.zip` | Experimental: todavía sin probar en un equipo |
| **Linux** de 64 bits | `linux-x86_64.tar.gz` | Probada en Ubuntu y Debian |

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

El programa no está firmado: Windows puede mostrar una advertencia o directamente bloquearlo (Smart App Control). Si ocurre, podés informarlo en un issue.

### Abrirlo en Linux

Descomprimilo (clic derecho → Extraer) y, en una terminal, desde la carpeta donde quedó:

```bash
./PSeInt-Nova-*-linux-x86_64/pseint-nova
```

Incluye wxWidgets; necesita GTK 3 y glibc 2.36 o posterior (Debian 12, Ubuntu 24.04 o más nuevos).

Es portable: no se instala. Para quitarlo, borrá la carpeta.

## ◆ Empezá a programar

¿Nunca escribiste un algoritmo? La guía [**Tu primer algoritmo**](docs/PRIMER-ALGORITMO.md) te lleva de cero a un programa que decide si aprobaste, en pocos minutos.

## 🌠 Hacia dónde va

- Que PSeInt se lea y se use mejor.
- Arreglar caídas y errores comprobados.
- Probar la versión para Windows.

El lenguaje y los resultados de los algoritmos no son algo que Nova busque cambiar.

## ◆ Participar

- **¿Algo se ve mal o falla?** [Abrí un issue](https://github.com/circularnatural/pseint-nova/issues/new/choose), con tu sistema y una captura si podés.
- **¿Algo se podría leer o usar mejor?** También va como issue.
- **¿Querés colaborar con el código?** Empezá por las [notas de desarrollo](docs/DESARROLLO.md). Se compila con `./build.sh` (requiere `libwxgtk3.2-dev`).

## ◆ Cómo se hizo

PSeInt Nova fue creado con ayuda de **inteligencia artificial**, a partir del código libre de PSeInt.

## ◆ Créditos y licencia

PSeInt es obra de **Pablo Novara**. PSeInt Nova es un trabajo derivado de **Circular Natural**. Ambos se distribuyen bajo [GNU GPL v2](LICENSE).
