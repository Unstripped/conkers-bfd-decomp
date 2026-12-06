// func_1503B9BC (src/game/game_68C70.c): stage 3: full=935 text=900 reloc=24 shape=369; 1152 vs 1143 insns, frame 0x138 vs 0x150, f20/f22 saved vs fs0-fs2 (target colours bob/amplitude/random/sway and 1.0f into f24; x/y/z of the final loop take f22/f20/f18 in the target vs f16/f18/f20); mode==0 bone copy loop: start index in a variable (j = 24) assigned before the D_800C4008 stores gives the variable-trip 4x unroll with the dead remainder, integer offset i * 0x40 gives SR, but the target has one IV per unrolled copy ((i+k)*0x40, LFTR bound li 0x7C0) where the draft folds +0x40 displacements; final loop over k = 1..4 with i = k - 1 reproduces the target IV set (biased offsets/points IVs, i copy spilled, y/z of the last store recomputed from i); merged bob/amplitude/random/sway into one f32 (target fs2) but the 3rd FP callee-saved still not opened
#include "types.h"
#include "game_functions.h"

/* D11J first pass. File-local struct changes vs base: Game68C70Leaf/Nested/Actor gained named fields (same layout). */
typedef struct Game68C70Leaf {
    f32 points[5][3];
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    s16 field_4C;
    u8 field_4E;
} Game68C70Leaf;

typedef struct Game68C70Nested {
    u8 pad0[0x78];
    u8 field_78;
    u8 pad79[0xA3];
    Game68C70Leaf *field_11C;
} Game68C70Nested;

typedef struct D11JMatrix {
    f32 m[4][4];
} D11JMatrix;

typedef struct D11JTarget {
    u8 pad0[0x2C];
    s32 field_2C;
    u8 pad30[0x2C8];
    f32 field_2F8;
    u8 pad2FC[4];
    f32 field_300;
    u8 pad304[0x84];
    f32 field_388;
    u8 pad38C[0x3C0];
    f32 field_74C;
    u8 pad750[4];
    f32 field_754;
} D11JTarget;

typedef struct Game68C70Actor {
    u8 pad0[4];
    u8 field_4;
    u8 pad5[0xF];
    f32 field_14;
    u8 pad18[4];
    f32 field_1C;
    u8 pad20[8];
    f32 field_28;
    u8 pad2C[0x10];
    f32 field_3C;
    f32 field_40;
    u8 pad44[0x32];
    u16 field_76;
    u8 pad78[0xC];
    u16 field_84;
    u8 pad86[0x32];
    f32 field_B8;
    u8 padBC[0x90];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x80];
    D11JMatrix *field_1D4;
    u8 pad1D8[0x125];
    u8 field_2FD;
    u8 pad2FE[0x1A];
    D11JTarget *field_318;
    Game68C70Nested *field_31C;
} Game68C70Actor;


void func_1503B7C0(Game68C70Actor *arg0);
s32 func_1503B95C(s32 arg0, void *arg1);

extern u8 actors[];
extern u8 D_800C4000;
extern s32 D_800DBFF4;
extern Vec3f D_800C4008;
extern f32 D_800C4010;
extern s32 frameTicks;
extern u8 gamePaused;
extern u8 slowMotionDivisor;
extern u8 D_800C35EA;
extern u8 D_800C3C9D;
extern f32 D_800986F0[4];
extern f32 D_80098700[4];
extern f32 D_80098710[4];
extern f32 D_80098720[4];
extern f32 D_80098730[4];
extern f32 D_80098740[5];
extern f32 D_80098754[5];
extern f32 D_80098768[5];
extern f32 D_80098838;
extern f32 D_8009883C;
extern f32 D_80098840;
extern f32 D_80098844;
extern f32 D_80098848;
extern f32 D_8009884C;
extern f32 D_80098850;
extern f32 D_80098854;
extern f32 D_80098858;
extern f32 D_8009885C;
f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 func_150484A0(f32, f32);
f32 func_15048360(f32);
f32 angleDeltaDegrees(f32, f32);
void func_1503CB98(s32, s32, f32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_1503B9BC(s32 arg0) {
    s32 k;
    s32 i;
    f32 dir[3];
    f32 offsets[5][3];
    f32 goal[3];
    f32 cosine;
    f32 sine;
    s32 j;
    f32 x;
    f32 y;
    f32 z;
    f32 inverse;
    f32 angle;
    f32 limit;
    f32 step;
    f32 amplitude;
    f32 swayFar;
    s32 held;
    f32 fraction;
    s32 mode;
    s32 reset;
    D11JTarget *target;
    f32 *lengths;
    f32 *weights;
    f32 swing;
    f32 yaw;
    f32 delta;
    f32 magnitude;
    s32 snapped;
    D11JMatrix *matrix;
    s32 bit;
    u16 anim;
    f32 speed;
    Game68C70Leaf *state;
    Game68C70Actor *actor;

    actor = (Game68C70Actor *)(actors + arg0 * 0x32C);
    held = 0;
    if (actor->field_31C != NULL) {
        if (actor->field_31C->field_11C == NULL) {
            func_1503B7C0(actor);
        }
        state = actor->field_31C->field_11C;
        mode = func_1503B95C(arg0, state);
        if (actor->field_1D4 == NULL) {
            D_800C4000 |= 1 << arg0;
            return;
        }
        if (D_800C4000 & (1 << arg0)) {
            D_800C4000 &= ~(1 << arg0);
            reset = 1;
        } else {
            reset = 0;
        }
        if (D_800DBFF4 != 0 || actor->field_2FD != 0) {
            reset = 1;
        }
        if (reset) {
            state->field_44 = 30.0f;
            state->field_3C = 0.0f;
            state->field_40 = 0.0f;
            state->field_48 = 100.0f;
            state->field_4C = randomU32() % 30;
        }
        if (mode == 0) {
            if (frameTicks < state->field_4E) {
                if (!gamePaused) {
                    state->field_4E -= frameTicks;
                }
                mode = 2;
            } else {
                state->field_4E = 0;
            }
        }
        j = 24;
        D_800C4008.x = actor->field_1D4->m[3][0];
        D_800C4008.y = actor->field_1D4->m[3][1];
        D_800C4008.z = actor->field_1D4->m[3][2];
        if (mode == 0) {
            for (i = j; i < 28; i++) {
                matrix = (D11JMatrix *)((u8 *)actor->field_1D4 + i * 0x40);
                state->points[i - j][0] = matrix->m[3][0];
                state->points[i - j][1] = matrix->m[3][1];
                state->points[i - j][2] = matrix->m[3][2];
            }
            return;
        }
        matrix = &actor->field_1D4[24];
        state->points[0][0] = matrix->m[3][0];
        state->points[0][1] = matrix->m[3][1];
        state->points[0][2] = matrix->m[3][2];
        if (actor->field_4 == 0x80 || actor->field_4 == 0xB0) {
            lengths = D_80098700;
        } else {
            lengths = D_800986F0;
        }
        for (i = 0; i < 5; i++) {
            offsets[i][0] = 0.0f;
            offsets[i][1] = 0.0f;
            offsets[i][2] = 0.0f;
        }
        speed = actor->field_3C;
        speed = (speed < 0.0f) ? 0.0f : ((speed > 60.0f) ? 60.0f : speed);
        if (actor->field_28 > 3.0f) {
            speed *= 0.5f;
        }
        amplitude = func_15047D60(state->field_3C * D_80098838) * speed;
        if (!gamePaused && !slowMotionDivisor) {
            state->field_3C += speed;
            if (state->field_3C >= 360.0f) {
                state->field_3C -= 360.0f;
            }
        }
        swing = func_15047D60((state->field_3C + 180.0f) * D_8009883C) * speed;
        offsets[0][1] += amplitude;
        offsets[4][1] += swing;
        target = actor->field_318;
        if (target != NULL && target->field_2C == 0x100 && target->field_388 > -17.0f) {
            snapped = 0;
            yaw = func_150484A0((target->field_2F8 + target->field_74C) - actor->field_14,
                                (target->field_300 + target->field_754) - actor->field_1C) * D_80098840 + 90.0f;
            if (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            delta = angleDeltaDegrees(actor->field_76 * 0.005493164f, yaw);
            magnitude = fabsf(delta);
            if (magnitude < 90.0f) {
                if (magnitude < 0.5f) {
                    delta = 0.0f;
                }
                delta = (delta < -15.0f) ? -15.0f : ((delta > 15.0f) ? 15.0f : delta);
                if (delta > 0.0f) {
                    if (delta < 23.0f) {
                        delta = 23.0f;
                        snapped = 1;
                    }
                } else if (delta > -23.0f) {
                    delta = -23.0f;
                    snapped = 1;
                }
                if (snapped) {
                    delta = state->field_40 + (delta - state->field_40) * D_80098844;
                }
                state->field_40 = delta;
                state->field_4C = 60;
                state->field_48 = 200.0f;
                held = 1;
            }
        }
        yaw = actor->field_40 * D_80098848;
        if (actor->field_84 == 0x122 || actor->field_84 == 0x128 || actor->field_84 == 0x129 ||
            actor->field_84 == 0x12A) {
            yaw -= D_8009884C;
        }
        sine = func_15047D60(yaw);
        cosine = func_15047C00(yaw);
        anim = actor->field_84;
        if (anim == 0x24 || anim == 0x22 || anim == 0xD1) {
            D_800C4008.y = state->points[0][1];
            if (actor->field_B8 > 0.0f) {
                D_800C4008.x = state->points[0][0] + sine;
                D_800C4010 = state->points[0][2] + cosine;
            }
            offsets[0][1] -= amplitude;
            offsets[1][1] += amplitude;
        } else if (actor->field_28 < 0.5f) {
            speed = actor->field_3C;
            speed = (speed < 0.0f) ? 0.0f : ((speed > 30.0f) ? 30.0f : speed);
            amplitude = 60.0f - speed * 2.0f;
            if (D_800C35EA == 1 && D_800C3C9D < 100) {
                amplitude = amplitude * D_800C3C9D * D_80098850;
            }
            if (actor->field_4 == 0x80 || actor->field_4 == 0xB0) {
                weights = D_80098768;
            } else if (anim == 0x1B || anim == 0x18B) {
                for (i = 0; i < 5; i++) {
                    offsets[i][1] = 0.0f;
                }
                weights = D_80098754;
                amplitude = 60.0f;
            } else {
                weights = D_80098740;
            }
            if (actor->field_31C->field_78 == 0x3B && target != NULL && target->field_2C == 0x100 &&
                target->field_388 > -17.0f) {
                amplitude = 0;
            }
            offsets[0][1] += amplitude * weights[0];
            offsets[1][1] += amplitude * weights[1];
            offsets[2][1] += amplitude * weights[2];
            offsets[3][1] += amplitude * weights[3];
            offsets[4][1] += amplitude * weights[4];
            if (speed == 0.0f) {
                if (state->field_4C != 0 && !held) {
                    state->field_4C -= frameTicks;
                    if (state->field_4C <= 0) {
                        state->field_40 = 0.0f;
                        state->field_48 = randomU32() % 100;
                        amplitude = randomU32() % 10 + 10;
                        if (randomU32() & 1) {
                            state->field_44 = amplitude;
                        } else {
                            state->field_44 = -amplitude;
                        }
                        state->field_4C = 0;
                    }
                } else {
                    amplitude = func_15047D60(state->field_40 * D_80098854) * state->field_48;
                    swayFar = func_15047D60((state->field_40 + 30.0f) * D_80098858) * state->field_48 * 5.0f;
                    offsets[4][0] += cosine * swayFar;
                    offsets[0][0] += cosine * amplitude;
                    offsets[4][2] += -sine * swayFar;
                    offsets[0][2] += -sine * amplitude;
                    if (!gamePaused && !slowMotionDivisor && !held) {
                        state->field_40 += state->field_44;
                        if (state->field_40 > 360.0f || state->field_40 < -360.0f) {
                            if (fabsf(state->field_44) > 15.0f) {
                                state->field_44 *= 0.5f;
                                state->field_48 *= 0.5f;
                                if (state->field_40 > 360.0f) {
                                    state->field_40 -= 360.0f;
                                } else {
                                    state->field_40 += 360.0f;
                                }
                            } else {
                                state->field_4C = randomU32() % 200;
                            }
                        }
                    }
                }
            } else if (!gamePaused && !slowMotionDivisor) {
                state->field_4C = 200;
            }
        }
        if (mode == 2) {
            fraction = (30 - state->field_4E) / 30.0f;
        }
        for (k = 1; k < 5; k++) {
            i = k - 1;
            x = offsets[i][0] * actor->field_14C + state->points[i][0];
            y = offsets[i][1] * actor->field_150 + state->points[i][1];
            z = offsets[i][2] * actor->field_14C + state->points[i][2];
            if (i == 0) {
                x -= D_800C4008.x;
                y -= D_800C4008.y;
                z -= D_800C4008.z;
            } else {
                x -= state->points[i - 1][0];
                y -= state->points[i - 1][1];
                z -= state->points[i - 1][2];
            }
            inverse = 1.0f / sqrtf(x * x + y * y + z * z);
            x *= inverse;
            y *= inverse;
            z *= inverse;
            goal[0] = lengths[i] * x * actor->field_14C + state->points[i][0];
            goal[1] = lengths[i] * y * actor->field_150 + state->points[i][1];
            goal[2] = lengths[i] * z * actor->field_14C + state->points[i][2];
            if (!gamePaused && !slowMotionDivisor) {
                step = goal[0] - state->points[k][0];
                if (!reset) {
                    step *= D_80098710[i];
                }
                state->points[k][0] += step;
                step = goal[1] - state->points[k][1];
                if (!reset) {
                    step *= D_80098720[i];
                }
                state->points[k][1] += step;
                step = goal[2] - state->points[k][2];
                if (!reset) {
                    step *= D_80098710[i];
                }
                state->points[k][2] += step;
            }
            dir[0] = state->points[k][0] - state->points[i][0];
            dir[1] = state->points[k][1] - state->points[i][1];
            dir[2] = state->points[k][2] - state->points[i][2];
            inverse = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            dir[0] *= inverse;
            dir[1] *= inverse;
            dir[2] *= inverse;
            angle = fabsf(func_15048360(x * dir[0] + y * dir[1] + z * dir[2]) * D_8009885C);
            if (!gamePaused && !slowMotionDivisor) {
                limit = D_80098730[i];
                if (limit < angle) {
                    step = 1.0f - limit / angle;
                    if (reset) {
                        step = 1.0f;
                    }
                    state->points[k][0] += (goal[0] - state->points[k][0]) * step;
                    state->points[k][1] += (goal[1] - state->points[k][1]) * step;
                    state->points[k][2] += (goal[2] - state->points[k][2]) * step;
                }
            }
            dir[0] = state->points[k][0] - state->points[i][0];
            dir[1] = state->points[k][1] - state->points[i][1];
            dir[2] = state->points[k][2] - state->points[i][2];
            inverse = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            dir[0] *= inverse;
            dir[1] *= inverse;
            dir[2] *= inverse;
            state->points[k][0] = lengths[i] * dir[0] * actor->field_14C + state->points[i][0];
            state->points[k][1] = lengths[i] * dir[1] * actor->field_150 + state->points[i][1];
            state->points[k][2] = lengths[i] * dir[2] * actor->field_14C + state->points[i][2];
        }
        func_1503CB98(arg0, mode, fraction, (u8 *)state);
    }
}
