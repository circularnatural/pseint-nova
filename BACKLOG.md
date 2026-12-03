# Backlog

Ideas anotadas el 03/12/2026, sin priorizar ni empezar. Auditoría histórica: `docs/historico/AUDITORIA-v0.5.0.md`.

## Contenido (desde PSeInt Academy, licencia MIT: mantener atribución)

- [ ] Prueba chica: convertir un reto de https://github.com/ldikay99/pseint-academy a `.psz`, evaluarlo en Nova y medir cuánto cuesta. Sus validadores son JavaScript: hay que reescribirlos para el formato de `src/pseval`.
- [ ] Pasar sus ejemplos de lecciones a `.psc` (revisar antes la calidad de una muestra).
- [ ] Según el resultado de la prueba, importar más retos.

## Editor

- [ ] Corrección de typos (`entonse` -> `Entonces`) y formato de palabras clave. Primero ver qué hace ya el editor.
- [ ] Mejorar los textos de la ayuda rápida de errores con sugerencias de arreglo.
- [ ] Temas extra (Solarized, Monokai). Cosmético.

## Windows (nice to have: recién con Nova más pulida, D-001)

- [ ] Versión de Nova para Windows. Hoy lo compila `.github/workflows/windows.yml` (x64 y ARM64).
  En Surface, Smart App Control bloqueó el ejecutable por no estar firmado; hace falta resolver firma o política antes de distribuir.
  Sin verificar: que los cambios actuales compilen en Windows y que el tema oscuro funcione (usa ajustes de GTK).

## Descartado por ahora

- Intérpretes web ajenos, tutor con IA, Git integrado y POO.
- Copiar código de Vainilla o PSeInt Web Lab (no vi licencia).
- Compilar para Mac Apple Silicon: referencia en https://github.com/vcalderondev/pseint si se retoma.
