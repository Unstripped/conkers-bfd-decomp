#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_124260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150F6DE4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150F739C(u8 *arg0);

void func_150F6DB0(void *actor) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = actor;
    sp.sp1C = *(u8 *)((u8 *)actor + 0x3B);
    func_151494E0(&sp, 0x3E);
}
typedef struct Game124260Copy3 {
    s32 words[3];
} Game124260Copy3;

typedef struct Game124260Spawn {
    void *owner;
    u8 channel;
    u8 pad5[3];
    void *children[2];
    u8 pad10[0x64];
    u8 active;
    u8 pad75[3];
} Game124260Spawn;

typedef struct Game124260Descriptor {
    s32 flags;
    s32 field4;
    s16 type;
    s16 duration;
    s32 fieldC;
    s32 field10;
    u8 color[4];
    u8 secondary[4];
    u8 opacity;
    u8 amount;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Game124260Copy3 vector30;
    Game124260Copy3 vector3C;
    Game124260Copy3 vector48;
    f32 field54;
    s32 field58;
    s32 field5C;
    u8 field60;
    u8 field61;
    s8 field62;
    s8 field63;
    u8 field64;
    u8 field65;
    u8 field66;
    u8 pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} Game124260Descriptor;

void *func_10022EC0(void *, const void *, u32);
extern Game124260Copy3 D_800A5480;

void *func_150F6DE4(void *actor) {
    Game124260Spawn spawn;
    u8 i;
    u8 *result;
    Game124260Spawn *target;

    spawn.owner = actor;
    spawn.channel = *((u8 *)actor + 0x3B);
    for (i = 0; i < 2; i++) {
        spawn.children[i] = NULL;
    }
    spawn.active = 0;
    result = effectTimedCreate(300, -1, 0x43, -1, 0, 0x37, 0x78, 255, 1);
    if (result != NULL) {
        target = (Game124260Spawn *)(result + 0x28);
        func_10022EC0(target, &spawn, sizeof(spawn));
        {
            Game124260Descriptor descriptor;

            descriptor.type = 0x4417;
            descriptor.flags = 0x200004;
            descriptor.field4 = 0;
            descriptor.duration = 300;
            descriptor.fieldC = 0;
            descriptor.field10 = 0;
            descriptor.color[0] = 255;
            descriptor.color[1] = 255;
            descriptor.color[2] = 255;
            descriptor.color[3] = 255;
            descriptor.opacity = 255;
            descriptor.field2C = 1511.0f;
            descriptor.field28 = 1511.0f;
            descriptor.vector30 = D_800A5480;
            descriptor.vector3C = D_800A5480;
            descriptor.vector48 = D_800A5480;
            descriptor.field1E = 1;
            descriptor.field20 = 255;
            descriptor.field22 = 1;
            descriptor.field58 = 0x64C000;
            descriptor.field60 = 8;
            descriptor.field61 = 6;
            descriptor.field62 = -1;
            descriptor.field63 = -1;
            descriptor.field64 = 3;
            descriptor.field65 = 0;
            descriptor.field5C = 0;
            descriptor.field66 = 255;
            descriptor.field68 = 10;
            descriptor.amount = 100;
            descriptor.secondary[0] = 0;
            descriptor.secondary[1] = 0;
            descriptor.secondary[2] = 255;
            descriptor.secondary[3] = 255;
            descriptor.field54 = 0.0f;
            descriptor.field24 = 1.0f;
            descriptor.field6C = 20.0f;
            target->children[0] = func_15130280(&descriptor, 1, NULL, 0, result[0xC], result[1]);
            descriptor.secondary[0] = 255;
            descriptor.secondary[1] = 0;
            descriptor.secondary[2] = 0;
            descriptor.secondary[3] = 255;
            target->children[1] = func_15130280(&descriptor, 1, NULL, 0, result[0xC], result[1]);
        }
    }
    return result;
}

typedef struct Game124260Owner {
    s32 live;
    u8 pad4[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 channel;
} Game124260Owner;

typedef struct Game124260Child {
    u8 pad0[0x40];
    Game124260Copy3 position;
    u8 pad4C[0x28];
    s8 mode;
} Game124260Child;

typedef struct Game124260Root {
    u8 pad0[0xE];
    s16 status;
    u8 pad10[0x18];
    Game124260Spawn state;
} Game124260Root;

void actorGetFacingBasis(void *, void *, void *, void *, f32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
extern f32 D_800D9A50[3];
extern f32 D_800A1BB4, D_800A1BB8;
extern u8 D_800C35EA;

void func_150F706C(Game124260Root *effect) {
    Game124260Spawn *state;
    Game124260Owner *owner;
    struct {
        Game124260Copy3 copied;
        Vec3f position;
    } work;

    owner = effect->state.owner;
    state = &effect->state;
    if (owner->live == 0 || owner->channel != state->channel) {
        effect->status = -1;
        return;
    }
    if (D_800C35EA == 1) {
        if (state->children[0] != 0 && state->children[1] != 0) {
            ((Game124260Child *)state->children[0])->mode = 3;
            ((Game124260Child *)state->children[1])->mode = 3;
        }
    } else {
        work.position.x = owner->position.x;
        work.position.y = owner->position.y + 46.0f;
        work.position.z = owner->position.z;
        actorGetFacingBasis(owner, D_800D9A50, 0, 0, 0.0f);
        D_800D9A50[0] *= D_800A1BB4;
        D_800D9A50[1] *= D_800A1BB4;
        D_800D9A50[2] *= D_800A1BB4;
        func_15081690(owner, work.position.x, work.position.y, work.position.z,
            D_800D9A50[0], D_800D9A50[1], D_800D9A50[2], state->pad10,
            D_800A1BB8, 0, 0, 1, -1, 0, 0);
        state->active |= 1;
        if (state->children[0] != 0 && state->children[1] != 0) {
            if (state->pad10[0x59] == 0) {
                ((Game124260Child *)state->children[1])->mode = 3;
                ((Game124260Child *)state->children[0])->mode =
                    ((Game124260Child *)state->children[1])->mode;
                return;
            }
            work.copied = *(Game124260Copy3 *)(state->pad10 + 8);
            ((Game124260Child *)state->children[1])->position = work.copied;
            ((Game124260Child *)state->children[0])->position = work.copied;
            if (state->pad10[0x59] == 1) {
                ((Game124260Child *)state->children[0])->mode = -1;
                ((Game124260Child *)state->children[1])->mode = 3;
                return;
            }
            if (actorViewOpacity(*(u8 **)state->pad10, 0) < 255) {
                ((Game124260Child *)state->children[0])->mode = -1;
                ((Game124260Child *)state->children[1])->mode = 3;
                return;
            }
            func_1502EA98(*(u8 **)state->pad10, 255, 0, 0, 127, 0, 16);
            ((Game124260Child *)state->children[0])->mode = 3;
            ((Game124260Child *)state->children[1])->mode = -1;
        }
    }
}
void func_15149514(s32, u8, s32, s32, s32);

void func_150F7310(void *effect, void *message, u8 messageType) {
    u8 *temp_a2;

    temp_a2 = (u8 *)effect + 0x28;
    if (messageType == 0x3E) {
        if (*(s32 *)temp_a2 == *(s32 *)message) {
            goto hit;
        }
        if (temp_a2[4] == ((u8 *)message)[4]) {
        hit:
            effectNodeDestroy(effect);
        }
    } else {
        func_15149514((s32) message, messageType, (s32) temp_a2, (s32) (temp_a2 + 4), (s32) effect);
    }
}
/* Call context: actorRemoveEffectsByObject: unique active project prototype */

void func_150F739C(u8 *effect) {
    s32 var_s0;
    void *temp_a0;
    u8 *state;

    state = (u8 *)effect;
    state += 0x28;
    var_s0 = 0;
    do {
        temp_a0 = ((void **)(state + 8))[var_s0];
        if (temp_a0 != 0) {
            effectNodeDestroy(temp_a0);
        }
        var_s0++;
        var_s0 &= 0xFF;
    } while (var_s0 < 2);
    actorRemoveEffectsByObject(effect, *(void **)state);
}
void func_150F740C(void *effect) {
    func_150F739C(effect);
    effectNodeDestroyWithViewBuffers(effect);
}
void func_150F7438(void *effect) {
    func_150F739C(effect);
    effectNodeFreeWithViewBuffers(effect);
}
