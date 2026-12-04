// func_150642AC (src/game/game_90840.c): stage 5: full=123 text=121 reloc=2 shape=14; D9U first pass. Frame 0x70/s0/insn count 445 match. Levers found: explicit 'default: break;' after case 11 (keeps the b-to-join block), double literal 'speed = 1.0;' in the final field_84/field_4E arm (target materialises lui/mtc1 there instead of mov.s from the f18 1.0 constant), case order 1..6/8,9,10,12,11, unk2E4 hi/lo as s32 locals. Remaining: case 1 regs (target lw a1 packed; sra t3,a1/sll t4/sra a0 high; sll t6,a1/sra a1 low = expression-into-temps-then-move, mine pushes the first op into a0 and keeps the CSE load in v0) -> ugen ring 3 temps behind for the rest of the function; f-reload order after func_1505A250; mtx/matrices in a0/v1 swapped (case 5). jtbl_800997A0_game (12 words) owned by the switch.
/* D9U draft: Game90840Player below is the file's struct with pads split for the fields this function uses. */
typedef struct Game90840Player {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ s16 field_8;
    /* 0x00A */ u8 padA[4];
    /* 0x00E */ u16 field_E;
    /* 0x010 */ u8 pad10[7];
    /* 0x017 */ u8 field_17;
    /* 0x018 */ u8 pad18[2];
    /* 0x01A */ u8 field_1A;
    /* 0x01B */ u8 pad1B[8];
    /* 0x023 */ s8 field_23;
    /* 0x024 */ u8 pad24[4];
    /* 0x028 */ f32 field_28;
    /* 0x02C */ f32 field_2C;
    /* 0x030 */ u8 field_30;
    /* 0x031 */ u8 pad31;
    /* 0x032 */ u16 field_32;
    /* 0x034 */ u8 pad34[8];
    /* 0x03C */ u8 field_3C;
    /* 0x03D */ u8 pad3D[9];
    /* 0x046 */ s16 field_46;
    /* 0x048 */ u8 pad48[4];
    /* 0x04C */ u16 field_4C;
    /* 0x04E */ u8 field_4E;
    /* 0x04F */ u8 pad4F;
    /* 0x050 */ s8 field_50;
    /* 0x051 */ u8 pad51[0x24];
    /* 0x075 */ u8 field_75;
    /* 0x076 */ u8 pad76[2];
    /* 0x078 */ u8 playerMode;
    /* 0x079 */ u8 pad79[2];
    /* 0x07B */ u8 field_7B;
    /* 0x07C */ u8 field_7C;
    /* 0x07D */ u8 pad7D[7];
    /* 0x084 */ u8 field_84;
    /* 0x085 */ u8 pad85[0x10];
    /* 0x095 */ u8 field_95;
    /* 0x096 */ u8 pad96[0x19];
    /* 0x0AF */ u8 soundPending;
    /* 0x0B0 */ Game90840Hit hit;
    /* 0x114 */ u8 pad114[6];
    /* 0x11A */ u8 field_11A;
    /* 0x11B */ u8 pad11B[0x15];
    /* 0x130 */ Vec3f rayDirection;
    /* 0x13C */ Vec3f rayStart;
    /* 0x148 */ u8 pad148[0x24];
    /* 0x16C */ f32 heading;
    /* 0x170 */ f32 pitch;
    /* 0x174 */ u8 pad174[0x21];
    /* 0x195 */ u8 field_195;
    /* 0x196 */ u8 field_196;
    /* 0x197 */ u8 pad197;
    /* 0x198 */ u8 field_198;
    /* 0x199 */ u8 pad199[0x11];
    /* 0x1AA */ s16 count;
    /* 0x1AC */ u8 pad1AC[6];
    /* 0x1B2 */ u8 field_1B2;
    /* 0x1B3 */ u8 pad1B3;
    /* 0x1B4 */ u8 pending;
    /* 0x1B5 */ u8 pad1B5[0xB];
} Game90840Player;

extern u8 multiplayerActive;
extern s32 commandArg;
extern s32 D_800CC28C;
extern s32 currentLevel;
extern s32 unlockFlags;
extern f32 D_800997D0;
extern f32 D_800997D4;
extern f32 D_800997D8;
extern f32 D_800997DC;
extern f32 D_800997E0;
extern f32 D_800997E4;
void func_15074664(void);
struct127 *findActorById(s32);
void actorPlaySound(s32, void *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);

typedef struct D9UMtx {
    s16 i[4][4];
    u16 f[4][4];
} D9UMtx;

void func_150642AC(struct127 *actor, s32 flags, f32 arg2, s32 arg3, s32 arg4) {
    s32 anim;
    f32 speed;
    f32 startFrame;
    struct127 *other;
    D9UMtx *mtx;
    f32 deltaX;
    f32 deltaZ;
    f32 dist;
    s32 high;
    s32 low;
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;

    startFrame = 4.0f;
    anim = 0;
    speed = 1.0f;
    if (arg4 != 0) {
        flags &= ~0x4000;
        D_800CC28C &= ~0x4000;
    }
    if (((Game90840Player *)actor->playerData)->field_7B != 0) {
        switch (((Game90840Player *)actor->playerData)->field_7B) {
        case 1:
            high = (s16)(actor->unk2E4 >> 16);
            low = (s16)actor->unk2E4;
            actor->unk83 = 0xFF;
            actor->disable_run = 0xFF;
            actor->animationIndex.uh = 0;
            ((Game90840Player *)actor->playerData)->field_30 = 0xD;
            ((Game90840Player *)actor->playerData)->field_28 = high;
            ((Game90840Player *)actor->playerData)->field_2C = low;
            anim = 0x96;
            actor->movingAngle = actor->unk2E8;
            break;
        case 2:
            speed = D_800997D0;
            anim = 0xDD;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
            break;
        case 3:
            commandArg = 1;
            func_15074664();
            if (actor->in_water != 0 || (s32)actor->heightAboveGround != 0) {
                actorStartActionList(actor, 0x17, 1.0f, 0);
                actor->playerData->actionState = 2;
            } else {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->unk83 = 0xFF;
                speed = 3.0f;
                anim = 0x151;
                actor->playerData->actionState = 1;
            }
            break;
        case 4:
            commandArg = 0;
            func_15074664();
            if (actor->in_water != 0 || (s32)actor->heightAboveGround != 0) {
                actorStopActionList(actor, 0x17);
                actor->playerData->actionState = 0;
            } else {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->unk83 = 0xFF;
                speed = 3.0f;
                anim = 0x14E;
                actor->playerData->actionState = 3;
            }
            break;
        case 5:
            other = findActorById(0x6C);
            actor->unk81 = 1;
            if (other->unk2E4 == 0) {
                actor->fallStartY = actor->y_position;
                anim = 0x38;
                other->unk2E4 = 100;
            }
            if (other->unk2E4 >= 100) {
                mtx = &((D9UMtx *)other->matrices)[5];
                if (other->matrices != NULL) {
                    actor->y_position = mtx->i[3][1] + 20;
                }
            }
            if (flags & 0x8000) {
                if (other->unk2E4 == 100) {
                    other->unk2E4 = 0x7A;
                    other->unk2E8 = 0x7A;
                    anim = 0x16;
                    actorPlaySound(0x38E, actor);
                }
            }
            break;
        case 6:
        case 8:
            if (flags & 0x4000) {
                if (arg2 <= 0.0f) {
                    speed = 2.0f;
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFF;
                    anim = 0x33;
                }
            }
            break;
        case 9:
            anim = 0x22D;
            actor->disable_run = 0xFF;
            actor->unk83 = 0xFF;
            break;
        case 10:
            if (actor->heightAboveGround <= 1.0f) {
                anim = 0x19A;
                actor->unk83 = 0xFF;
            }
            actor->disable_run = 200;
            actor->disable_jump = 200;
            break;
        case 12:
            if (actor->heightAboveGround <= 1.0f) {
                anim = 0x2E7;
                actor->unk83 = 0xFF;
            }
            actor->disable_run = 200;
            actor->disable_jump = 200;
            break;
        case 11:
            deltaX = actor->x_position - D_800997D4;
            deltaZ = actor->z_position - 100.0f;
            dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
            if (dist < 1000.0f) {
                computeDirectionOffset(yawFromXZDelta(-deltaX, deltaZ, 0), 20.0f, 0.0f,
                                       &offsetX, &offsetZ, &offsetY);
                func_1505A250(offsetX, offsetZ, (1200.0f - dist) * D_800997D8,
                              &actor->unk16C, &actor->unk170);
            }
            break;
        default:
            break;
        }
        ((Game90840Player *)actor->playerData)->field_7B = 0;
    }
    if (((Game90840Player *)actor->playerData)->field_198 == 0 && anim == 0 && (flags & 0x4000) &&
        (((Game90840Player *)actor->playerData)->field_4E & 0xF) != 1 && arg2 <= 0.0f &&
        actor->disable_run != 0xFF) {
        if (actor->unk13C >= 100) {
            if (!(actor->unk25C & 0x20)) {
                anim = 0xD6;
                speed = D_800997DC;
                if (multiplayerActive) {
                    anim = 0x118;
                    speed = 1.0f;
                }
                if (currentLevel == 0x30) {
                    anim = 0x28D;
                }
                actor->unk83 = 0xFF;
                actor->disable_run = 0xFF;
            }
        } else if ((((Game90840Player *)actor->playerData)->field_75 == 0 &&
                    ((Game90840Player *)actor->playerData)->field_7C == 0) ||
                   ((Game90840Player *)actor->playerData)->field_4E == 2) {
            if (currentLevel != 0x2D && currentLevel != 0x2B && currentLevel != 0x30 &&
                currentLevel != 0x34) {
                anim = 0x33;
                if (((Game90840Player *)actor->playerData)->field_8 != 0) {
                    actor->unk83 = 0xFF;
                    actor->disable_run = 0xFF;
                    speed = D_800997E0;
                } else {
                    actor->unk83 = 0xFF;
                    if (!multiplayerActive) {
                        anim = 0x1DC;
                    } else if (unlockFlags & 0x400) {
                        anim = 0x355;
                    } else if (unlockFlags & 0x800) {
                        anim = 0x1DC;
                    } else {
                        anim = 0x354;
                    }
                    speed = D_800997E4;
                    if (((Game90840Player *)actor->playerData)->field_84 == 0 &&
                        ((Game90840Player *)actor->playerData)->field_4E == 0) {
                        actor->disable_run = 0xFF;
                        actor->y_velocity = -4.0f;
                        actor->movingAngle = ((Game90840Player *)actor->playerData)->field_4C;
                        speed = 1.0;
                        anim = 0x46;
                    }
                    actor->unk80 = 1;
                    startFrame = 0.0f;
                }
            }
        }
    }
    if (anim != 0 && anim != 0x3E7 && arg3 == 0) {
        actorStartAnimation(actor, (u16)anim, speed, startFrame, 0.0f, 0.0f, 0);
    }
}
