<div align="center">

<img src="docs/img/banner.svg" width="100%" alt="PSeInt Nova: PSeInt, con una interfaz más cómoda para quien empieza. Edición no oficial, basada en PSeInt, de Pablo Novara (GPL v2)">

<br>

[![Descargar](https://img.shields.io/badge/Descargar-PSeInt%20Nova-374151?style=flat-square)](#-descargar)
[![Tu primer algoritmo](https://img.shields.io/badge/Aprender-tu%20primer%20algoritmo-374151?style=flat-square)](docs/PRIMER-ALGORITMO.md)
[![Dejar tu opinión](https://img.shields.io/badge/Dejar-tu%20opini%C3%B3n-374151?style=flat-square)](https://github.com/circularnatural/pseint-nova/issues/new/choose)

[![Versión](https://img.shields.io/github/v/release/circularnatural/pseint-nova?style=flat-square&color=4B5563&label=versi%C3%B3n)](https://github.com/circularnatural/pseint-nova/releases/latest)
[![Descargas](https://img.shields.io/github/downloads/circularnatural/pseint-nova/total?style=flat-square&color=4B5563&label=descargas)](https://github.com/circularnatural/pseint-nova/releases)
[![Linux](https://img.shields.io/github/actions/workflow/status/circularnatural/pseint-nova/linux.yml?branch=main&style=flat-square&label=Linux)](https://github.com/circularnatural/pseint-nova/actions/workflows/linux.yml)
![Base](https://img.shields.io/badge/base-PSeInt%2020250314-4B5563?style=flat-square)
[![Licencia](https://img.shields.io/badge/licencia-GPL%20v2-4B5563?style=flat-square)](LICENSE)

[Por qué existe](#-por-qué-existe) · [Qué cambia](#-qué-cambia) · [Descargar](#-descargar) · [Preguntas frecuentes](#-preguntas-frecuentes) · [Hacia dónde va](#-hacia-dónde-va) · [Participar](#-participar)

</div>

## 🪧 Por qué existe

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

### Ayuda para quien empieza

- **Ayuda Rápida por instrucción:** al elegir un comando (o con Shift+F1) aparece una ficha con qué hace, cómo se escribe, un ejemplo con su salida y el error más común. Cubre Escribir, Leer, Asignar, Definir, Dimension, Si, Según, Mientras, Repetir, Para, Para Cada y Función. Un botón de la barra, el menú Nova o una pestaña bajo el editor la abren y la cierran.
- **Plantillas y formateo:** 7 plantillas que crean un algoritmo nuevo, y **Formatear algoritmo** (Ctrl+Shift+I) para ordenar la sangría y las mayúsculas de las palabras clave.
- **Autoguardado:** si el programa se cierra mal, ofrece recuperar lo que escribías.
- **Modo presentación** (Shift+F11).
- **Diagramas:** el diagrama de flujo se puede exportar como imagen (png, bmp o jpg).
- **Tu perfil de siempre:** en el primer arranque, si ya usabas PSeInt, Nova pregunta si traer su perfil del lenguaje y sus fuentes.

Todas las funciones agregadas están en el menú **Nova**. Todas las diferencias con el PSeInt original, incluidas las que no están verificadas, están en el [registro de diferencias](docs/DIFERENCIAS.md); lo nuevo de cada versión, en los [cambios](CHANGELOG.md).

## ◆ Descargar

Entrá a [**Releases**](https://github.com/circularnatural/pseint-nova/releases) y bajá **un solo archivo**: el de tu computadora.

| Tengo... | Bajá el archivo que termina en | Dónde está | Estado |
|---|---|---|---|
| **Linux** de 64 bits | `linux-x86_64.tar.gz` | [**Última versión (0.9.4)**](https://github.com/circularnatural/pseint-nova/releases/latest) | Probada en Ubuntu 24.04, Debian 12 y Debian 13 |
| **PC o notebook con Windows** (la más común) | `windows-x64.zip` | [Versión 0.9.3](https://github.com/circularnatural/pseint-nova/releases/tag/v0.9.3) | Experimental: probada con Wine, todavía no en un Windows real |
| **Equipo Windows con procesador ARM** (Surface Pro / Laptop con Snapdragon y similares) | `windows-arm64.zip` | [Versión 0.9.3](https://github.com/circularnatural/pseint-nova/releases/tag/v0.9.3) | Experimental: todavía sin probar en un equipo |

> [!IMPORTANT]
> **No es una app para celulares:** no funciona en Android, iPad ni iPhone. "ARM" acá significa computadoras y tablets **con Windows**.
>
> ¿No sabés qué tiene tu Windows? Abrí **Configuración → Sistema → Información** y mirá "Tipo de sistema": si dice **x64**, es la segunda fila; si dice **ARM**, la tercera. No hay versión para Windows de 32 bits.

> [!NOTE]
> La 0.9.4 salió solo para Linux. Los paquetes de Windows siguen en la 0.9.3 hasta probar el instalador en un Windows real.

**¿Y los otros archivos de la página?**

- `.sha256`: sirve para comprobar que la descarga no se dañó. **No hace falta bajarlo.**
- `Source code (zip)` y `Source code (tar.gz)`: son el código fuente, para programadores. **No traen el programa listo para usar.**

### Abrirlo en Windows

1. Clic derecho sobre el `.zip` → **Extraer todo**. (No lo abras desde adentro del zip.)
2. Entrá a la carpeta que se creó.
3. Doble clic en `wxPSeInt` (o `wxPSeInt.exe`).

El programa no está firmado: Windows puede mostrar una advertencia o directamente bloquearlo (Smart App Control). Si ocurre, podés informarlo en un issue.

### Abrirlo o instalarlo en Linux

Descomprimilo (clic derecho → Extraer) y, en una terminal, desde la carpeta donde quedó:

```bash
cd PSeInt-Nova-*-linux-x86_64
./pseint-nova
```

Para dejarlo en el menú de aplicaciones, sin permisos de administrador:

```bash
sh install.sh
```

Instala solo para tu usuario (por defecto en `~/.local/share/pseint-nova`). `sh uninstall.sh` lo quita sin tocar tu configuración ni tus archivos. Sin instalar, basta con borrar la carpeta.

Incluye wxWidgets; necesita GTK 3 y glibc 2.36 o posterior (Debian 12, Ubuntu 24.04 o más nuevos).

## ◆ Preguntas frecuentes

<details>
<summary><b>¿Es el PSeInt oficial?</b></summary>

No. Es una edición no oficial, basada en PSeInt 20250314, de Pablo Novara. Si tu cátedra pide PSeInt, comprobá tus entregas en el original.
</details>

<details>
<summary><b>¿Reemplaza a mi PSeInt instalado?</b></summary>

No. Nova guarda su configuración aparte (`~/.pseint/config-nova`) y no pisa la del original. Podés tener los dos.
</details>

<details>
<summary><b>¿Abre mis archivos <code>.psc</code>?</b></summary>

Sí. El lenguaje y los resultados de los algoritmos son los mismos. Lo que cambia es la interfaz y las ayudas; cada diferencia está en el [registro de diferencias](docs/DIFERENCIAS.md).
</details>

<details>
<summary><b>¿Cómo lo desinstalo?</b></summary>

Si lo instalaste con `install.sh`, corré `sh uninstall.sh`. Si lo usás portable, borrá la carpeta.
</details>

<details>
<summary><b>¿Dónde reporto un problema?</b></summary>

En [Issues](https://github.com/circularnatural/pseint-nova/issues/new/choose), con tu sistema y, si podés, una captura. Para fallas de seguridad, ver [SECURITY.md](SECURITY.md).
</details>

## ◆ Empezá a programar

¿Nunca escribiste un algoritmo? La guía [**Tu primer algoritmo**](docs/PRIMER-ALGORITMO.md) te lleva de cero a un programa que decide si aprobaste, en pocos minutos.

## 🌠 Hacia dónde va

- Que PSeInt se lea y se use mejor.
- Arreglar caídas y errores comprobados.
- Probar la versión para Windows y publicar su instalador.

El lenguaje y los resultados de los algoritmos no son algo que Nova busque cambiar.

## ◆ Participar

- **¿Algo se ve mal o falla?** [Abrí un issue](https://github.com/circularnatural/pseint-nova/issues/new/choose), con tu sistema y una captura si podés.
- **¿Algo se podría leer o usar mejor?** También va como issue.
- **¿Querés colaborar con el código?** Leé [CONTRIBUTING.md](CONTRIBUTING.md) y las [notas de desarrollo](docs/DESARROLLO.md). Se compila con `./build.sh` (requiere `libwxgtk3.2-dev`).
- **¿Encontraste una falla de seguridad?** Avisá en privado, como explica [SECURITY.md](SECURITY.md).

## ◆ Cómo se hizo

PSeInt Nova fue creado con ayuda de **inteligencia artificial**, a partir del código libre de PSeInt.

## ◆ Créditos y licencia

PSeInt es obra de **Pablo Novara**. PSeInt Nova es un trabajo derivado de **Circular Natural**. Ambos se distribuyen bajo [GNU GPL v2](LICENSE).
