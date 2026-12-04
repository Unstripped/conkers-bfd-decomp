// func_151AD174 (src/game/game_1D9F10.c): stage 3: full=251 text=241 reloc=6 shape=42; frame 0x308 and callee-saved set match, 4 insns short (target spills dy/dz to 0xB0/0xAC after block-27 pieces in f2/f12, keeps lift=81-h*h before the branch in f20, sqrt->f0->mov.s). Tried: literals for D_800A9280/84/88 (hoisted, required), h reused for hdist (kills then-arm recompute), separate ex/ey/ez for 2nd diff (drops dx/dy/dz below 0.96/0.5 but lift/dx2/dz2 still take f2/f12), lift-before-if / lift>=0 / h*=h forms (uopt copy-props them identically), permuter 600s (best only a k= hack).
/*
 * func_151AD174 draft (D9W, 2026-12-03 unit, base fe1e0167): rope/line point simulation.
 * Needs Game1D9F10Line to expose u8 field50; u8 field51; s16 field52; u16 field54;
 * (replace `u8 pad50[2];` and append `u16 field54;`).
 * Literals 0.96f, 1150.0f and 1.24 (double) are this TU's rodata D_800A9280, D_800A9284,
 * D_800A9288 (the target hoists them out of the loop: extern f32 loads would stay in it).
 * Remaining (stage 3, 4 insns short): target splits dy/dz (block-27 pieces f2/f12, homes
 * 0xB0/0xAC reloaded for pull), colours dx f30, lift f20 (81-h*h computed before the
 * c.le.s branch, sqrt into f0 then mov.s), dx*dx/dz*dz f22/f24, h f2, h*h f12, dist f14;
 * this draft colours dx/dy/dz f18/f20/f22, lift f2, keeps the sub in the then-arm.
 * Hoisted -segment/segment*segment order also differs (target mul first, 81 spill at 0x84).
 */
typedef struct D9WLinePoint {
    f32 pos[3];
    f32 vel[3];
} D9WLinePoint;

typedef struct D9WLineNested {
    u8 pad0[0xA8];
    f32 swing;
    u8 swingAngle;
    u8 swingTimer;
    u8 frame;
} D9WLineNested;

typedef struct D9WLineActor {
    u8 pad0[0x3C];
    f32 speed;
    u8 pad40[0x36];
    u16 facing;
    u8 pad78[0x2A4];
    D9WLineNested *nested;
} D9WLineActor;

#define D9W_POINTS(line) ((D9WLinePoint *)(line)->points)
#define D9W_ACTOR(line) ((D9WLineActor *)(line)->field44)

f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf)
#pragma intrinsic(fabsf)
extern s32 frameTicks;
extern f32 D_800A9278;
extern f32 D_800A927C;
s32 func_1000F3D0(u16);
u16 func_10010E78(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151AD174(Game1D9F10Line *line) {
    s32 i;
    s32 k;
    s32 pad;
    s32 last;
    s32 frame;
    f32 cur[3];
    f32 vel[3];
    f32 pos[20][3];
    f32 vels[20][3];
    f32 segment;
    f32 scale;
    f32 smooth[3];
    f32 pull[3];
    f32 total;
    s32 angle;
    f32 force;
    D9WLineNested *nested;
    s32 timer;
    f32 dist;
    f32 hdist;
    f32 h;
    f32 lift;
    f32 dx;
    f32 dy;
    f32 dz;

    total = 0.0f;
    if (line->field52 != 0) {
        line->field52 -= frameTicks;
        if (line->field52 < 0) {
            line->field52 = 0;
        }
    }
    last = line->count - 1;
    if (D9W_ACTOR(line) != NULL) {
        nested = D9W_ACTOR(line)->nested;
        frame = nested->frame;
        angle = (nested->swingAngle + (D9W_ACTOR(line)->facing >> 8)) & 0xFF;
        force = nested->swing * D_800A9278;
        D9W_POINTS(line)[frame].vel[0] += force * func_150489B0(angle);
        D9W_POINTS(line)[frame].vel[2] -= force * func_15048A40(angle);
        angle = (D9W_ACTOR(line)->facing >> 8) & 0xFF;
        force = D9W_ACTOR(line)->speed * 19.0f;
        D9W_POINTS(line)[frame].vel[0] += force * func_150489B0(angle);
        D9W_POINTS(line)[frame].vel[2] -= force * func_15048A40(angle);
        D9W_POINTS(line)[frame].vel[1] -= 1000.0f;
        nested = D9W_ACTOR(line)->nested;
        timer = nested->swingTimer - 1;
        if (timer <= 0) {
            nested->swing = 0.0f;
            timer = 0;
            nested = D9W_ACTOR(line)->nested;
        }
        nested->swingTimer = timer;
    }
    if (line->field4C != 0.0f) {
        D9W_POINTS(line)[line->field51].vel[0] -= line->field4C * func_150489B0(line->field50);
        D9W_POINTS(line)[line->field51].vel[2] += line->field4C * func_15048A40(line->field50);
        line->field4C *= D_800A927C;
    }
    for (i = 0; i < last + 1; i++) {
        for (k = 0; k < 3; k++) {
            pos[i][k] = D9W_POINTS(line)[i].pos[k];
            vels[i][k] = D9W_POINTS(line)[i].vel[k];
        }
    }
    segment = 9.0f;
    for (i = last - 1; i >= 0; i--) {
        for (k = 0; k < 3; k++) {
            cur[k] = pos[i][k];
            vel[k] = D9W_POINTS(line)[i].vel[k];
            pull[k] = pos[i][k] - pos[i + 1][k];
        }
        dx = cur[0] - pos[i + 1][0];
        dy = cur[1] - pos[i + 1][1];
        dz = cur[2] - pos[i + 1][2];
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        h = sqrtf(dx * dx + dz * dz);
        if (dist == 0.0f) {
            dist = 1.0f;
        }
        h = segment * (h / dist);
        if (h * h <= segment * segment) {
            lift = sqrtf(segment * segment - h * h);
        } else {
            lift = 0.0f;
        }
        lift /= dist;
        pull[0] = 0.0f - dx * lift;
        pull[1] = -segment - dy * lift;
        pull[2] = 0.0f - dz * lift;
        for (k = 0; k < 3; k++) {
            vel[k] += pull[k];
            vel[k] *= 0.96f;
            if (i != 0) {
                smooth[k] = (pos[i - 1][k] + pos[i + 1][k]) * 0.5f - cur[k];
                vel[k] += smooth[k] * 1.24;
            }
            cur[k] += vel[k];
            if (currentLevel == 0x39 && cur[0] > 1150.0f) {
                cur[0] = 1150.0f;
            }
        }
        dz = cur[2] - D9W_POINTS(line)[i + 1].pos[2];
        dx = cur[0] - D9W_POINTS(line)[i + 1].pos[0];
        dy = cur[1] - D9W_POINTS(line)[i + 1].pos[1];
        total += fabsf(vel[0]);
        total += fabsf(vel[2]);
        dist = sqrtf(dz * dz + (dx * dx + dy * dy));
        if (dist != 0.0f) {
            scale = line->step / dist;
        } else {
            scale = 1.0f;
        }
        for (k = 0; k < 3; k++) {
            D9W_POINTS(line)[i].pos[k] = (cur[k] - D9W_POINTS(line)[i + 1].pos[k]) * scale + D9W_POINTS(line)[i + 1].pos[k];
            D9W_POINTS(line)[i].vel[k] = D9W_POINTS(line)[i].pos[k] - pos[i][k];
        }
    }
    if (total > 250.0f) {
        if (line->field54 == 0 || func_1000F3D0(line->field54) == 0) {
            line->field54 = func_10010E78(0, randomU32() % 9 + 0x507, 0x7530, 0, 0, 0, cur[0], cur[1], cur[2], 0xFA, -0x7E0C);
        }
    }
}
