#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FC9E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150CF800
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern void func_151CF898(void *arg0, f32 arg1, f32 arg2);
typedef struct GameCollisionHeightActor {
    u8 pad00[0x18];
    f32 y;
    u8 pad1C[0x2FC];
    void *entity;
    u8 pad31C[0x10];
} GameCollisionHeightActor;

extern GameCollisionHeightActor actors[];

void func_150CF530(s32 unused) {
    func_151CF898(&actors[0], actors[0].y + 300.0f, -10000.0f);
}
extern s32 tileScrollS0;
extern s32 tileScrollT0;
extern s32 tileScrollS1;
extern s32 frameTicks;

void func_150CF578(s32 unused) {
    s32 ticks;
    s32 scrollStep;

    ticks = frameTicks;
    tileScrollS0 += ticks * 0x1A;
    scrollStep = ticks * 0x1C;
    tileScrollT0 -= scrollStep;
    tileScrollS1 -= scrollStep;
}
extern s32 tileScrollT1;

typedef struct GameFC9E0Command {
    u32 w0;
    u32 w1;
} GameFC9E0Command;

GameFC9E0Command *func_150CF5E8(GameFC9E0Command *displayList) {
    { GameFC9E0Command *command = displayList++; command->w0 = 0xF2000000 | (((tileScrollS0 >> 7) & 0xFFF) << 12) | ((tileScrollT0 >> 7) & 0xFFF); command->w1 = 0x47E47E; }
    { GameFC9E0Command *command = displayList++; command->w0 = 0xF2000000 | (((tileScrollS1 >> 7) & 0xFFF) << 12) | ((tileScrollT1 >> 7) & 0xFFF); command->w1 = 0x0147E47E; }
    return displayList;
}
void *func_10022EC0(void *, const void *, u32);
extern s32 maxPlayerIndex;

void func_150CF680(s16 lifetime, u8 arg1, s32 arg2) {
    struct {
        struct {
            u8 mode;
            f32 x, y, z;
        } motion;
        struct {
            f32 x, y;
            f32 scaleX, scaleY;
            u8 selector;
            s16 lifetime, flags, field16, field18;
            u8 color0, color1, color2, color3, color4;
            u8 color5, color6, color7, color8, color9;
            s32 field24, field28, field2C, field30, field34, field38, field3C;
            u8 field40, field41;
            u8 pad42[2];
            s8 field44;
            f32 field48, field4C, field50, field54;
        } packet;
    } spawn;
    u8 *result;

    spawn.motion.mode = 0;
    spawn.motion.x = 0.0f;
    spawn.motion.y = spawn.packet.x = -300.0f;
    spawn.motion.z = 0.0f;
    spawn.packet.y = 72.0f;
    spawn.packet.scaleX = spawn.packet.scaleY = 7.5f;
    spawn.packet.selector = 0xC1;
    spawn.packet.lifetime = lifetime;
    spawn.packet.flags = 0x31;
    spawn.packet.field16 = 1;
    spawn.packet.field18 = 0xFF;
    spawn.packet.color0 = 8;
    spawn.packet.color1 = 0xFF;
    spawn.packet.color2 = 0xFF;
    spawn.packet.color3 = 0xFF;
    spawn.packet.color4 = 0xFF;
    spawn.packet.color5 = 0xFF;
    spawn.packet.color6 = 0xFF;
    spawn.packet.color7 = 0xFF;
    spawn.packet.color8 = 0xFF;
    spawn.packet.color9 = 0xFF;
    spawn.packet.field24 = 0;
    spawn.packet.field28 = 0x200004;
    spawn.packet.field2C = 0x9F0601;
    spawn.packet.field40 = 0;
    spawn.packet.field41 = 0xA;
    spawn.packet.field30 = 0x17;
    spawn.packet.field34 = 0x44;
    spawn.packet.field38 = 0x80;
    spawn.packet.field3C = 0x20;
    spawn.packet.field44 = maxPlayerIndex;
    spawn.packet.field48 = spawn.packet.field4C = 1.0f;
    spawn.packet.field50 = spawn.packet.field54 = 0.0f;
    result = func_1515548C(&spawn.packet, 0xC, 0, 0, 0x10, arg1, arg2);
    if (result != NULL) {
        func_10022EC0(result + 0x70, &spawn.motion, sizeof(spawn.motion));
    }
}
f32 func_15047D60(f32);
f32 randomUnitFloat(void);
extern s32 (*D_8008FCD0[])(void);
extern f32 D_800A0860, D_800A0874;
extern f32 frameDelta;

typedef struct GameFC9E0Position2 {
    f32 x, y;
} GameFC9E0Position2;

typedef struct GameFC9E0SpawnPacket {
    GameFC9E0Position2 position;
    f32 scaleX, scaleY;
    s8 selector;
    u8 pad11;
    s16 lifetime, flags, field16, field18;
    u8 color0, color1, color2, color3, color4;
    u8 color5, color6, color7, color8, color9;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    s8 field40, field41;
    u8 pad42[2];
    s8 field44;
    u8 pad45[3];
    f32 field48, field4C, field50, field54;
} GameFC9E0SpawnPacket;

typedef struct GameFC9E0Motion {
    f32 x, y, z, height;
} GameFC9E0Motion;

typedef struct GameFC9E0State {
    u8 flags;
    u8 pad01[3];
    f32 phase, originX, deltaX;
} GameFC9E0State;

typedef struct D8WFC9E0Actor {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    GameFC9E0Position2 position;
    u8 pad18[0x58];
    GameFC9E0State state;
} D8WFC9E0Actor;

s32 func_150CF800(D8WFC9E0Actor *effect) {
    f32 phase;
    GameFC9E0SpawnPacket packet;
    GameFC9E0Motion motion;
    GameFC9E0State *state;
    u8 flags1;
    s8 count;
    s8 selectedCount;
    u32 random;

    state = &effect->state;
    if (state->flags & 1) {
        state->phase += D_800A0860 * frameDelta;
        phase = state->phase;
        if (phase >= 1.0f) {
            state->phase = 1.0f;
            state->flags &= 0xFFFE;
            selectedCount = (randomU32() & 3) + 2;
            motion.height = effect->position.y + 15.0f;
            count = selectedCount;
            packet.position = effect->position;
            packet.field16 = 0xC;
            packet.field18 = 0x15;
            packet.color0 = 0;
            packet.color1 = 0xFF;
            packet.color2 = 0xFF;
            packet.color3 = 0xFF;
            packet.color5 = 0xFF;
            packet.color6 = 0xFF;
            packet.color7 = 0xFF;
            packet.color8 = 0xFF;
            packet.color9 = 0xFF;
            packet.field24 = 0;
            packet.field28 = 0x200004;
            packet.field2C = 0x9F0601;
            packet.field40 = 0;
            packet.field41 = 0xA;
            packet.field30 = 0x17;
            packet.field34 = 0x44;
            packet.field38 = 0x80;
            packet.field3C = 0x20;
            packet.field44 = maxPlayerIndex;
            packet.field48 = packet.field4C = 1.0f;
            packet.field50 = packet.field54 = 0.0f;
            if (selectedCount > 0) {
                phase = 2.0f; // FAKE: phase reused as the constant 2.0f radius scale; a literal 2.0f (fdiff 1, 1824 bytes) and a separate local both change the frame
                do {
                    void *result;

                    packet.color4 = randomU32() % 101 + 0x9B;
                    packet.selector = D_8008FCD0[2]();
                    random = randomU32();
                    yawRadiusToXZOffset((random % 65) - 0xA0, randomUnitFloat() * phase + 2.5f, &motion.x, &motion.y);
                    motion.z = randomUnitFloat() * 0.3330000042915344f + 0.40400001406669617f;
                    packet.scaleX = packet.scaleY = randomUnitFloat() * 1.7899999618530273f + 1.6999999284744263f;
                    packet.lifetime = randomU32() % 26 + 0x1E;
                    if (randomU32() & 1) {
                        flags1 = 2;
                    } else {
                        flags1 = 0;
                    }
                    if (randomU32() & 1) {
                        random = 4; // FAKE: random reused for the burst flag bit (also the else branch); a separate flag local gives 1856 bytes (fdiff 1)
                    } else {
                        random = 0;
                    }
                    packet.flags = random | 1 | (s16)flags1 | 0x38; // FAKE: (s16) on the u8 flag burns two ugen ring temps between the ORs (as1 deletes the sll/sra) -> t4/t9/t7
                    result = func_1515548C(&packet, 0xD, 0, 0, 0x10, effect->field0C, effect->field01);
                    if (result != NULL) {
                        func_10022EC0((u8 *)result + 0x70, &motion, sizeof(motion));
                    }
                    count--;
                } while (count > 0);
            }
            phase = state->phase;
        }
        effect->position.x = state->originX + phase * state->deltaX;
        effect->position.y = func_15047D60(state->phase * D_800A0874) * -17.5f + 72.0f;
    }
    return 1;
}
void func_150CFBEC(u8 *effect, f32 *payload, u8 message) {
    GameFC9E0State *state;

    state = &((D8WFC9E0Actor *)effect)->state;
    if (message == 0x52) {
        state->flags |= 1;
        state->phase = 0.0f;
        state->originX = ((D8WFC9E0Actor *)effect)->position.x;
        state->deltaX = *payload - ((D8WFC9E0Actor *)effect)->position.x;
    }
}
void func_150CFC38(f32 targetX) {
    f32 payload;

    payload = targetX;
    func_1515572C(&payload, 0x52);
}
