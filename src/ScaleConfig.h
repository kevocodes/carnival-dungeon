#ifndef SCALECONFIG_H
#define SCALECONFIG_H

// Este valor se usa para calcular la escala de todos los sprites de escenario
static constexpr float TILE_SIDE       = 46.0f;
// Tamaño original del PNG (px)
static constexpr float BASE_SPRITE_PX  = 192.0f;
// Escala de tile (para todos los sprites de escenario)
static constexpr float SPRITE_SCALE    = TILE_SIDE / BASE_SPRITE_PX;

// Tamaño del jugador en escena (en px de escena)
static constexpr float PLAYER_SIDE     = 38.0f;
// Tamaño del jugador en px del sprite original
static constexpr float PLAYER_SCALE    = PLAYER_SIDE / BASE_SPRITE_PX;

#endif // SCALECONFIG_H
