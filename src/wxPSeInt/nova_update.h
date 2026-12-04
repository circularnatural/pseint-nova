#ifndef NOVA_UPDATE_H
#define NOVA_UPDATE_H
// Actualizador de PSeInt Nova (docs/ACTUALIZADOR.md).
void NovaCheckUpdates(bool manual); ///< consulta GitHub sin trabar la ventana; automatico = silencio si no hay novedad
void NovaCleanUpdate();             ///< borra los restos de una actualizacion anterior
#endif
