#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_80B80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150538CC
 * - func_15054F74
 * - func_1505528C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game80B80Object {
    s32 field_0;
    u8 pad4[0xE0];
    s16 field_E4;
    s16 field_E6;
} Game80B80Object;

void func_150536D0(Game80B80Object *actor) {
    actor->field_0 = 0xD;
    actor->field_E4 = 0;
    actor->field_E6 = 0;
}
void func_150536E8(void *actor) {
    struct127 *obj = (struct127 *)actor;
    obj->yawDegrees = (f32) ((f32) (s16) (*(u16 *)((u8 *)actor + 0x7A) + 0x4000) * 0.005493164f);
}
void func_1505371C(void *actor) {
    struct127 *obj = (struct127 *)actor;
    obj->yawDegrees = (f32) ((f32) (s16) (*(u16 *)((u8 *)actor + 0x7A) + 0x4000) * 0.005493164f);
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15053750(u8 *actor) {
    struct127 *obj = (struct127 *)actor;
    f32 delta;
    f32 limit;

    delta = *(f32 *)(actor + 0x154) - obj->xz_scale;
    if (delta != 0.0f) {
        limit = *(f32 *)(actor + 0x15C);
        if (fabsf(delta) < limit) {
            actorSetScale(actor, *(f32 *)(actor + 0x154), obj->y_scale);
        } else {
            actorSetScale(actor, obj->xz_scale + ((delta < 0.0f) ? -1 : 1) * limit, obj->y_scale);
        }
    }
    delta = *(f32 *)(actor + 0x158) - obj->y_scale;
    if (delta != 0.0f) {
        limit = *(f32 *)(actor + 0x15C);
        if (fabsf(delta) < limit) {
            actorSetScale(actor, obj->xz_scale, *(f32 *)(actor + 0x158));
        } else {
            actorSetScale(actor, obj->xz_scale, obj->y_scale + ((delta < 0.0f) ? -1 : 1) * limit);
        }
    }
}
/* Call context: actorDestroy: unique active project prototype */
void actorDestroy(u8 *, s32);

void func_15053894(u8 *actor) {
    if (++actor[0x7F] >= 0x1F) {
        actorDestroy(actor, 1);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_80B80/func_150538CC.s")
void func_150548D8(s32 unused) {

}
s32 func_10010344(s32, void *, u32, s16, s32);
extern s8 playerActorCount;
extern u8 actors;

void func_150548E4(u8 *actor) {
    struct127 *obj = (struct127 *)actor;
    u8 *other;
    s32 i;
    s32 sfx;

    other = &actors + (obj->linkedActorSlot - 1) * 0x32C;
    for (i = 0; i < playerActorCount; i++) {
        if (((actor - &actors) / 0x32C + 1 == (&actors)[i * 0x32C + 0x274]) && (other[0x232] == 1)) {
            *(s32 *)(other + 0x218) = 0;
            if (randomU32() & 1) {
                other[0x232] = 2;
                sfx = 0x1DB;
            } else {
                other[0x232] = 3;
                sfx = 0x1DC;
            }
            func_10010344(sfx & 0xFFFF, other, 0x7D00, 0x1F4, 0x9C4);
        }
    }
}
void func_15054A0C(u8 *actor) {
    void *animation;

    animation = *(void **)((u8 *)actor + 0x2D0);
    if ((animation != 0) && ((*(f32 *)((u8 *)animation + 0x18) - 1.0f) <= *(f32 *)((u8 *)animation + 8))) {
        actorDestroy(actor, 0);
    }
}
void func_15054A5C(u8 *actor, void *target) {
    *(s8 *)((u8 *)*(void **)((u8 *)target + 0x31C) + 0x11A) = 0;
    func_151027E8(target);
    actorDestroy(actor, 0);
}
void actorStartAnimation(u8 *, s32, f32, f32, f32, f32, s32);
s32 actorStartActionList(u8 *, s32, f32, s32);
void actorStopActionList(u8 *, s32);
void func_1507C324(void *, void *);
s32 func_151026BC(void *, s16, u8, u8, u8, s32);
void func_15188810(u8 *, s32, s32);
extern u16 **playerPadTable;

void func_15054A94(u8 *actor) {
    u8 *anim;
    u8 *other;
    u8 *otherAnim;
    s32 motion;
    s32 attach;
    s32 action;
    s32 hold;
    s32 enter;
    u8 *state;
    s32 index;
    u8 ready;

    anim = *(u8 **)(actor + 0x2D0);
    if (anim == NULL || ((struct127 *)actor)->linkedActorSlot == 0) {
        return;
    }
    other = &actors + (((struct127 *)actor)->linkedActorSlot - 1) * 0x32C;
    otherAnim = *(u8 **)(other + 0x2D0);
    if (otherAnim == NULL) {
        return;
    }
    if (((struct127 *)actor)->id == 0x41) {
        if (*(u16 *)(other + 0x84) != 0x48 && *(u16 *)(other + 0x84) != 0x4B) {
            actorDestroy(actor, 0);
            return;
        }
        if (((struct127 *)actor)->animationIndex.uh == 0 && *(f32 *)(anim + 8) == 0.0f) {
            func_15188810(actor, 0x64, 0);
        }
        if (((struct127 *)actor)->animationIndex.uh == 0 && *(u16 *)(other + 0x84) == 0x4B) {
            actorStartAnimation(actor, 1, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        }
        if (((struct127 *)actor)->animationIndex.uh == 1 && *(f32 *)(anim + 0x18) - 1.0f <= *(f32 *)(anim + 8)) {
            actorDestroy(actor, 0);
        }
        return;
    }
    if (((struct127 *)actor)->id != 0x1D && ((struct127 *)actor)->id != 0x6E && ((struct127 *)actor)->id != 0x2F) {
        return;
    }
    if (((struct127 *)actor)->linkedActorSlot == 0 || other[0x65] != 0 || other[0x1CA] == 0) {
        func_15054A5C(actor, other);
        return;
    }
    state = *(u8 **)(other + 0x31C);
    if (state[0x78] != 0x12 && state[0x78] != 0x18 && state[0x78] != 0x41 && state[0x11A] != 3) {
        func_15054A5C(actor, other);
        return;
    }
    if (((struct127 *)actor)->id == 0x1D) {
        enter = 0xC4;
        hold = 0xC7;
        action = 0x39;
    } else if (((struct127 *)actor)->id == 0x6E) {
        enter = 0xFB;
        hold = 0xFC;
        action = 0x51;
    } else {
        enter = 0x2C8;
        hold = 0x2C9;
        action = 0x51;
    }
    if (other[0x13C] != 0) {
        func_15054A5C(actor, other);
        return;
    }
    if (((struct127 *)actor)->id == 0x1D && other[0x104] != 0) {
        func_15054A5C(actor, other);
        return;
    }
    attach = 1;
    if (hold == *(u16 *)(other + 0x84)) {
        motion = 2;
        if (*(s32 *)(actor + 0x2E4) == 0) {
            if (*(f32 *)(otherAnim + 8) >= 6.0f && *(f32 *)(otherAnim + 8) < 11.0f) {
                *(s32 *)(actor + 0x2E4) = 1;
                actorStartActionList(actor, action, 1.0f, 0);
            }
        } else if (*(f32 *)(otherAnim + 8) >= 11.0f) {
            *(s32 *)(actor + 0x2E4) = 0;
            actorStopActionList(actor, action);
        }
    } else {
        if (*(s32 *)(actor + 0x2E4) == 1) {
            *(s32 *)(actor + 0x2E4) = 0;
            actorStopActionList(actor, action);
        }
        if (enter == *(u16 *)(other + 0x84)) {
            motion = 0;
        } else if (*(u16 *)(other + 0x84) == 0xC6) {
            motion = 3;
        } else {
            motion = 1;
            attach = 0;
        }
    }
    actorStartAnimation(actor, motion & 0xFFFF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    if (attach) {
        func_1507C324(actor, other);
    }
    state = *(u8 **)(other + 0x31C);
    if (state[0x78] == 0x12) {
        ready = 1;
    } else {
        ready = state[0x197];
        if (state[0x84] == 0) {
            index = (other - &actors) / 0x32C;
            if (index < 4 && !(*playerPadTable[index] & 0x10)) {
                ready = 0;
            }
        }
    }
    if (*(u16 *)(other + 0x84) == 0x10A && *(s16 *)(otherAnim + 0x3C) <= 0 && ready &&
        (*(u16 *)(state + 0x8A) & 0x2000)) {
        if (*(s32 *)(actor + 0x2E8) == 0) {
            func_151026BC(other, -1, 3, 1, 0xFF, 1);
            *(s32 *)(actor + 0x2E8) = 1;
        }
    } else if (*(s32 *)(actor + 0x2E8) == 1) {
        *(s32 *)(actor + 0x2E8) = 0;
        func_151027E8(other);
    }
}
s32 func_15052F9C(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(u8 *, f32, f32, s32, s32);
void computeDirectionOffset(u16, f32, f32, f32 *, f32 *, f32 *);
s32 yawFromXZDelta(f32, f32, s32);
void func_1508B20C(f32, f32, f32, f32);
void func_10010154(s32, void *, s32, s32, s32);
extern u8 multiplayerActive, currentActorIndex;
extern s32 contactSlotMask, frameTicks;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15054F74 CURRENT (989) */
void func_15054F74(u8 *arg0) {
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    register f32 x, z;
    register s32 desired;
    register s32 step;
    s32 kind;
    u16 mode;

    kind = arg0[4];
    if (kind == 12) {
        if (currentActorIndex + 1 != ((u8 *)&actors)[arg0[0x124] * 0x32C + 0x65]) {
            if (arg0[0x232] == 0x12) {
                func_15052F9C(arg0, 50.0f, 0, 4, 0, 12, 0, 8, 0, 0);
                return;
            }
            if ((contactSlotMask & 1) && (*(s32 *)(arg0 + 0x25C) & 0x400)) {
                arg0[0x124] = 0;
                func_1505327C(arg0, 39.0f, 3.0f, 0x12, 0);
            }
        }
    } else if (kind == 0x4B) {
        computeDirectionOffset(*(u16 *)(arg0 + 0x7A) ^ 0x8000, 500.0f, 0.0f,
            &offsetX, &offsetZ, &offsetY);
        x = *(f32 *)(arg0 + 0x14);
        z = *(f32 *)(arg0 + 0x1C);
        mode = *(u16 *)(arg0 + 0x84);
        *(u32 *)(arg0 + 0x2EC) =
            ((u32)(s32)((f32)(s16)(s32)x + offsetX) << 16) |
            ((u32)(s32)((f32)(s16)(s32)z + offsetZ) & 0xFFFF);
        if (mode != 15) {
            desired = (s16)yawFromXZDelta(*(f32 *)((u8 *)&actors + 0x14) - x,
                z - *(f32 *)((u8 *)&actors + 0x1C), 0);
        } else {
            desired = (s16)(*(u16 *)(arg0 + 0x7A) - 0x800);
        }
        step = *(u16 *)(arg0 + 0x7A);
        desired = (s16)(desired - step);
        *(u16 *)(arg0 + 0x7A) = step + desired / 3;
        *(f32 *)(arg0 + 0x14C) = 2.0f;
        *(f32 *)(arg0 + 0x150) = 2.0f;
        *(f32 *)(arg0 + 0x40) = 90.0f;
        return;
    } else if (kind == 0x1B || kind == 0x7E) {
        desired = *(s32 *)(arg0 + 0x2E4);
        if (desired != 0) {
            if (multiplayerActive != 0) {
                func_1508B20C(*(f32 *)(arg0 + 0x14), *(f32 *)(arg0 + 0x18),
                    *(f32 *)(arg0 + 0x1C), 900.0f);
                desired = *(s32 *)(arg0 + 0x2E4);
            }
            step = frameTicks;
            if (step < desired) {
                if (desired >= 120 && desired < (s32)((u32)step + 120)) {
                    func_10010154(0x3A1, arg0, 0x7D00, 500, 1000);
                    step = frameTicks;
                    desired = *(s32 *)(arg0 + 0x2E4);
                }
                *(s32 *)(arg0 + 0x2E4) = (u32)desired - (u32)step;
                return;
            }
            arg0[0x232] = 6;
            *(s32 *)(arg0 + 0x218) = 0;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15054F74 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_80B80/func_15054F74.s")

void func_15055260(void *actor, void *target, s32 arg2) {
    func_150335C8(actor, target, 0x4D, arg2, 0, 0);
}
f32 func_150484A0(f32, f32);
s32 func_15081574(s32, f32, f32, void **, s32, s32);
s32 func_1505C7D8(u8 *, s32);
void func_15059C84(void *);
void func_1505A770(void *);
void func_15058898(u8 *, s32);
void actorResolveGroundContact(u8 *, f32);
void func_1514AD9C(Vec3f *, s32, s32);
void func_1506E5FC(void);
void func_10010630(u16, void *, s32, s32, s32);
void func_151DCDE0(f32 *, s32, s32);
void func_1503192C(u8 *, s32, s32, s32);
void func_1512D748(void *, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_10010A3C(void *);
extern s32 commandArg;
extern struct108 *cameras;
extern f32 D_80099408;
extern f32 D_8009940C;
extern f32 D_80099410;
extern f32 D_80099414;

#define SQ(v) ((v) * (v))

void func_1505528C(u8 *actor) {
    f32 x;
    f32 y;
    f32 z;
    f32 dist;
    s32 type;
    f32 offset;
    s32 hit;
    s32 alpha;
    void *target;
    f32 curY;
    s32 pad[2];
    f32 pos[3];

    type = *(u16 *)(actor + 0x278);
    hit = 0;
    offset = 0.0f;
    switch (type) {
        case 0x1F:
            ((struct127 *)actor)->pitchDegrees += ((struct127 *)actor)->xz_velocity * (f32) frameTicks;
            if (*(s32 *)(actor + 0x2E4) == 1) {
                func_10010344(0x230, actor, 0x7D00, 0x1F4, 0x9C4);
                *(s32 *)(actor + 0x2E4) = 0;
            }
            break;
        case 0x42: {
            s32 count;

            offset = 25.0f;
            if (((struct127 *)actor)->gravity && ((((struct127 *)actor)->y_velocity > 0.0f) || (((struct127 *)actor)->heightAboveGround > offset))) {
                ((struct127 *)actor)->pitchDegrees = -func_150484A0(((struct127 *)actor)->y_velocity, ((struct127 *)actor)->xz_velocity) * D_80099408;
            }
            count = func_15081574((s32) actor, 40.0f, 10.0f, &target, 0xF, 0x53);
            if (count != 0) {
                func_15055260(actor, target, count - 1);
                actorDestroy(actor, 1);
                return;
            }
            break;
        }
        case 0x4E:
            offset = 25.0f;
            if (((struct127 *)actor)->heightAboveGround > offset) {
                ((struct127 *)actor)->pitchDegrees += (f32) (frameTicks * 3);
            }
            break;
        case 0x35:
            ((struct127 *)actor)->pitchDegrees += (f32) (frameTicks * 16);
            break;
        case 0x88:
            ((struct127 *)actor)->pitchDegrees = -func_150484A0(((struct127 *)actor)->y_velocity, ((struct127 *)actor)->xz_velocity) * D_8009940C;
            actor[0xD0] = 0x10;
            if (func_1505C7D8(actor, currentActorIndex) != 0) {
                actorDestroy(actor, 1);
                return;
            }
            break;
    }
    func_15059C84(actor);
    ((struct127 *)actor)->stunned = 1;
    func_1505A770(actor);
    x = *(f32 *)(actor + 0x14);
    y = *(f32 *)(actor + 0x18);
    z = *(f32 *)(actor + 0x1C);
    func_15058898(actor, *(s32 *)(actor + 0x30));
    if ((D_80099410 != ((struct127 *)actor)->groundY) && (*(f32 *)(actor + 0x18) <= ((struct127 *)actor)->groundY) && (((struct127 *)actor)->groundY <= *(f32 *)(actor + 0x30))) {
        ((struct127 *)actor)->xz_velocity *= D_80099414;
        *(s32 *)(actor + 0x2E4) = 2;
        ((struct127 *)actor)->gravity = 0.0f;
        ((struct127 *)actor)->y_velocity = -3.0f;
    } else if ((x != *(f32 *)(actor + 0x14)) || (y != *(f32 *)(actor + 0x18)) || (z != *(f32 *)(actor + 0x1C))) {
        hit = 1;
        if ((type == 0x1F) && (*(s32 *)(actor + 0x2E4) != 2)) {
            func_10010344((randomU32() % 5 + 0x3A4) & 0xFFFF, actor, 0x7D00, 0x1F4, 0x9C4);
        }
    }
    actorResolveGroundContact(actor, *(f32 *)(actor + 0x180));
    if (((struct127 *)actor)->heightAboveGround <= offset) {
        actor[0x7F]++;
        hit |= 2;
        if ((*(s32 *)(actor + 0x184) & 0x1F) == 0xE) {
            func_1514AD9C((Vec3f *) (actor + 0x14), 0xFF, 0);
            actorDestroy(actor, 1);
            return;
        }
        if (type == 0x42) {
            f32 ratio;

            commandArg = 0xFF0100B0;
            if (((struct127 *)actor)->gravity) {
                func_1506E5FC();
            }
            ((struct127 *)actor)->gravity = 0.0f;
            ((struct127 *)actor)->y_velocity = 0.0f;
            ((struct127 *)actor)->xz_velocity = 0.0f;
            curY = *(f32 *)(actor + 0x18);
            ratio = curY - *(f32 *)(actor + 0x30);
            *(f32 *)(actor + 0x18) = *(f32 *)(actor + 0x180) + offset;
            if (ratio) {
                ratio = (*(f32 *)(actor + 0x18) - *(f32 *)(actor + 0x30)) / ratio;
            } else {
                ratio = 0.0f;
            }
            *(f32 *)(actor + 0x14) = (*(f32 *)(actor + 0x14) - *(f32 *)(actor + 0x2C)) * ratio + *(f32 *)(actor + 0x2C);
            *(f32 *)(actor + 0x1C) = (*(f32 *)(actor + 0x1C) - *(f32 *)(actor + 0x34)) * ratio + *(f32 *)(actor + 0x34);
        } else if (*(f32 *)(actor + 0x18) < ((struct127 *)actor)->groundY) {
            ((struct127 *)actor)->gravity = 0.0f;
            ((struct127 *)actor)->y_velocity = 0.0f;
            ((struct127 *)actor)->xz_velocity = 0.0f;
        } else if ((((struct127 *)actor)->y_velocity > 5.0f) && (type == 0x1F) && (*(s32 *)(actor + 0x2E4) != 2)) {
            func_10010344(0x39E, actor, 0x7D00, 0x1F4, 0x9C4);
            *(s32 *)(actor + 0x2E4) = 2;
        }
    }
    ((struct127 *)actor)->yawDegrees = (f32) (((struct127 *)actor)->movingAngle + 0x4000) * 0.005493164f;
    if ((hit != 0) && (type == 0x35)) {
        func_10010630(0x360, actor, 0x4E20, 0x1F4, 0x9C4);
        if (((struct127 *)actor)->groundY < *(f32 *)(actor + 0x18)) {
            pos[0] = *(f32 *)(actor + 0x14);
            pos[1] = *(f32 *)(actor + 0x18) + 20.0f;
            pos[2] = *(f32 *)(actor + 0x1C);
            func_151DCDE0(pos, 0xFF, 1);
        }
        actorDestroy(actor, 1);
        return;
    }
    if ((--actor[0x83] == 0) || (actor[0x7F] >= 0x1F)) {
        actorDestroy(actor, 1);
        return;
    }
    if (actor[0x83] < 10) {
        alpha = (actor[0x83] * 255) / 10;
    } else if (actor[0x7F] >= 21) {
        alpha = ((30 - actor[0x7F]) * 255) / 10;
    } else {
        alpha = 255;
    }
    func_1503192C(actor, type, alpha, 0);
    if (type == 0x1F) {
        dist = SQ(cameras->z_position - *(f32 *)(actor + 0x1C)) + (SQ(cameras->y_position - *(f32 *)(actor + 0x18)) + SQ(cameras->x_position - *(f32 *)(actor + 0x14)));
        if (dist < 900.0f) {
            func_1512D748(cameras, 8, 0);
            func_10010F88(0x2E1, 0x6D60, 0, 0, 0, *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), 500, 1000);
            func_10010A3C(actor);
            actorDestroy(actor, 1);
        }
    }
}
extern u16 impactSoundIds[];

void func_15055A2C(s32 unused, f32 x, f32 y, f32 z, s32 arg4) {
    s32 snd;
    s32 vol;
    vol = 1000;
    snd = 0x60D;
    if (arg4 == 1) {
        vol = 100;
    } else {
        snd = impactSoundIds[randomU32() % 6];
    }
    func_10010F88(snd, 0x7FBC, (s16)(randomU32() % 500), 0, 0, x, y, z, vol, 3000);
}
/* Call context: actorStartAnimation: unique active project prototype */

void func_15055B0C(u8 *actor, s32 timer) {
    struct127 *obj = (struct127 *)actor;
    *(s32 *)actor = 0x27;
    actorStartAnimation(actor, (s32) obj->animationIndex.uh, 0.0, 0.0f, 0.0f, 0.0f, 0);
    *(s16 *)((u8 *)actor + 0xE4) = 0;
    *(s16 *)((u8 *)actor + 0xE6) = 0;
    *(s16 *)((u8 *)actor + 0x21C) = (s16) timer;
}
/* Call context: actorDestroy: unique active project prototype */
extern u8 frameSteps;
extern s32 frameTicks;

void func_15055B64(u8 *actor) {
    struct127 *obj = (struct127 *)actor;
    u16 timer;

    obj->yawDegrees = (f32) ((f32) (s16) (*(u16 *)((u8 *)actor + 0x7A) + 0x4000) * 0.005493164f);
    *(s32 *)((u8 *)actor + 0xF8) = (s32) (*(s32 *)((u8 *)actor + 0xF8) | 0x01000000);
    timer = *(u16 *)((u8 *)actor + 0x21C);
    if ((s32) frameSteps < (s32) timer) {
        *(u16 *)((u8 *)actor + 0x21C) = (u16) (timer - frameTicks);
        return;
    }
    *(u16 *)((u8 *)actor + 0x21C) = 0U;
    if (*(s32 *)((u8 *)actor + 0x1D4) == 0) {
        actorDestroy(actor, 1);
    }
}
/* Call context: actorDestroy: unique active project prototype */
extern f32 frameDelta;

void func_15055BF8(u8 *actor) {
    struct127 *obj = (struct127 *)actor;
    obj->yawDegrees = (f32) ((f32) (s16) (*(u16 *)((u8 *)actor + 0x7A) + 0x4000) * 0.005493164f);
    *(s32 *)((u8 *)actor + 0xF8) = (s32) (*(s32 *)((u8 *)actor + 0xF8) | 0x01000000);
    obj->y_position = (f32) (obj->y_position - frameDelta);
    if (obj->y_position < (*(f32 *)((u8 *)actor + 0x180) - 100.0f)) {
        actorDestroy(actor, 0);
    }
}
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 actorResolveSoundCommand(u8 *, s32 *, s32);
void actorPlaySound();
void func_1507CD64(u8 *, s32);
extern f32 D_80099418;

void func_15055C88(u8 *actor) {
    s32 sp2C;

    sp2C = 0x2007E4;
    if (!(*(s32 *)(actor + 0x9C) & 0x1000) && actorResolveSoundCommand(actor, &sp2C, 1) != 0) {
        actorPlaySound(sp2C, actor);
    }
    *(s8 *)(*(u8 **)(actor + 0x31C) + 0x36) = 0x64;
    func_1506160C(actor, 2, 0, 6, 0);
    ((struct127 *)actor)->disable_run = 0xC8;
    actor[0x83] = 0xC8;
    ((struct127 *)actor)->fallStartY = D_80099418;
    *(s32 *)actor = 0x29;
    ((struct127 *)actor)->gravity = 0.0f;
    ((struct127 *)actor)->y_velocity = 0.0f;
    ((struct127 *)actor)->xz_velocity = 0.0f;
    func_1507CD64(actor, 9);
}
void func_1506D538(void);
extern f32 D_8009941C;
extern u16 D_800D18A0;

void func_15055D48(u8 *actor) {
    struct127 *obj = (struct127 *)actor;
    f32 scale;

    (*(u8 **)(actor + 0x31C))[0x36] += frameSteps;
    if ((*(u8 **)(actor + 0x31C))[0x36] >= 0x8D) {
        if ((D_800D18A0 |= (1 << ((actor - &actors) / 812))) != 0) {
            obj->immune = 0xFF;
            obj->stunned = 0xFF;
            obj->disable_run = 0xFF;
            *(s32 *)(actor + 0xF8) |= 0x200;
            *(s16 *)(actor + 0xE4) = 0;
            *(s16 *)(actor + 0xE6) = 0;
            actor[7] = 0;
            obj->health = 0;
            *(s32 *)actor = 5;
            obj->xz_velocity = 0.0f;
            obj->y_velocity = 0.0f;
            obj->gravity = 0.0f;
            return;
        }
        func_1506D538();
    }
    scale = D_8009941C;
    obj->health = 0;
    obj->xz_scale *= scale;
    obj->y_scale *= scale;
    obj->xz_velocity *= scale;
}
