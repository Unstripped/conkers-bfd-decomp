#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A1E50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

extern s32 frameTicks;
extern u8 levelTextureFrame;
extern u8 levelTextureFrameTimer;

void levelTextureFrameAdvance(s32 arg0, s32 arg1) {
    levelTextureFrameTimer += frameTicks;
    if (levelTextureFrameTimer > arg0) {
        levelTextureFrame++;
        if (levelTextureFrame >= arg1) {
            levelTextureFrame = 0;
        }
        levelTextureFrameTimer = 0;
    }
}
typedef struct {
    u8 pad_0[0xB];
    u8 update_callback;
    u8 first_draw_callback;
    u8 second_draw_callback;
} Game1A1E50State;

extern void *levelSettings;
extern s32 levelAssetCommands[];
extern u8 multiplayerActive;
extern u16 D_800CBD4E;
extern void (*D_8008CD04[])(s32);
void func_15165F70(void);
void textureScrollControlsUpdate(s32, s32);
void vertexWobbleRecordsUpdate(void);
void func_1517DE5C(void);
void lightWavesUpdate(void);

void levelAnimationsUpdate(s32 arg0, s32 arg1) {
    u8 callback;

    func_15165F70();
    textureScrollControlsUpdate(levelAssetCommands[0], levelAssetCommands[1]);
    vertexWobbleRecordsUpdate();
    callback = ((Game1A1E50State *)levelSettings)->update_callback;
    if (callback != 0) {
        D_8008CD04[callback](arg1);
    }
    if (multiplayerActive == 0) {
        func_1517DE5C();
        lightWavesUpdate();
    }
    D_800CBD4E += frameTicks << 6;
}
typedef union Game1A1E50DisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} Game1A1E50DisplayCommand;

typedef Game1A1E50DisplayCommand *(*Game1A1E50Callback)(Game1A1E50DisplayCommand *, s32);

extern s32 identityMtx;
extern Game1A1E50Callback D_8008CD74[];
extern Game1A1E50Callback D_8008CD7C[];

/* Packet macros preserve the IDO instruction ordering of the display-list writes. */
#define GAME1A1E50_PIPE_SYNC(pkt)                               \
{                                                              \
    Game1A1E50DisplayCommand *command = (pkt);                   \
    command->words.word0 = 0xE7000000;                          \
    command->words.word1 = 0;                                   \
}
#define GAME1A1E50_MATRIX(pkt)                                  \
{                                                              \
    Game1A1E50DisplayCommand *command = (pkt);                   \
    command->words.word0 = 0xDA380003;                          \
    command->words.word1 = (u32)&identityMtx;                     \
}

Game1A1E50DisplayCommand *levelFirstDrawCallbackEmit(Game1A1E50DisplayCommand *arg0, s32 arg1, s32 arg2) {
    GAME1A1E50_PIPE_SYNC(arg0++);
    GAME1A1E50_MATRIX(arg0++);
    if (((Game1A1E50State *)levelSettings)->first_draw_callback != 0) {
        arg0 = D_8008CD74[((Game1A1E50State *)levelSettings)->first_draw_callback](arg0, arg2);
    }
    GAME1A1E50_MATRIX(arg0++);
    return arg0;
}

Game1A1E50DisplayCommand *levelSecondDrawCallbackEmit(Game1A1E50DisplayCommand *arg0, s32 arg1, s32 arg2) {
    GAME1A1E50_PIPE_SYNC(arg0++);
    GAME1A1E50_MATRIX(arg0++);
    if (((Game1A1E50State *)levelSettings)->second_draw_callback != 0) {
        arg0 = D_8008CD7C[((Game1A1E50State *)levelSettings)->second_draw_callback](arg0, arg2);
    }
    GAME1A1E50_MATRIX(arg0++);
    return arg0;
}
