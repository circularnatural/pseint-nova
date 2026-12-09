# Backlog

Alcance (D-013 y D-014): que PSeInt se lea y se use mejor, y arreglar caídas y errores comprobados. No cambiar el lenguaje ni los resultados.

## Windows

- [ ] Probar los paquetes en un Windows real (x64 y ARM64). Los compila `.github/workflows/windows.yml` y se publican desde la 0.8.0, pero nadie los ejecutó ahí.
- [ ] Instaladores (D-044): correr el workflow `windows` y probar el `setup.exe` en un Windows real antes de publicarlo. Recién con un release que traiga instaladores, ofrecerlos en la sección Descargar del README.
- [ ] Release de Windows con la 0.9.4 o posterior: la 0.9.4 salió solo para Linux.
- [ ] Firma: en un equipo ARM, Smart App Control bloqueó el ejecutable sin firmar.

## Linux

- [ ] KDE agrupaba la ventana de Nova con el lanzador del PSeInt original (`StartupWMClass=wxPSeInt`) aunque la clase ya era `pseint-nova`. Causa exacta sin determinar; solución general posible: renombrar el binario (D-045).

## En pausa

- Retos y lecciones para practicar (idea desde PSeInt Academy, https://github.com/ldikay99/pseint-academy, licencia MIT: mantener atribución).
- Temas extra (Solarized, Monokai).

## Descartado

- Intérpretes web ajenos, tutor con IA, Git integrado y POO.
- Copiar código de Vainilla o PSeInt Web Lab (no vi licencia).
- Compilar para Mac Apple Silicon: referencia en https://github.com/vcalderondev/pseint si se retoma.

Auditoría histórica: `docs/historico/AUDITORIA-v0.5.0.md`.
