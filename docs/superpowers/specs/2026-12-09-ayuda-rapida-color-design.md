# Ayuda Rápida en color (D-042, etapa de color) — propuesta, sin aprobar

Pedido del usuario (09/12/2026): que la Ayuda Rápida quede colorida, atractiva y moderna, con los mismos colores que usa PSeInt para cada elemento del código, respetando la paleta de cada tema (hoy claro y oscuro) y dejando abierta la puerta a temas personalizables.

## Estado actual (verificado en el código)

- Las fichas salen de `src/wxPSeInt/nova_instructions.h`: `NovaInstructionHtml` arma HTML y `NovaHtmlCode` mete el código en un `<pre>` sin color.
- Los colores del editor están escritos a mano en `mxSource::SetColours` (`mxSource.cpp`, unas 30 líneas): `CL_KEYWORD`, `CL_STRING`, `CL_NUMBER`, `CL_COMMENT_1`, `CL_REG_BACK`, `CL_ANOT_*`, etc., con variantes claro / oscuro / alto contraste.
- La Ayuda Rápida es un `wxHtmlWindow`: acepta `<font color>`, `<table bgcolor>` y `<b>`, pero no CSS.

## Propuesta

1. **Una sola paleta** (`nova_palette.h`, sin wx): `struct NovaPalette` con los roles del editor (fondo, texto, palabra clave, cadena, número, comentario, operador, anotación de error, resaltado) y `NovaBuiltinPalette(tema)` para claro, oscuro y sus variantes de alto contraste. `mxSource::SetColours` pasa a leer de ahí, así el editor y la ayuda no se pueden desincronizar.
2. **Coloreo del código** (`NovaHighlight`, sin wx): tokenizador chico para el pseudocódigo de las fichas (palabras clave del perfil, cadenas, números, comentarios `//`, operadores `<-` / `←`) que devuelve HTML con `<font color>` según la paleta.
3. **Ficha con aspecto nuevo**:
   - encabezado con el nombre de la instrucción en el color de palabra clave y una franja de acento;
   - "Cómo se escribe" y "Ejemplo" en un bloque con el fondo del editor, coloreado igual que el editor;
   - "Salida" con el aspecto de la terminal de PSeInt;
   - "Error común" con los colores de las anotaciones de error del editor;
   - etiquetas de sección con acento de color y separación más aireada.
4. **Cambio de tema en vivo**: al pasar de claro a oscuro (o al seguir al sistema), la ficha abierta se vuelve a dibujar.
5. **Temas a futuro**: la paleta queda como dato. Un tema personalizado sería un archivo (por ejemplo `~/.pseint/temas/<nombre>.ini`) que completa una `NovaPalette`; esta etapa no lo implementa, solo deja el punto de entrada `NovaLoadPalette` documentado.

## Pruebas

- `test_palette`: la paleta del editor y la de la ayuda son la misma para cada tema.
- `test_highlight`: palabras clave, cadenas con comillas, comentarios, números, `<-`, y que no se colorea dentro de cadenas ni comentarios.
- Las fichas siguen pasando `test_instructions` (ejemplos corridos con el intérprete).

## Fuera de alcance

IA en la Ayuda Rápida (D-041): va después, con relevamiento de opciones con datos en vivo.
