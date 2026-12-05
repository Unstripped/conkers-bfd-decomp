// func_15184368 (src/game/game_1B1600.c): stage 6 text match: full=20 text=0 reloc=20 shape=20; all remaining diffs are relocations: (1) func's literal pool 0x800A7350-0x800A7377 as C literals (5000.0f, 0.3f, 0.57735f, 5000.0f, -1000000.0f, 0.0001f, 0.01f, 57.295776f, 32767.0f, 0.02f; proven by 0.3f's late colouring) needs a rodata placement; (2) D_800D3680+4 must be a separate symbol D_800D3684 (every same-symbol spelling shares one lda base); (3) D_8008D3F8+0x18 vs D_8008D410 (same address). Keys: no p pointer (D_800DDFB0[view] direct), block-scoped ratio in the <200 arm and block-scoped maxAbs in the do body (.bgnb for as1 hoists), func_150AD9A0(delta[0], minY, delta[2]), sqrtf(dz*dz + dx*dx), pos + product order, tail reads actors[arg0] directly
/* Draft for func_15184368 (game_1B1600.c). Needs, in the file: Game184DF0Actor with
 * `s16 field_CC` at 0xCC (pad20[0xAC], field_CC, padCE[0x55]) and `u8 field_1DD` at 0x1DD
 * (pad1D8[5], field_1DD, pad1DE[0x14E]); Game184150Matrix; actors[].
 * Text-identical to the target modulo relocations: literal pool D_800A7350..D_800A7374
 * (this function's own .rodata, 10 words) and D_800D3684 (separate symbol = D_800D3680 + 4).
 */
typedef struct D10QLight {
    struct D10QLight *next;
    u8 unk4;
    u8 pad5[4];
    u8 unk9;
    u8 padA[4];
    s16 x;
    s16 y;
    s16 z;
} D10QLight;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_150AD9A0(s32, s32, s32);
f32 func_150AD930(void *);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15047390(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15047F00(void *, void *, f32, f32, f32, f32, f32);
f32 func_150484A0(f32, f32);
void func_150A7A48(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7790(void *, s32);
extern void *lightList;
extern u8 D_800DBFF4[];
extern f32 D_800DDFB0[][3];
extern f32 D_800DE010[3];
extern f32 D_800DE028;
extern f32 D_800DE02C;
extern s32 D_800DE034;
extern s32 D_800DE038;
extern f32 D_800DE03C;
extern u8 D_800DE040;
extern u8 D_800DE048[];
extern u8 D_800DF0E1;
extern Game184150Matrix D_800DF0F8[];
extern f32 D_800DF6F8;
extern f32 D_800D3680;
extern f32 D_800D3684;
extern s8 D_8008D3F8[8][3];
extern f32 clipNearZ;
extern f32 clipFarZ;
extern u8 drawBufferIndex;
extern s32 D_800DF088;
extern u16 D_800DF0D0[];
extern u8 D_800DF2F8[];

f32 func_15184368(s32 arg0, s32 view, f32 sx, f32 sy, f32 sz, f32 minDist) {
    f32 delta[3];
    f32 pos[3];
    f32 target[3];
    f32 x;
    f32 y;
    f32 z;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    f32 best;
    f32 v;
    f32 dist;
    f32 proj[16];
    f32 scaleMtx[16];
    f32 scale;
    s32 done;
    s32 i;
    D10QLight *light;
    f32 lp[3];
    Game184DF0Actor *actor;
    s32 count;
    f32 minY;
    f32 f;

    actor = &actors[arg0];
    done = 0;
    best = 5000.0f;
    pos[0] = actor->x;
    pos[1] = actor->y;
    pos[2] = actor->z;
    scale = 2.0f;
    count = 0;
    if (D_800DE034 == 0) {
        for (light = lightList; light != NULL; light = light->next) {
            if (light->unk4 == 0 && light->unk9 == 0) {
                lp[0] = light->x;
                lp[1] = light->y;
                lp[2] = light->z;
                dist = func_150AD9A0(lp[0] - pos[0], lp[1] - pos[1], lp[2] - pos[2]);
                if (dist < best && minDist < dist) {
                    best = dist;
                    count++;
                    target[0] = lp[0];
                    target[1] = lp[1];
                    target[2] = lp[2];
                }
            }
        }
    }
    if (count == 0) {
        if (minDist != 0.0f) {
            return 0.0f;
        }
        if (D_800DE010[1] <= 0.0f) {
            D_800DE010[0] = 100.0f;
            D_800DE010[1] = 600.0f;
            D_800DE010[2] = -200.0f;
        }
        best = 1.0f;
        target[0] = pos[0] + D_800DE010[0] * D_800DE03C;
        target[1] = pos[1] + D_800DE010[1] * D_800DE03C;
        target[2] = pos[2] + D_800DE010[2] * D_800DE03C;
    }
    if (*(s32 *)D_800DBFF4 != 0 || D_800DE038 >= 2) {
        D_800DDFB0[view][0] = target[0];
        D_800DDFB0[view][1] = target[1];
        D_800DDFB0[view][2] = target[2];
    } else {
        D_800DDFB0[view][0] += (target[0] - D_800DDFB0[view][0]) * 0.3f;
        D_800DDFB0[view][1] += (target[1] - D_800DDFB0[view][1]) * 0.3f;
        D_800DDFB0[view][2] += (target[2] - D_800DDFB0[view][2]) * 0.3f;
    }
    vec3Delta(pos, D_800DDFB0[view], delta);
    D_800DF6F8 = func_150AD930(delta);
    if (D_800DF6F8 < 200.0f) {
        f32 ratio = 200.0f / D_800DF6F8;

        D_800DF6F8 = 200.0f;
        D_800DDFB0[view][0] += delta[0] * ratio - delta[0];
        delta[0] *= ratio;
        D_800DDFB0[view][1] += delta[1] * ratio - delta[1];
        delta[1] *= ratio;
        D_800DDFB0[view][2] += delta[2] * ratio - delta[2];
        delta[2] *= ratio;
    }
    if (D_800DE040 != 0) {
        minY = sqrtf(delta[2] * delta[2] + delta[0] * delta[0]) * 0.57735f;
        if (minY < 10.0f) {
            minY = 10.0f;
        }
    } else {
        minY = 10.0f;
    }
    if (delta[1] < minY) {
        D_800DDFB0[view][1] += minY - delta[1];
        delta[1] = minY;
        dist = func_150AD9A0(delta[0], minY, delta[2]);
        f = D_800DF6F8 / dist;
        D_800DF6F8 = dist;
        D_800DDFB0[view][0] += delta[0] * f - delta[0];
        D_800DDFB0[view][1] += delta[1] * f - delta[1];
        D_800DDFB0[view][2] += delta[2] * f - delta[2];
    }
    if (5000.0f * D_800DE03C < D_800DF6F8) {
        clipFarZ = clipNearZ = 0.0f;
        return 0.0f;
    }
    if (D_800DF0E1 != 0) {
        sy *= 0.25f;
        clipNearZ = -(D_800DE028 * D_800DE03C * 0.5f) - D_800DF6F8;
    } else {
        clipNearZ = -D_800DE028 * D_800DE03C - D_800DF6F8;
    }
    func_15047390(D_800DF0F8[view].values, D_800DDFB0[view][0], D_800DDFB0[view][1], D_800DDFB0[view][2], pos[0],
                  pos[1], pos[2], 0.0f, 1.0f, 0.0f);
    maxY = 0.0f;
    maxX = 0.0f;
    maxZ = -1000000.0f;
    for (i = 0; i < 8; i++) {
        matrixTransformPoint(D_800DF0F8[view].values, pos[0] + D_8008D3F8[i][0] * sx, pos[1] + D_8008D3F8[i][1] * sy,
                             pos[2] + D_8008D3F8[i][2] * sz, &x, &y, &z);
        if (z == 0.0f) {
            z = 0.0001f;
        }
        x /= z;
        y /= z;
        if (x < 0.0f) {
            x = -x;
        }
        if (maxX < x) {
            maxX = x;
        }
        if (y < 0.0f) {
            y = -y;
        }
        if (maxY < y) {
            maxY = y;
        }
        if (maxZ < z) {
            maxZ = z;
        }
    }
    if (maxX < 0.01f || maxY < 0.01f) {
        clipFarZ = clipNearZ = 0.0f;
        return 0.0f;
    }
    D_800D3680 = 1.0f / maxX;
    D_800D3684 = 1.0f / maxY;
    if (D_800D3680 < 1.0f) {
        D_800D3680 = 1.0f;
    }
    if (D_800D3684 < 1.0f) {
        D_800D3684 = 1.0f;
    }
    if (maxZ < -1.0f) {
        clipFarZ = maxZ;
        do {
            f32 maxAbs = 1.0f;

            func_15047F00(proj, &D_800DF0D0[view], func_150484A0(1.0f, D_800D3684) * 57.295776f,
                          func_150484A0(1.0f, D_800D3680) * 57.295776f, -clipFarZ, -clipNearZ, scale);
            func_150A7A48(D_800DF0F8[view].values, proj, proj);
            for (i = 0; i < 16; i++) {
                v = proj[i];
                if (v < 0.0f) {
                    v = -v;
                }
                if (maxAbs < v) {
                    maxAbs = v;
                }
            }
            if (maxAbs < 32767.0f) {
                done = 1;
            } else {
                scale *= 0.5f;
            }
        } while (!done);
        func_150A7CB0(scaleMtx, 0.5f, 0.5f, 1.0f);
        func_150A7A48(proj, scaleMtx, proj);
        func_150A7790(proj, (s32)(D_800DF2F8 + (view << 7) + (drawBufferIndex << 6)));
    } else {
        clipFarZ = clipNearZ = 0.0f;
        return 0.0f;
    }
    D_800DF088 = ((s32)D_800DE048 + 0x3F) & ~0x3F;
    D_800DE02C = 0xFF - (actors[arg0].field_1DD >> 1);
    if (D_800DE02C > 185.0f) {
        D_800DE02C = 185.0f;
    }
    f = actors[arg0].field_CC;
    if (f < -10.0f) {
        D_800DE02C += D_800DE02C * (f + 10.0f) * 0.02f;
        if (D_800DE02C <= 5.0f) {
            return 0.0f;
        }
    }
    return best;
}
