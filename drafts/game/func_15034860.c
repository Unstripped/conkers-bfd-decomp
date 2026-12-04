// func_15034860 (src/game/game_61D10.c): stage 6: full=3 text=3 reloc=0 shape=0; D9M lever pass (base d8d17e39). Fixed: 'bne t2,v0' for swing==0xFF needs an isop compare operand (var-first rule Q1403/Q0894): (pos ^ 0) FAKE; the 0xFF arm's single lh in the sign-test block cannot come from direct actor->swing reads (uopt PRE needs partial availability; the cmd sh stores kill the block-57 swing load, verified in a micro-TU) and a pos copy is never propagated (Q2205 ilod). Remaining 3 lines: swingMode CSE lbu v1 (target v0) at 0x34CB4/B8/DC. Rule (uopt_trace -l 5): the swing value holder 'value' is live in the same uopt block (57) as the swingMode load with adjsave 4.0 (whole level-part range) so it takes v0 first; swingMode adjsave 1.5. The ugen ring proves the target holder is s16 and is defined before the opcode statement (s32 holders spread/hidden shift the ring by 2; inline store after opcode reorders as1; f32 holders scale/fv put the product in f2/f12 and shift the ring); a separate s16 holder (2.0) or pos-as-holder (2.25) still outranks swingMode; mode var s32/u8, holder reuse of op2/min/max/hidden/spread all worse. Untried: a holder whose live range spans many ref-free blocks (adjsave < 1.5) or swingMode refs > holder's. Natural negate arm (actor->swingSpeed = -actor->swingSpeed) swaps t1/t2 (op1 vs 0xFF const): op1 reuse kept as FAKE. Permuter 600s on this form: no gain.
#include "types.h"
#include "game_command.h"

extern s16 D_800C3EF0;
typedef struct D9MActorView {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ u8 id;
    /* 0x005 */ u8 pad5[0x1FE - 0x5];
    /* 0x1FE */ u8 level;
    /* 0x1FF */ u8 levelMode;
    /* 0x200 */ u8 levelTimer;
    /* 0x201 */ u8 levelScale;
    /* 0x202 */ s8 levelJitter;
    /* 0x203 */ s8 levelSpeed;
    /* 0x204 */ s16 swing;
    /* 0x206 */ u8 swingMode;
    /* 0x207 */ u8 swingTimer;
    /* 0x208 */ s8 swingScale;
    /* 0x209 */ s8 swingSpeed;
} D9MActorView;

extern f32 D_80097D40;
extern f32 D_80097D44;
extern f32 D_80097D48;
extern f32 D_80097D4C;
extern f32 D_80097D50;
extern f32 D_80097D54;
extern f32 D_80097D58;
extern f32 D_80097D5C;
extern s32 frameTicks;
u32 randomU32();
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s16 *func_15034860(GameCommand *cmd, struct127 *arg1, s32 arg2, s32 arg3) {
    s32 pad44;
    s32 pad40;
    s32 pad3C;
    s32 pad38;
    s32 min;
    s32 max;
    s32 op1;
    s32 op2;
    s32 spread;
    s32 sign;
    s32 randomize;
    s32 negate;
    f32 magnitude;
    s32 hidden;
    f32 scale;
    s16 value;
    s16 pos;
    s8 speed;
    D9MActorView *actor = (D9MActorView *)arg1;

    if (actor->id == 0x70) {
        hidden = 1;
    } else {
        hidden = 0;
    }
    if (actor->id == 0x7C) {
        op1 = 4;
        op2 = 0;
    } else {
        op1 = 0;
        op2 = 2;
    }
    switch (actor->id) {
    default:
        spread = 10;
        break;
    case 0x69:
    case 0x7C:
    case 0x87:
        spread = 0;
        break;
    }
    if (arg2 != 0xFF) {
        if (actor->levelScale == 0) {
            scale = D_80097D40;
        } else {
            scale = actor->levelScale * D_80097D44;
        }
        value = actor->level * scale * D_80097D48;
        if (!hidden) {
            cmd->opcode = arg2 * 6 + op1;
            cmd->value = value;
            cmd++;
        }
        D_800C3EF0 = value;
        value = (f32)((actor->levelJitter * actor->level) / 0xFF) * D_80097D4C * D_80097D50;
        if (!hidden) {
            cmd->opcode = arg2 * 6 + op2;
            cmd->value = value;
            cmd++;
        }
        if (actor->id == 0x42) {
            min = 0x50;
            max = 0x78;
        } else {
            min = 0x28;
            max = 0x3C;
        }
        if (actor->levelMode == 0) {
            actor->levelSpeed = -max;
        } else if (actor->levelMode == 2) {
            actor->levelSpeed = max;
            actor->levelJitter = 0;
        } else if (actor->levelSpeed == 0 || actor->level == 0 || actor->level == 0xFF) {
            actor->levelSpeed = randomU32() % (max - min) + min;
            if (actor->level == 0xFF) {
                actor->levelSpeed = -actor->levelSpeed;
            } else if (actor->level == 0 && spread != 0) {
                actor->levelJitter = randomU32() % (spread * 2) - spread;
            }
        }
        value = actor->level;
        value += actor->levelSpeed;
        value = (value < 0) ? 0 : ((value > 0xFF) ? 0xFF : value);
        actor->level = value;
        if (actor->levelMode == 3) {
            if (actor->levelTimer >= frameTicks) {
                actor->levelTimer -= frameTicks;
            } else {
                actor->levelTimer = 0;
                actor->levelMode = 0;
            }
        }
    }
    if (arg3 != 0xFF) {
        if (actor->swingScale == 0) {
            scale = D_80097D54;
        } else {
            scale = actor->swingScale * D_80097D58;
        }
        if (scale < 0.0f) {
            sign = -1;
        } else {
            sign = 1;
        }
        magnitude = fabsf(scale);
        value = actor->swing * magnitude * D_80097D5C;
        pos = -value;
        cmd->opcode = arg3 * 6 + op1;
        cmd->value = pos;
        cmd++;
        randomize = 0;
        negate = 0;
        if (actor->swingMode == 0) {
            if (sign > 0) {
                actor->swingSpeed = -0x3C;
            } else {
                actor->swingSpeed = 0x3C;
            }
        } else if (actor->swingMode == 2) {
            if (sign > 0) {
                actor->swingSpeed = 0x3C;
            } else {
                actor->swingSpeed = -0x3C;
            }
        } else if ((speed = actor->swingSpeed) == 0) {
            randomize = 1;
        } else {
            pos = actor->swing;
            if (sign > 0) {
                if (pos < 0 && speed < 0) {
                    negate = 1;
                } else if (pos == 0 && speed < 0) {
                    randomize = 1;
                } else if ((pos ^ 0) == 0xFF) { // FAKE: isop operand puts the 0xFF constant first (bne t2,v0)
                    negate = 1;
                    randomize = 1;
                }
            } else {
                if (pos > 0 && speed > 0) {
                    negate = 1;
                } else if (pos == 0 && speed > 0) {
                    randomize = 1;
                } else if (pos == -0xFF) {
                    negate = 1;
                    randomize = 1;
                }
            }
        }
        if (randomize) {
            actor->swingSpeed = randomU32() % 20 + 40;
            actor->swingSpeed *= sign;
        }
        if (negate) {
            op1 = actor->swingSpeed; // FAKE: op1 reuse raises op1 priority over the 0xFF constant (t1 vs t2)
            actor->swingSpeed = -op1;
        }
        actor->swing += actor->swingSpeed;
        if (sign > 0) {
            if (actor->swing < 0 && actor->swingSpeed < 0) {
                actor->swing = 0;
            } else if (actor->swing > 0xFF) {
                actor->swing = 0xFF;
            }
        } else {
            if (actor->swing > 0 && actor->swingSpeed > 0) {
                actor->swing = 0;
            } else if (actor->swing < -0xFF) {
                actor->swing = -0xFF;
            }
        }
        if (actor->swingMode == 3) {
            if (actor->swingTimer >= frameTicks) {
                actor->swingTimer -= frameTicks;
            } else {
                actor->swingTimer = 0;
                actor->swingMode = 0;
            }
        }
    }
    return &cmd->opcode;
}
