#ifndef CONKER_GAME_RECORD_H
#define CONKER_GAME_RECORD_H

#include "types.h"

/* 14-byte scenery record: built by the record creators (game_36680.c:
 * func_1500AF08 and its callers) and sorted in place by game_1A89B0.c
 * (recordTableSort). recordTable holds levelSettings->count of them;
 * resource indexes recordResourceInfo (10-byte stride).
 */
typedef struct Game36680Record {
    s16 x;
    s16 y;
    s16 z;
    u8 type;
    u8 frame;
    u8 resource;
    u8 pad9;
    u8 alpha;
    u8 padB;
    s8 scaleX;
    s8 scaleY;
} Game36680Record;

extern Game36680Record *recordTable;

#endif
