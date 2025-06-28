#ifndef SCALECONFIG_H
#define SCALECONFIG_H

// Este es el lado en escena que quieres para tu tile base (en px de escena)
static constexpr float TILE_SIDE       = 46.0f;
// Tamaño original del PNG (px)
static constexpr float BASE_SPRITE_PX  = 192.0f;
// Escala de tile (para todos los sprites de escenario)
static constexpr float SPRITE_SCALE    = TILE_SIDE / BASE_SPRITE_PX;

// ——————————————
// NUEVO: escala *propia* del jugador
// Por ejemplo, para que el jugador ocupe un tile y media de ancho:
static constexpr float PLAYER_SIDE     = 38.0f;              // ancho deseado en escena
static constexpr float PLAYER_SCALE    = PLAYER_SIDE / BASE_SPRITE_PX;
// ——————————————

#endif // SCALECONFIG_H
