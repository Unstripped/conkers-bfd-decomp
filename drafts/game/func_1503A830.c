// func_1503A830 (src/game/game_64120.c): stage 3: full=722 text=723 reloc=12 shape=136 (deadsweep; 947 vs 950 insns, frame 0xF8 and jump-table switch/case layout match, whole-function structure/call order/field logic complete and semantically checked against the asm). Remaining: (1) mode if-chain scheduling: target hoists 'li t1,3' + 'lui v1,hi(frameTicks)' into the head block before 'bnez mode', multu uses one shared 3-register web (modes 0,3,4); ours defers li and splits the web; (2) D_800C3FE8/EC share one 'lui at' in the target (ours: separate lui; D_800C3FF0 as a separate extern scored better than [2]); (3) pitch0 (0xC8) is a register piece (ft5) across the flagB block and the clamp region with sunk write-backs (cur local helped 171->145 norm lines, extending it into the clamp region was worse); clamp constants -45/45/-15 held in fa0/ft4/fa1 across the four clamps and the divisions in the target, ours rematerialises them; zero constants: target does mtc1 zero per compare / per bone store (4 separate webs), ours shares one web; (4) timer a->timer: target uses a single a0 web (lhu a0; bnez a0; nop; reload in the then-arm), ours a2+move a0; (5) mode 1: 'v1=30' goes into the beqz delay slot and both arms store 'sb zero,0x284' (b with sb in delay), ours hoists/merges the store; (6) ring phase (first lw t7 vs t6, type t0/arg5 t1/doCall v1/boneIdx a1/bone a3). Needs 4 unused frame-word pad locals (mode,timer,amp,padB) for the 0xF8 frame (target has 8 unused homes below scale 0x64 and 6 between pitch0 and x), all FAKE-class. Switch: IDO emits a jump table (reviewed rodata: 31-entry table after the 57.29 literal; extent assertion trips in fdiff until placed). Locals declared in target slot order: type F4, boneIdx F0, doCall EC, arg5 E8, bone E4, d[3] D8, yaw1 D4, yaw0 D0, pitch1 CC, pitch0 C8, outA-D+goal+diff, x y z (AC A8 A4), maxStep A0, flags 94 90 8C 84 80, hi 74, sinv 70, scale 64.
typedef struct Game64120A830Info {
    u8 pad0[0x2C];
    s8 limit[4];
} Game64120A830Info;

typedef struct Game64120A830Actor {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x7F];
    u16 field84;
    u8 pad86[0x14E];
    u8 *bones;
    u8 pad1D8[0x9E];
    u8 mode;
    u8 pad277;
    u16 field278;
    s16 field27A;
    s16 field27C;
    s16 field27E;
    s16 field280;
    u16 timer;
    s8 field284;
    s8 field285;
    s8 field286;
    s8 field287;
    u8 pad288[0x73];
    u8 flags2FB;
    u8 pad2FC[0x20];
    u8 *target;
} Game64120A830Actor;

extern s32 frameTicks;
extern u8 drawBufferIndex;
extern f32 D_800C3FD0[];
extern u8 D_800C3FDC;
extern f32 D_800C3FE0;
extern f32 D_800C3FE4;
extern f32 D_800C3FF0;
extern f32 D_800986DC;
extern f32 D_800986E0;
extern f32 D_800986E4;
extern f32 D_800986E8;
extern Game64120A830Info *D_800D1C90[];
s32 func_15022024(f32 *, f32 *, s32, s32);
void *func_1503195C(void *, s32, s32);

void func_1503A830(Game64120A830Actor *a) {
    s32 type;
    s32 boneIdx;
    s32 doCall;
    s32 arg5;
    f32 *bone;
    f32 d[3];
    f32 yaw1;
    f32 yaw0;
    f32 pitch1;
    f32 pitch0;
    f32 outA;
    f32 outB;
    f32 outC;
    f32 outD;
    s32 goal;
    s32 diff;
    f32 x;
    f32 y;
    f32 z;
    s32 maxStep;
    s32 lo;
    Game64120A830Info *info;
    s32 flagE;
    s32 flagD;
    s32 flagC;
    s32 mode;
    s32 flagB;
    s32 flagA;
    u32 timer;
    f32 amp;
    s32 hi;
    f32 sinv;
    f32 cosv;
    f32 cur;
    f32 scale;
    void *p;
    u8 *q;
    u8 *bf;
    u8 *b3;
    s32 padB;

    if (a->bones == 0) {
        return;
    }
    D_800C3FE8[0] = D_800C3FD0[0];
    D_800C3FE8[1] = D_800C3FD0[1];
    D_800C3FF0 = D_800C3FD0[2];
    type = a->type;
    maxStep = 8;
    flagE = 1;
    flagD = 1;
    flagC = 0;
    flagB = 1;
    flagA = 1;
    doCall = 1;
    arg5 = 0x100;
    switch (type) {
    case 0x9A:
        boneIdx = 0xD;
        break;
    case 0x92:
        boneIdx = 3;
        break;
    case 0x52:
        boneIdx = 0;
        break;
    case 0x15:
        boneIdx = 3;
        break;
    case 0x54:
        boneIdx = 0x1D;
        break;
    case 0x45:
        boneIdx = 3;
        break;
    case 0x18:
    case 0x1E:
        boneIdx = 2;
        if (type == 0x1E) {
            arg5 = 0x22;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x82:
    case 0x96:
        boneIdx = 0xC;
        doCall = 0;
        break;
    default:
        return;
    }
    if (doCall != 0) {
        func_150379DC(D_800C3FE8, boneIdx, boneIdx, (Game64120Record *)a - actors, 90.0f, arg5, 0);
    }
    bone = (f32 *)((u8 *)actors[(Game64120Record *)a - actors].output + (boneIdx << 6));
    bone[15] = 1.0f;
    bone[11] = 0;
    bone[7] = 0;
    bone[3] = 0;
    yaw0 = 0;
    pitch0 = 0;
    if (a->timer == 0) {
        a->field278 = 0;
        a->field284 = 0;
        a->field285 = 0;
        a->field286 = 0;
        a->field287 = 0;
    }
    if (a->timer != 0) {
        flagB = 0;
        if (a->mode == 0) {
            a->field27A -= a->field284;
            a->field27E -= a->field285;
            a->field27C -= a->field286;
            a->field280 -= a->field287;
            hi = a->field278 >> 8;
            lo = a->field278 & 0xFF;
            hi -= frameTicks * 4;
            lo += frameTicks * 3;
            a->field278 = (hi << 8) | lo;
            if (a->timer < 0x1E) {
                scale = (f32)a->timer / 30.0f;
            } else {
                scale = 1.0f;
            }
            sinv = func_15048A40(lo);
            cosv = func_150489B0(lo);
            a->field284 = (s32)(sinv * (11.0f * scale));
            a->field285 = (s32)(cosv * (11.0f * scale));
            sinv = func_15048A40(hi);
            cosv = func_150489B0(hi);
            a->field286 = (s32)(sinv * (11.0f * scale));
            a->field287 = (s32)(cosv * (11.0f * scale));
        } else if (a->mode == 1) {
            if (a->field278 == 0) {
                a->field278 = 1;
                a->field287 += func_150ADA20() % 20U;
            }
            lo = 0x1E;
            if (a->timer < 0xAE) {
                lo = a->timer / 6 + 1;
            }
            a->field284 = 0;
            a->field285 += lo;
            a->field287 += lo;
            a->field286 = a->field284;
            flagC = 1;
            yaw0 = a->field284;
            pitch0 = a->field285;
            yaw1 = a->field286;
            pitch1 = a->field287;
        } else if (a->mode == 2) {
            flagB = 1;
            p = func_1503195C(a, 0x2B, 0);
            if (p != 0) {
                q = *(u8 **)((u8 *)p + 0x48);
                if (q != 0) {
                    bf = ((u8 **)(q + 0x3E8))[drawBufferIndex];
                    if (bf != 0) {
                        func_15043FF0((Vec3f *)D_800C3FE8, (struct Game71240TransformSource *)(bf + 0x80));
                        flagA = 0;
                    }
                }
            }
        } else if (a->mode == 3) {
            if (a->field278 != -1) {
                if (a->bones != 0) {
                    b3 = a->bones + (a->field278 << 6);
                    D_800C3FE8[0] = ((f32 *)b3)[12];
                    D_800C3FE8[1] = ((f32 *)b3)[13];
                    D_800C3FF0 = ((f32 *)b3)[14];
                }
            }
        } else if (a->mode == 4) {
            if (a->field84 == 0x26) {
                if (a->field278 == 0) {
                    a->field284 -= frameTicks;
                    if (a->field284 < -0x14) {
                        a->field284 = -0x14;
                        a->field278 = 1;
                    }
                } else {
                    a->field284 += frameTicks * 3;
                    if (a->field284 > 0x14) {
                        a->field284 = 0x14;
                        a->field278 = 0;
                    }
                }
                a->field287 = 0;
                a->field286 = a->field284;
                a->field285 = a->field287;
                flagC = 1;
            } else {
                a->timer = 0;
                flagB = 1;
            }
        } else if (a->mode == 5) {
            yaw0 = a->field284 * D_800986DC;
            yaw1 = a->field286 * D_800986DC;
            pitch0 = a->field285 * D_800986E0;
            flagD = 0;
            flagE = 0;
            pitch1 = a->field287 * D_800986E0;
        } else if (a->mode == 6) {
            if (a->target[0x78] == 0x2A) {
                pitch0 = 30.0f;
                yaw0 = -6.0f;
                yaw1 = 6.0f;
            } else {
                yaw0 = 0;
                yaw1 = 0;
                pitch0 = 0;
                if (a->field27E == 0) {
                    a->mode = 0;
                }
            }
            flagE = 0;
            pitch1 = pitch0;
        }
        if (a->timer != 0xFFFF) {
            if (a->timer < frameTicks) {
                a->timer = 0;
            } else {
                a->timer -= frameTicks;
            }
        }
    }
    cur = pitch0;
    if (flagB != 0) {
        if (!(a->flags2FB & 4) || flagA == 0) {
            if (D_800986E4 != D_800C3FE8[0] || D_800986E4 != D_800C3FE8[1] || D_800986E4 != D_800C3FF0) {
                if (D_800C3FDC != 0) {
                    D_800C3FDC = 0;
                    yaw0 = D_800C3FE0;
                    cur = D_800C3FE4;
                } else {
                    d[0] = D_800C3FE8[0] - bone[12];
                    d[1] = D_800C3FE8[1] - bone[13];
                    d[2] = D_800C3FF0 - bone[14];
                    x = d[0] * bone[0] + d[1] * bone[1] + bone[2] * d[2];
                    y = d[0] * bone[4] + d[1] * bone[5] + bone[6] * d[2];
                    z = d[0] * bone[8] + d[1] * bone[9] + bone[10] * d[2];
                    yaw0 = func_150484A0(x, z);
                    cur = func_150484A0(y, sqrtf(x * x + z * z));
                    yaw0 *= D_800986E8;
                    cur *= D_800986E8;
                    if (yaw0 > 180.0f) {
                        yaw0 -= 360.0f;
                    }
                    if (cur > 180.0f) {
                        cur -= 360.0f;
                    }
                }
            } else {
                maxStep = 4;
            }
        } else {
            yaw0 = 0;
            cur = 0;
        }
        pitch0 = cur;
    }
    if (a->timer == 0) {
        if (func_15022024(&yaw0, &pitch0, (Game64120Record *)a - actors, 0) != 0) {
            flagD = 1;
            flagE = 0;
            flagC = 0;
            maxStep = 8;
        }
    }
    if (flagD != 0) {
        yaw0 = (yaw0 < -45.0f) ? -45.0f : ((yaw0 > 45.0f) ? 45.0f : yaw0);
        pitch0 = (pitch0 < -15.0f) ? -15.0f : ((pitch0 > 30.0f) ? 30.0f : pitch0);
        yaw1 = (yaw1 < -45.0f) ? -45.0f : ((yaw1 > 45.0f) ? 45.0f : yaw1);
        pitch1 = (pitch1 < -15.0f) ? -15.0f : ((pitch1 > 30.0f) ? 30.0f : pitch1);
    }
    if (flagE != 0) {
        pitch1 = pitch0;
        yaw1 = yaw0;
    }
    info = D_800D1C90[type];
    if (info == 0) {
        return;
    }
    if (yaw0 >= 0) {
        outA = yaw0 * info->limit[1] / 45.0f;
    } else {
        outA = yaw0 * info->limit[0] / -45.0f;
    }
    if (yaw1 >= 0) {
        outB = yaw1 * info->limit[0] / 45.0f;
    } else {
        outB = yaw1 * info->limit[1] / -45.0f;
    }
    outB = -outB;
    if (pitch0 >= 0) {
        outC = pitch0 * info->limit[2] / 30.0f;
    } else {
        outC = pitch0 * info->limit[3] / -15.0f;
    }
    if (pitch1 >= 0) {
        outD = pitch1 * info->limit[2] / 30.0f;
    } else {
        outD = pitch1 * info->limit[3] / -15.0f;
    }
    goal = (s32)outB;
    diff = goal - a->field27A;
    if ((diff < 0 ? -diff : diff) < maxStep) {
        a->field27A = goal;
    } else {
        a->field27A += maxStep * (diff < 0 ? -1 : 1);
    }
    goal = (s32)outA;
    diff = goal - a->field27C;
    if ((diff < 0 ? -diff : diff) < maxStep) {
        a->field27C = goal;
    } else {
        a->field27C += maxStep * (diff < 0 ? -1 : 1);
    }
    goal = (s32)outD;
    diff = goal - a->field27E;
    if ((diff < 0 ? -diff : diff) < maxStep) {
        a->field27E = goal;
    } else {
        a->field27E += maxStep * (diff < 0 ? -1 : 1);
    }
    goal = (s32)outC;
    diff = goal - a->field280;
    if ((diff < 0 ? -diff : diff) < maxStep) {
        a->field280 = goal;
    } else {
        a->field280 += maxStep * (diff < 0 ? -1 : 1);
    }
    if (flagC != 0) {
        a->field27A = a->field284;
        a->field27E = a->field285;
        a->field27C = a->field286;
        a->field280 = a->field287;
    }
    if (a->timer != 0 && a->mode == 0) {
        a->field27A += a->field284;
        a->field27E += a->field285;
        a->field27C += a->field286;
        a->field280 += a->field287;
    }
}
