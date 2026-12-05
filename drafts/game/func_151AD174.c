// func_151AD174 (src/game/game_1D9F10.c): stage 3: full=105 text=97 reloc=7 shape=53 (513 vs 517 lines; frame 0x308 + saved set match). D10D (base d3cbd16c): lever applied (field50/51/54 record, 0.96f/1150.0f/1.24 literals); hdist sqrt inline after the dist==0 test so uopt PRE hoists it into the f0 temp across the dist=1 arm like the target, and 'lift = segsq - h*h; if (h*h <= segsq) lift = sqrtf(lift); else lift = 0.0f;' -> target h f2 / hh f12 / lift f20 with sub.s between c.le.s and bc1f (132 -> 105). RULE (as1, new): D9AD's 'copy propagation' diagnosis of the then-arm sub.s was an as1 effect: when lift is coloured $f12, as1 sinks ugen's pre-branch 'sub.s f12' into the then-arm and folds 'sqrt.s f0,f12; mov.s f12,f0' into 'sub.s f0; sqrt.s f12,f0' (t.G edit of lift to f2/f6/f8/f10/f14/f18/f20/f22/f30 keeps the target shape). Remaining = FP colouring only: target dx f30 / dy,dz split (block-27 pieces f2,f12, homes 0xB0/0xAC) and part-2 dz/dx/dy f2/f12/f14 + total f20 piece, dxdx f22, dzdz f24, .96 f26, .5 f28 coloured loop-wide; draft dx/dy/dz whole f22/f24/f26, dxdx f28, dzdz f30, .96/.5 reloaded per iteration (split), total f12 with its store sunk to the latch. Tried: separate part-2 ex/ey/ez (frame ok, 159), separate hdist local (194), copy-then-modify lift (C1, no change), deadsweep --rounds 1 --extra lift dist dx dy dz total h: best 'if (lift && lift) {}' after the dist sqrt = 93 but by spilling lift (uninitialised loop-carried read, not usable).
/*
 * func_151AD174 draft (D10D, 2026-12-05 unit, base d3cbd16c; from D9AD's draft).
 * Levers: Game1D9F10Line needs `u8 field50; u8 field51; s16 field52; u16 field54;` at 0x50-0x55
 * (replace `u8 pad50[2];`, append `u16 field54;`); literals 0.96f / 1150.0f / 1.24 (double) are this
 * TU's rodata D_800A9280 / D_800A9284 / D_800A9288 (16 bytes, that order).
 * D10D changes: hdist sqrt written inline after the dist==0 test (uopt PRE hoists it above the branch into
 * the f0 temp like the target), `lift = segsq - h*h; if (h*h <= segsq) lift = sqrtf(lift);` (lift def before
 * the branch, sqrt in place: Q2323). full 132 -> 105. hdist/pad are now unused frame words.
 */
typedef struct D10DLinePoint {
    f32 pos[3];
    f32 vel[3];
} D10DLinePoint;

typedef struct D10DLineNested {
    u8 pad0[0xA8];
    f32 swing;
    u8 swingAngle;
    u8 swingTimer;
    u8 frame;
} D10DLineNested;

typedef struct D10DLineActor {
    u8 pad0[0x3C];
    f32 speed;
    u8 pad40[0x36];
    u16 facing;
    u8 pad78[0x2A4];
    D10DLineNested *nested;
} D10DLineActor;

#define D10D_POINTS(line) ((D10DLinePoint *)(line)->points)
#define D10D_ACTOR(line) ((D10DLineActor *)(line)->field44)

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
    D10DLineNested *nested;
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
    if (D10D_ACTOR(line) != NULL) {
        nested = D10D_ACTOR(line)->nested;
        frame = nested->frame;
        angle = (nested->swingAngle + (D10D_ACTOR(line)->facing >> 8)) & 0xFF;
        force = nested->swing * D_800A9278;
        D10D_POINTS(line)[frame].vel[0] += force * func_150489B0(angle);
        D10D_POINTS(line)[frame].vel[2] -= force * func_15048A40(angle);
        angle = D10D_ACTOR(line)->facing >> 8;
        force = D10D_ACTOR(line)->speed * 19.0f;
        D10D_POINTS(line)[frame].vel[0] += force * func_150489B0(angle);
        D10D_POINTS(line)[frame].vel[2] -= force * func_15048A40(angle);
        D10D_POINTS(line)[frame].vel[1] -= 1000.0f;
        nested = D10D_ACTOR(line)->nested;
        timer = nested->swingTimer - 1;
        if (timer <= 0) {
            nested->swing = 0.0f;
            timer = 0;
            nested = D10D_ACTOR(line)->nested;
        }
        nested->swingTimer = timer;
    }
    if (line->field4C != 0.0f) {
        D10D_POINTS(line)[line->field51].vel[0] -= line->field4C * func_150489B0(line->field50);
        D10D_POINTS(line)[line->field51].vel[2] += line->field4C * func_15048A40(line->field50);
        line->field4C *= D_800A927C;
    }
    for (i = 0; i < last + 1; i++) {
        for (k = 0; k < 3; k++) {
            pos[i][k] = D10D_POINTS(line)[i].pos[k];
            vels[i][k] = D10D_POINTS(line)[i].vel[k];
        }
    }
    segment = 9.0f;
    for (i = last - 1; i >= 0; i--) {
        for (k = 0; k < 3; k++) {
            cur[k] = pos[i][k];
            vel[k] = D10D_POINTS(line)[i].vel[k];
            pull[k] = pos[i][k] - pos[i + 1][k];
        }
        dx = cur[0] - pos[i + 1][0];
        dy = cur[1] - pos[i + 1][1];
        dz = cur[2] - pos[i + 1][2];
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist == 0.0f) {
            dist = 1.0f;
        }
        h = segment * (sqrtf(dx * dx + dz * dz) / dist);
        lift = segment * segment - h * h;
        if (h * h <= segment * segment) {
            lift = sqrtf(lift);
        } else {
            lift = 0.0f;
        }
        dist = lift / dist;
        pull[0] = 0.0f - dx * dist;
        pull[1] = -segment - dy * dist;
        pull[2] = 0.0f - dz * dist;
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
        dz = cur[2] - D10D_POINTS(line)[i + 1].pos[2];
        dx = cur[0] - D10D_POINTS(line)[i + 1].pos[0];
        dy = cur[1] - D10D_POINTS(line)[i + 1].pos[1];
        total += fabsf(vel[0]);
        total += fabsf(vel[2]);
        dist = sqrtf(dz * dz + (dx * dx + dy * dy));
        if (dist != 0.0f) {
            scale = line->step / dist;
        } else {
            scale = 1.0f;
        }
        for (k = 0; k < 3; k++) {
            D10D_POINTS(line)[i].pos[k] = (cur[k] - D10D_POINTS(line)[i + 1].pos[k]) * scale + D10D_POINTS(line)[i + 1].pos[k];
            D10D_POINTS(line)[i].vel[k] = D10D_POINTS(line)[i].pos[k] - pos[i][k];
        }
    }
    if (total > 250.0f) {
        if (line->field54 == 0 || func_1000F3D0(line->field54) == 0) {
            line->field54 = func_10010E78(0, randomU32() % 9 + 0x507, 0x7530, 0, 0, 0, cur[0], cur[1], cur[2], 0xFA, -0x7E0C);
        }
    }
}
