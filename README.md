<div align="center">

<img src="docs/img/icono.png" width="112" alt="Icono de PSeInt Nova">

# PSeInt Nova

**La misma esencia, con una interfaz renovada.** 🌠

![Versión](https://img.shields.io/badge/versi%C3%B3n-0.8.0-6C7BFF)
![Base](https://img.shields.io/badge/base-PSeInt%2020250314-3FBF7F)
![Licencia](https://img.shields.io/badge/licencia-GPL%20v2-555)

[**Descargar**](#descargar) · [Qué es](#qué-es) · [Qué cambia](#qué-cambia) · [Compilar](#compilar-desde-el-código)

<img src="docs/img/oscuro.png" width="880" alt="PSeInt Nova en tema oscuro, con un algoritmo que promedia notas">

</div>

## Qué es

[PSeInt](https://pseint.sourceforge.net/) es una herramienta muy usada para aprender a programar: se escriben algoritmos en pseudocódigo en español, se ejecutan paso a paso y se ven como diagramas de flujo.

**PSeInt Nova** es un *fork* de su interfaz. El lenguaje y la forma de trabajar son los de PSeInt; lo que cambia es cómo se ve y se lee.

| Dato | Detalle |
|---|---|
| **De dónde parte** | PSeInt 20250314, de Pablo Novara |
| **Objetivo** | Que se lea bien en pantallas actuales y resulte más agradable de usar |
| **Quién lo hace** | Circular Natural |
| **Estado** | Versión temprana (0.8.0), desarrollada y probada en Linux |

No es una versión oficial de PSeInt.

## Qué cambia

- **Temas claro y oscuro**, con un botón en la barra.
- **Interfaz escalable** (100, 125, 150 o 170 %) y zoom propio en los paneles.
- **Iconos nuevos** y en alta resolución, nítidos en pantallas de alta densidad.
- **Editor de diagramas, ayuda, pantalla de inicio y "Acerca de"** rediseñados.
- **Configuración aparte** (`~/.pseint/config-nova`): no pisa la de un PSeInt ya instalado.

<div align="center">
<img src="docs/img/claro.png" width="880" alt="PSeInt Nova en tema claro">
</div>

## Descargar

Los paquetes se publican en [**Releases**](https://github.com/circularnatural/pseint-nova/releases). Si la página está vacía, todavía no hay una versión publicada.

| Sistema | Paquete | Estado |
|---|---|---|
| Linux x86_64 | `.tar.gz` portable | Probado solo en Ubuntu 26.04 |
| Windows | `.zip` portable | Todavía no disponible |

### Linux

Portable: se descomprime y se abre, sin instalar.

```bash
tar -xzf PSeInt-Nova-0.8.0-linux-x86_64.tar.gz
```

```bash
./PSeInt-Nova-0.8.0-linux-x86_64/pseint-nova
```

Incluye wxWidgets. Necesita GTK 3 y glibc 2.38 o posterior (por ejemplo, Ubuntu 24.04; esa versión todavía no se probó). Para desinstalar, borrá la carpeta.

## Compilar desde el código

Requiere `libwxgtk3.2-dev`:

```bash
./build.sh
```

Un clon compila los programas, pero no arma la app completa. Los detalles están en [docs/DESARROLLO.md](docs/DESARROLLO.md).

## Créditos y licencia

PSeInt es obra de **Pablo Novara**. PSeInt Nova es un trabajo derivado de **Circular Natural**. Ambos se distribuyen bajo [GNU GPL v2](LICENSE).
