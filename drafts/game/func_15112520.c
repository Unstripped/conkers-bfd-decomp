// func_15112520 (src/game/game_13F9D0.c): stage 5: full=34 text=26 reloc=8 shape=27; frame 0x60 + fs0(yaw) match; decl order dx,dy,dz,absDelta,pitch,yaw,delta,rate,lim,vol,state (locals real: dy/dx/dz, absDelta=fabsf(delta) before clamp); D_800A2F50 and the yaw clamp result both held in dx (permuter hint + trial). remaining: dx^2/dz^2 spill temps one word low (0x2C/0x28 vs 0x30/0x2C), state web v0 with hoisted &D_80089234 in a1 (target: state=a1 via lui a1;lh a1,lo(a1) and per-access lui at; li a1,-1 stored via a1), (s32) cvt result mfc1 t2 vs v0. stack-slot shape matches elsewhere.
typedef struct D2B3Limits {
    f32 rateTrack;
    f32 rateIdle;
    f32 maxStep;
    f32 yawMax;
    f32 yawMin;
    f32 yawMargin;
    f32 pitchMax;
    f32 pitchMin;
    f32 pitchMargin;
    f32 restYaw;
    f32 restPitch;
    f32 range;
    u16 soundId;
    u16 soundDelay;
} D2B3Limits;

typedef struct D2B3Head {
    f32 pitch;
    f32 yaw;
    u8 pad8[8];
    s16 pos[3];
    u8 pad16[0x26];
    D2B3Limits *limits;
} D2B3Head;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 func_150484A0(f32, f32);
f32 func_15048A70(f32, f32);
void func_10010F30(s32, s32, s32, s32, s32);
extern u8 actors;
extern s16 D_80089234;
extern f32 D_800A2F50, D_800A2F54, D_800DBEC0;

void func_15112520(D2B3Head *head) {
    f32 dx, dy, dz, absDelta;
    f32 pitch, yaw;
    f32 delta, rate;
    D2B3Limits *lim;
    s32 vol;
    s16 state;

    lim = head->limits;
    dx = ((struct127 *)&actors)->x_position - (f32)head->pos[0];
    dy = (((struct127 *)&actors)->y_position + 65.0f) - (f32)head->pos[1];
    dz = ((struct127 *)&actors)->z_position - (f32)head->pos[2];
    D_800DBEC0 = dx * dx + dy * dy + dz * dz;
    if (lim->range * lim->range < D_800DBEC0) {
        pitch = lim->restPitch;
        yaw = lim->restYaw;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        }
        rate = lim->rateIdle;
    } else {
        yaw = func_150484A0(dx, dz);
        pitch = func_150484A0(dy, sqrtf(dx * dx + dz * dz));
        dx = D_800A2F50;
        yaw = yaw * dx;
        pitch = pitch * dx;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (yaw < 0.0f) {
            yaw += 360.0f;
        } else if (yaw >= 360.0f) {
            yaw -= 360.0f;
        }
        delta = func_15048A70(lim->restYaw, yaw);
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }
        if (lim->yawMax + lim->yawMargin < delta || delta < lim->yawMin - lim->yawMargin) {
            yaw = lim->restYaw;
            pitch = lim->restPitch;
            rate = lim->rateIdle;
        } else {
            rate = lim->rateTrack;
            dx = delta < lim->yawMin ? lim->yawMin : (lim->yawMax < delta ? lim->yawMax : delta);
            yaw = lim->restYaw + dx;
            if (yaw < 0.0f) {
                yaw += 360.0f;
            } else if (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            if (lim->pitchMax + lim->pitchMargin < pitch || pitch < lim->pitchMin - lim->pitchMargin) {
                pitch = 0.0f;
            } else {
                pitch = pitch < lim->pitchMin ? lim->pitchMin : (lim->pitchMax < pitch ? lim->pitchMax : pitch);
            }
        }
        if (pitch < 0.0f) {
            pitch += 360.0f;
        }
    }
    delta = func_15048A70(head->yaw, yaw);
    absDelta = fabsf(delta);
    if (lim->maxStep < absDelta) {
        delta = (delta < 0.0f ? -1.0f : 1.0f) * lim->maxStep;
    }
    state = D_80089234;
    head->yaw = head->yaw + delta * rate;
    if (state == 0) {
        state = -1;
        if (absDelta > 4.0f) {
            D_80089234 = -1;
        }
    }
    if (head->yaw < 0.0f) {
        head->yaw += 360.0f;
    } else if (head->yaw >= 360.0f) {
        head->yaw -= 360.0f;
    }
    delta = func_15048A70(head->pitch, 360.0f - pitch);
    state = D_80089234;
    head->pitch = head->pitch + delta * rate;
    if (state == 0 && fabsf(delta) > 4.0f) {
        state = -1;
    }
    if (head->pitch < 0.0f) {
        head->pitch += 360.0f;
    } else if (head->pitch >= 360.0f) {
        head->pitch -= 360.0f;
    }
    if (state == -1 && lim->soundDelay != 0) {
        D_80089234 = lim->soundDelay;
        vol = (s32)(32000.0f - D_800DBEC0 * D_800A2F54);
        if (vol > 0) {
            func_10010F30(lim->soundId, 0x7D00, 0x40, 0, 0);
        }
    } else {
        D_80089234 = state;
        if (state > 0) {
            D_80089234 = state - 1;
        }
    }
}
