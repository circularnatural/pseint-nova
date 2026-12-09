# Cómo colaborar

PSeInt Nova es una edición no oficial de PSeInt. Su alcance está en [`BACKLOG.md`](BACKLOG.md): que se lea y se use mejor, y arreglar caídas y errores comprobados. No cambia el lenguaje ni los resultados de los algoritmos.

## Antes de escribir código

- Abrí un [issue](https://github.com/circularnatural/pseint-nova/issues/new/choose) con lo que viste o querés cambiar. Si es un error, sumá tu sistema, la versión de Nova (Ayuda → Acerca de) y, si podés, el algoritmo que lo provoca.
- Revisá si ya está en el [registro de diferencias](docs/DIFERENCIAS.md) o en el [backlog](BACKLOG.md).

## Compilar y probar

Pasos y estructura en [`docs/DESARROLLO.md`](docs/DESARROLLO.md). En Linux:

```bash
./build.sh
sh src/test/interp/runall.sh
sh src/test/nova/run.sh
```

## Pull requests

- Un cambio por pull request, con su prueba cuando el cambio tiene un resultado observable.
- Todo cambio respecto del PSeInt original suma o actualiza su fila en `docs/DIFERENCIAS.md`; el test `src/test/nova/test_diferencias.sh` lo controla.
- Los mensajes de commit van en inglés, en imperativo y sin emojis.
- El CI de Linux y de Windows tiene que quedar en verde.

Al enviar código aceptás que se distribuya bajo la [GNU GPL v2](LICENSE), como el resto del proyecto.
