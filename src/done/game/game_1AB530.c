#include "types.h"

/*
 * Reviewed source unit: src/game/game_1AB530.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_indexed_controller_view_worklist.md
 */

void *func_10003C40(s32, s32, s32, s32);
extern void *glowNodes;

void *func_1517E080(s32 style, s32 enabled) {
    void *node;
    void **link;
    void *result;

    node = glowNodes;
    if (node != 0) {
        while (*(void **)((u8 *)node + 0x24) != 0) {
            node = *(void **)((u8 *)node + 0x24);
        }
        link = (void **)((u8 *)node + 0x24);
    } else {
        link = &glowNodes;
    }
    result = func_10003C40(0x34, 1, 0, 1);
    if (result == 0) {
        return 0;
    }
    *link = result;
    *(s32 *)((u8 *)result + 0x24) = 0;
    *(s16 *)((u8 *)result + 0x28) = 0;
    *(s8 *)((u8 *)result + 0x2E) = 0;
    *(f32 *)((u8 *)result + 0x10) = 0.0f;
    *(f32 *)((u8 *)result + 0xC) = 0.0f;
    *(s8 *)((u8 *)result + 0x2F) = (s8)style;
    *(s8 *)((u8 *)result + 0x30) = (s8)enabled;
    return result;
}
/* Call context: func_10004074: unique active project prototype */
void func_10004074(s32);

void func_1517E134(void *node) {
    void *prev;

    if (node == glowNodes) {
        glowNodes = *(void **)((u8 *)node + 0x24);
    } else {
        prev = glowNodes;
        while (prev != 0 && *(void **)((u8 *)prev + 0x24) != node) {
            prev = *(void **)((u8 *)prev + 0x24);
        }
        if (prev == 0) {
            return;
        }
        *(void **)((u8 *)prev + 0x24) = *(void **)((u8 *)node + 0x24);
    }
    func_10004074((s32)node);
}
typedef struct Game1AB530Node {
    u8 pad0[0xC];
    f32 field_C;
    f32 field_10;
    u8 pad14[0x10];
    struct Game1AB530Node *next;
    u8 pad28[2];
    u16 field_2A;
} Game1AB530Node;

extern s32 framebufferWidth;
extern s32 framebufferHeight;
extern s32 depthBuffer;

void func_1517E1AC(void) {
    f32 screenX;
    f32 screenY;
    Game1AB530Node *node;

    node = glowNodes;
    if (node != 0) {
        do {
            screenX = node->field_C;
            if ((screenX >= 0.0f) && (screenX < (f32)framebufferWidth)) {
                screenY = node->field_10;
                if ((screenY >= 0.0f) && (screenY < (f32)framebufferHeight)) {
                    node->field_2A = ((u16 *)depthBuffer)[
                        (s32)screenX + ((s32)screenY * framebufferWidth)];
                }
            }
            node = node->next;
        } while (node != 0);
    }
}
typedef union Game1AB530BytePair {
    u16 word;
    u8 bytes[2];
} Game1AB530BytePair;

s32 func_1517E4A8(s32, void *, s32, s32, s32, s32, s8 *);
s32 func_1517EAAC(f32, f32, f32, f32 *, f32 *);
s32 func_1517EC1C(void *, s32 *);
extern f32 *D_8008CFFC[];
extern Game1AB530BytePair D_8008D004, D_8008D008, D_8008D00C;
extern void *levelSettings;
extern u8 D_800DCDD0;
extern s8 D_800DD2D0, D_800DDD60;

s32 func_1517E28C(s32 commands, s32 unused) {
    s32 depth;
    s32 skip;
    s32 distance;
    s8 *flag;
    f32 *position;
    Game1AB530BytePair first;
    Game1AB530BytePair second;
    Game1AB530BytePair third;
    Game1AB530Node *node;

    first = D_8008D004;
    second = D_8008D008;
    third = D_8008D00C;
    D_800DDD60 = 0;
    for (node = glowNodes; node != 0; node = node->next) {
        if (*((u8 *)node + 0x30) != 0) {
            skip = 0;
            if (*((u8 *)node + 0x2E) & 1) {
                if (D_800DCDD0 == 0) {
                    skip = 1;
                } else {
                    position = D_8008CFFC[*((u8 *)levelSettings + 0x10)];
                    if (func_1517EAAC(position[0], position[1], position[2], &node->field_C, &node->field_10) != 1) {
                        skip = 1;
                    }
                    if (node->field_2A != 0xFFFC) {
                        depth = -1;
                    } else {
                        depth = 0xFF;
                    }
                }
            } else {
                if (func_1517EC1C(node, &distance) != 1) {
                    skip = 1;
                }
                if ((*(u16 *)((u8 *)node + 0x2C) - distance) < 0x1E) {
                    depth = 0x100;
                } else {
                    depth = -1;
                }
            }
            if (*((u8 *)node + 0x2E) & 2) {
                flag = &D_800DD2D0;
            } else {
                flag = 0;
            }
            if (skip == 0) {
                commands = func_1517E4A8(commands, node, first.bytes[*((u8 *)node + 0x2F)], second.bytes[*((u8 *)node + 0x2F)],
                                     third.bytes[*((u8 *)node + 0x2F)], depth, flag);
            } else if (flag != 0) {
                *flag = 0;
            }
        }
    }
    return commands;
}

typedef struct Game1AB530Glow {
    u8 pad0[0xC];
    f32 x;
    f32 y;
    u8 pad14[0x14];
    s16 level;
    u8 pad2A[6];
    u8 intensity;
} Game1AB530Glow;

typedef struct Game1AB530Sprite {
    u8 pad0[6];
    s16 width;
    s16 height;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 padE[2];
    void *texture;
} Game1AB530Sprite;

union Game1AB530DisplayCommand *func_1517EA4C(union Game1AB530DisplayCommand *);
s32 spriteEmitTextureLoad(s32, void *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 spriteDrawScreen(s32, void *, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800380A0;
extern f32 D_800380A4;
extern u8 D_800903AC[];
extern u8 D_800A7250[][7];
extern s32 frameTicks;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern u8 D_800D2DAB;

s32 func_1517E4A8(s32 commands, void *node, s32 style, s32 count, s32 distanceScale, s32 depth, s8 *fade) {
    Game1AB530Glow *glow = node;
    s32 i;
    f32 dx;
    f32 dy;
    s32 dist;
    s32 target;
    s32 step;
    s32 val;
    f32 fx;
    f32 fy;
    Game1AB530Sprite sprite;
    dx = glow->x - (f32)framebufferWidth * 0.5f;
    dy = glow->y - (f32)framebufferHeight * 0.5f;
    if (fade != NULL) {
        if (depth == -1) {
            target = 0;
        } else {
            dist = (((s32)dx * (s32)dx) + ((s32)dy * (s32)dy)) * distanceScale / 10;
            if (dist < 120) {
                target = (120 - dist) * 176 / 120;
            } else {
                target = 0;
            }
        }
        val = (u8)*fade;
        step = frameTicks * 5;
        if (((target - val) < 0 ? -(target - val) : (target - val)) < step) {
            val = target;
        } else if (val < target) {
            val += step;
        } else {
            val -= step;
        }
        *fade = val;
    }
    dist = (((s32)dx * (s32)dx) + ((s32)dy * (s32)dy)) * distanceScale / 10;
    if (glow->x < 2.0f || (f32)(framebufferWidth - 2) <= glow->x || glow->y < 0.0f || (f32)framebufferHeight <= glow->y) {
        val = 0;
    } else if (depth == -1) {
        val = 0;
    } else {
        val = (0x1ADB00 / (dist + 10000)) * depth / 256;
    }
    step = frameTicks * 10;
    if (((val - glow->level) < 0 ? -(val - glow->level) : (val - glow->level)) < step) {
        glow->level = val;
    } else if (val < glow->level) {
        glow->level = glow->level - step;
    } else {
        glow->level = glow->level + step;
    }
    if (dist < 200000 && glow->level > 0 && fabsf(glow->x) < 2000.0f && fabsf(glow->y) < 2000.0f) {
        D_800D2DA8 = 0xFF;
        D_800D2DA9 = 0xFF;
        D_800D2DAA = 0xFF;
        sprite.texture = D_800903AC;
        sprite.red = 0;
        sprite.green = 0;
        sprite.blue = 0;
        if ((u8)D_800DDD60 == 0) {
            commands = spriteEmitTextureLoad((s32)func_1517EA4C((union Game1AB530DisplayCommand *)commands), D_800903AC, 0, 0, 0, 0, 2, 0x100, 0x100, 3);
            D_800DDD60 = 1;
        }
        val = glow->intensity;
        val = (glow->level * val) >> 8;
        for (i = 0; i < count; i++) {
            fx = glow->x - (dx * (i * 2 + 2)) / 5.0f;
            target = D_800A7250[style][i];
            fy = glow->y - (dy * (i * 2 + 2)) / 5.0f;
            fy += (f32)target * 0.015625f;
            sprite.alpha = val;
            sprite.width = ((f32)(target << 12) * D_800380A0) / 255.0f;
            sprite.height = ((f32)(target << 12) * D_800380A4) / 255.0f;
            D_800D2DAB = 0;
            commands = spriteDrawScreen(commands, &sprite, fx, fy);
            {
                u32 *cmd = (u32 *)commands;
                cmd[0] = 0xE7000000;
                commands += 8;
                cmd[1] = 0;
            }
        }
    }
    return commands;
}
typedef union Game1AB530DisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} Game1AB530DisplayCommand;

#define GAME1AB530_COMMAND(pkt, first, second)                  \
{                                                              \
    Game1AB530DisplayCommand *command = (pkt);                  \
    command->words.word0 = (u32)(first);                        \
    command->words.word1 = (u32)(second);                       \
}

Game1AB530DisplayCommand *func_1517EA4C(Game1AB530DisplayCommand *commands) {
    GAME1AB530_COMMAND(commands++, 0xE7000000, 0);
    GAME1AB530_COMMAND(commands++, 0xFCFFB3FF, 0xFF65FEFF);
    GAME1AB530_COMMAND(commands++, 0xEF002C0F, 0x00504344);
    return commands;
}

#undef GAME1AB530_COMMAND
typedef struct Game1AB530TransformRef {
    u8 pad0[0x380];
    f32 field380;
    u8 pad384[4];
    f32 field388;
    u8 pad38C[0x260];
    f32 field5EC;
} Game1AB530TransformRef;

typedef struct Game1AB530CameraInfo {
    u8 pad0[0xC];
    f32 fieldC;
    f32 field10;
} Game1AB530CameraInfo;

void func_15110360(s32, void *, f32, f32, f32);
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern s32 renderPlayerIndex;
extern u8 *cameras;
extern u8 *renderViews;

s32 func_1517EAAC(f32 worldX, f32 worldY, f32 worldZ, f32 *screenX, f32 *screenY) {
    Game1AB530TransformRef *view;
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 transform[0x40];
    f32 cameraX;
    f32 cameraY;

    view = (Game1AB530TransformRef *)((u32)cameras + (u32)renderPlayerIndex * 0x9A0U);
    pitch = -view->field388;
    yaw = -view->field380;
    roll = view->field5EC;
    func_15110360(renderPlayerIndex, transform, pitch, yaw, roll);
    cameraX = ((Game1AB530CameraInfo *)((u32)renderViews + (u32)renderPlayerIndex * 0x180U))->fieldC;
    cameraY = ((Game1AB530CameraInfo *)((u32)renderViews + (u32)renderPlayerIndex * 0x180U))->field10;
    func_150A7A00(transform, worldX, worldY, worldZ, &x, &y, &z, &w);
    if (w > 10.0f) {
        x = x * cameraX * (1.0f / w);
        y = y * cameraY * (1.0f / w);
        *screenX = cameraX + x;
        *screenY = cameraY - y;
        return 1;
    }
    *screenX = 0.0f;
    *screenY = 0.0f;
    return 0;
}
typedef struct Game1AB530ProjectionNode {
    f32 position[3];
    f32 screen[2];
    f32 direction[3];
    f32 threshold;
    void *next;
    u16 field28;
    u16 encoded;
    u16 depth;
    u8 flags;
} Game1AB530ProjectionNode;

typedef struct Game1AB530DepthEncoding {
    s32 shift;
    s32 base;
} Game1AB530DepthEncoding;

typedef struct Game1AB530ViewPosition {
    u8 pad0[0x2F8];
    f32 position[3];
} Game1AB530ViewPosition;

typedef struct Game1AB530DepthRange {
    u8 pad0[0x44];
    s16 scale;
    u8 pad46[6];
    s16 offset;
} Game1AB530DepthRange;

s32 spriteProjectPoint(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
f32 sqrtf(f32);
__pragma(1, sqrtf);
extern Game1AB530DepthEncoding D_80089630[];
extern u8 drawBufferIndex;

s32 func_1517EC1C(void *node, s32 *decodedDepth) {
    f32 dx;
    f32 dy;
    f32 dz;
    u16 encoded;
    Game1AB530DepthEncoding *encoding;
    Game1AB530DepthRange *range;
    f32 projected;
    f32 distance;
    if (spriteProjectPoint(((Game1AB530ProjectionNode *)node)->position[0], ((Game1AB530ProjectionNode *)node)->position[1], ((Game1AB530ProjectionNode *)node)->position[2],
                      &((Game1AB530ProjectionNode *)node)->screen[0], &((Game1AB530ProjectionNode *)node)->screen[1], &projected, &distance, 4000.0f) == 1) {
        if (((Game1AB530ProjectionNode *)node)->flags & 4) {
            dx = ((Game1AB530ProjectionNode *)node)->position[0] - ((Game1AB530ViewPosition *)cameras)->position[0];
            dy = ((Game1AB530ProjectionNode *)node)->position[1] - ((Game1AB530ViewPosition *)cameras)->position[1];
            dz = ((Game1AB530ProjectionNode *)node)->position[2] - ((Game1AB530ViewPosition *)cameras)->position[2];
            dx = ((dx * ((Game1AB530ProjectionNode *)node)->direction[0] + dy * ((Game1AB530ProjectionNode *)node)->direction[1] + dz * ((Game1AB530ProjectionNode *)node)->direction[2]) /
                 sqrtf(dx * dx + dy * dy + dz * dz));
            if (dx < ((Game1AB530ProjectionNode *)node)->threshold) {
                return 1;
            }
        }
        encoded = ((Game1AB530ProjectionNode *)node)->encoded;
        encoding = &D_80089630[(s32)encoded >> 13];
        *decodedDepth = (u32)(encoding->base + ((((s32)encoded >> 2) & 0x7FF) << encoding->shift)) >> 3;
        range = (Game1AB530DepthRange *)((u32)renderViews + drawBufferIndex * 0x10);
        ((Game1AB530ProjectionNode *)node)->depth = (u32)(((f32)range->offset + (projected / distance) * (f32)range->scale) * 32.0f);
        return 1;
    }
    return 0;
}
