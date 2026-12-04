#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_FECC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct GameFECC0Command { u32 w0, w1; } GameFECC0Command;
typedef struct GameFECC0Vertex {
    s16 position[3];
    u16 flag;
    s16 texcoord[2];
    u8 color[4];
} GameFECC0Vertex;
typedef union GameFECC0Index {
    s32 word;
    struct { s16 high, low; } halves;
} GameFECC0Index;
struct GameC2350Output {
    void *data;
    s16 width, height;
    u8 format, size, flags;
};
void *viewScissorEmit(void *, s16, s32, s32, s32, s32);
void *drawBufferColorImageEmit(void *);
s32 spriteEmitTextureLoad(s32, struct GameC2350Output *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_150A7790(void *, s32);
void func_150A7A48(void *, void *, void *);
void matrixBuildYawPitchRoll(void *, f32, f32, f32);
extern GameFECC0Index renderPlayerIndex;
extern u8 identityMtx[];
extern u8 drawBufferIndex;
extern s32 currentLevel;
extern void *D_800DBE80;
extern GameFECC0Vertex *D_800DBE88[][2];
extern u8 *D_800DBEB0;

GameFECC0Command *func_150D1810(GameFECC0Command *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, f32 arg6) {
    f32 spC0[16];
    f32 sp80[16];
    s32 sp7C;
    s32 sp78;
    s32 scroll;
    GameFECC0Vertex *vertices;
    struct GameC2350Output sp64;

    if ((currentLevel == 0x33) || (currentLevel == 0x32) || (currentLevel == 0x3F)) {
        sp7C = -0x62;
        sp78 = 0x27;
    } else {
        sp7C = -0x13;
        sp78 = 0x65;
    }
    sp64.data = D_800DBE80;
    sp64.width = 4;
    sp64.height = 0x100;
    sp64.format = 0;
    sp64.size = 3;
    sp64.flags = 0;
    { GameFECC0Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xEF082C0F; command->w1 = 0x0F0A4004; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    arg0 = viewScissorEmit(arg0, renderPlayerIndex.halves.low, 0, 0, 0, 0);
    arg0 = drawBufferColorImageEmit(arg0);
    arg0 = (GameFECC0Command *) spriteEmitTextureLoad((s32) arg0, &sp64, 0, 0, 0, 0, 2, 0x100, 0x100, 3);
    matrixBuildYawPitchRoll(spC0, 0.0f, 0.0f, arg6);
    func_150A7A48(spC0, renderViews[renderPlayerIndex.word].matrix, sp80);
    func_150A7790(sp80, (s32) (D_800DBEB0 + (((renderPlayerIndex.word * 2) + drawBufferIndex) << 6)));
    scroll = (s32) (arg4 * 81.0f);
    { GameFECC0Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = (u32) (D_800DBEB0 + (((renderPlayerIndex.word * 2) + drawBufferIndex) << 6)); }
    { GameFECC0Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32) identityMtx; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = renderViews[renderPlayerIndex.word].normalization; }
    vertices = D_800DBE88[renderPlayerIndex.word][drawBufferIndex];
    vertices[1].texcoord[1] = ((sp7C + 0x100) << 5) + scroll;
    vertices[0].texcoord[1] = ((sp7C + 0x100) << 5) + scroll;
    vertices[3].texcoord[1] = ((sp78 + 0x1FF) << 5) + scroll;
    vertices[2].texcoord[1] = ((sp78 + 0x1FF) << 5) + scroll;
    { GameFECC0Command *command = arg0++; command->w0 = 0x01004008; command->w1 = (u32) vertices; }
    { GameFECC0Command *command = arg0++; command->w0 = 0x06000204; command->w1 = 0x406; }
    return arg0;
}
