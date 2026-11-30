#ifndef CONKER_GAME_LIGHT_H
#define CONKER_GAME_LIGHT_H

#include "types.h"

/* Header of a light effect: lightEffectCreate(descriptor, ...) copies it into the new effect node. */
typedef struct GameLightDescriptor {
    s8 flags;
    s8 updateIndex;
    s16 lifetime;
    u8 typeIndex;
} GameLightDescriptor;

#endif
