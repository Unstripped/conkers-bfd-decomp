// func_15093B58 (src/game/game_BC510.c): stage 4: full=250 text=246 reloc=0 shape=43; frame 0xE8 and callee-saved set match (gbi macros: gDPLoadTextureBlockS/gSPScisTextureRectangle; u8 rotate param, prototype in file changed to u8). Remaining: rotate param not coloured in outer loop (target lbu t1 once at loop head, draft lbu per test), radar texrect s-ternary ': 0' not hoisted to loop head (target move t2,zero), team*3 expanded sll/subu vs target addu/addu in-place, other=-1 store order, size/group spill order before 3rd pathGroupAtHeight call, s7/fp swap (j vs y+size)
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "game_render_view.h"
#include "game_view.h"

typedef struct D11AActorState {
    u8 pad0[0x75];
    u8 mode;
} D11AActorState;

typedef struct D11AActor {
    s32 kind;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x1AA];
    u8 health;
    u8 pad1CB[0x14D];
    struct108 *camera;
    D11AActorState *state;
    u8 pad320[8];
    s8 team;
    u8 pad329[3];
} D11AActor;

#define D11A_ACTORS ((D11AActor *)actors)

extern u8 D_CF2;
extern s8 humanPlayerCount;
extern s8 playerActorCount;
extern s16 D_800E0BCC;
extern u8 D_800AB62C[];
extern f32 D_8009DE7C;
extern f32 D_8009DE80;
extern f32 D_8009DE84;
extern f32 D_8009DE88;
extern f32 D_8009DE8C;
extern f32 D_8009DE90;
s32 func_150859AC(s16, s16);
u8 pathGroupAtHeight(f32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);

GameBC510Command *func_15093B58(GameBC510Command *dl, s32 step, s16 *rows, s32 mode, u8 rotate) {
    f32 worldScale;
    f32 rotScale;
    f32 sine;
    f32 cosine;
    f32 px;
    f32 pz;
    f32 angle;
    f32 dx;
    f32 maxDistSq;
    f32 dz;
    s32 address;
    s32 i;
    s32 j;
    s32 dsdx;
    s32 radius;
    s32 size;
    s8 targetGroup;
    s8 group;
    s32 other;
    s32 team;
    s32 half;
    s32 texStep;
    s32 x;
    s32 y;
    D11AActor *actor;
    D11AActor *target;
    u8 *color;
    GameRenderView *view;
    struct108 *camera;
    s32 centerX;
    s32 centerY;

    worldScale = D_8009DE7C;
    maxDistSq = 3136.0f;
    dsdx = step;
    radius = rows[16];
    if (rotate) {
        rotScale = D_8009DE80;
    } else {
        rotScale = 1.0f;
    }
    if (humanPlayerCount == 1) {
        worldScale = D_8009DE84;
        maxDistSq = 7744.0f;
        dsdx = step * 2 / 3;
        radius = rows[24];
    }
    worldScale *= uiScaleX;
    maxDistSq *= uiScaleX;
    if (uiScaleX == 1.0f) {
        size = 4;
    } else {
        size = 6;
    }
    address = textureResourceLoad((s32)(&D_CF2 + 1), NULL, 3, 0);
    if (address == 0x80000000) {
        return dl;
    }
    gDPLoadTextureBlockS(dl++, address, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5,
                         G_TX_NOLOD, G_TX_NOLOD);
    gDPSetOtherMode(dl++, mode | 0xF, 0x00504244);
    for (i = 0; i < humanPlayerCount; i++) {
        if (func_150859AC(i, 3) > 0) {
            centerX = ((s32)renderViews[i].right - rows[7] - radius) * 4;
            centerY = (rows[21] + (s32)renderViews[i].top + radius) * 4;
            actor = &D11A_ACTORS[i];
            if (rotate) {
                centerX -= 0x1C6;
                centerY -= 0x46;
            }
            gDPPipeSync(dl++);
            gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0x80);
            gDPSetCombine(dl++, 0x129A25, 0xFF37FFFF);
            if (rotate) {
                half = radius * 4 * D_8009DE88;
                texStep = (s32)(f32)dsdx * D_8009DE8C;
            } else {
                half = radius * 4;
                texStep = dsdx;
            }
            gSPScisTextureRectangle(dl++, centerX - half, centerY - half, centerX + half, centerY + half,
                                    G_TX_RENDERTILE, 0, 0, texStep, texStep);
            gDPPipeSync(dl++);
            gDPSetCombine(dl++, 0x62FEC5, 0xFFFFFBFD);
            gDPSetEnvColor(dl++, 0xFF, 0x00, 0x00, 0xFF);
            angle = cameras[i].headingDegrees * D_8009DE90;
            sine = func_15047D60(angle);
            cosine = func_15047C00(angle);
            if (actor->kind != 0x25) {
                other = -1;
                px = actor->x;
                pz = actor->z;
                group = pathGroupAtHeight(actor->y);
            } else {
                camera = actor->camera;
                other = 0;
                if (camera != NULL && camera->playerIndex == 3) {
                    other = 1;
                }
                px = D11A_ACTORS[other].x;
                pz = D11A_ACTORS[other].z;
                group = pathGroupAtHeight(D11A_ACTORS[other].y);
            }
            for (j = 0; j < 25; j++) {
                if (j == i || j == other) {
                    continue;
                }
                target = &D11A_ACTORS[j];
                if (target->kind == 0 || target->team == 0) {
                    continue;
                }
                team = target->team - 1;
                if (j < playerActorCount) {
                    if (func_150859AC(j, 3) <= 0) {
                        team = -1;
                    } else if (func_150859AC(j, 4) <= 0) {
                        team = -1;
                    } else if ((u16)D_800E0BCC & (1 << j)) {
                        team = -1;
                    } else if (target->health == 0) {
                        team = -1;
                    } else if ((target->state->mode & 0x7F) == 0x21) {
                        team = -1;
                    }
                }
                if (team == -1) {
                    continue;
                }
                dx = (target->x - px) * worldScale;
                dz = (target->z - pz) * worldScale;
                color = D_800AB62C + team * 3;
                if (dx * dx + dz * dz < maxDistSq) {
                    gDPPipeSync(dl++);
                    gDPSetEnvColor(dl++, color[0], color[1], color[2], 0xFF);
                    x = (s32)((dx * cosine - dz * sine) * rotScale) + centerX;
                    y = (s32)((dx * sine + dz * cosine) * rotScale) + centerY;
                    gSPScisTextureRectangle(dl++, x - size, y - size, x + size, y + size,
                                            G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                    targetGroup = pathGroupAtHeight(target->y);
                    if (group != targetGroup) {
                        gDPPipeSync(dl++);
                        gDPSetEnvColor(dl++, 0x00, 0x00, 0x00, 0xFF);
                        if (group < targetGroup) {
                            gSPScisTextureRectangle(dl++, x - size, y - size - size, x + size, y - size,
                                                    G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                        } else if (targetGroup < group) {
                            gSPScisTextureRectangle(dl++, x - size, y + size, x + size, y + size + size,
                                                    G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                        }
                    }
                }
            }
        }
    }
    return dl;
}
