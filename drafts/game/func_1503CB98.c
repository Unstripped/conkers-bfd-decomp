// func_1503CB98 (src/game/game_68C70.c): stage 4 (D8Y): full=66 text=66 reloc=0 shape=14; frame 0x178 and instruction count now match (D8P draft full=63 was 4 insns short). pts fill as a 4-trip loop with m = matrices + (j << 6): the shift blocks uopt strength reduction, so each unrolled copy rebuilds addiu base,matrices,0x600/0x640/0x680/0x6C0 like the target (j*0x40, the [j] index or straight-line matrices + K all fold into one base / load offsets). Left: the four bases land in v0/v1/a0/a1 (as1 hoists them) where the target reuses v0 (one variable m, 4 defs, never substituted); current computed in both if-arms and CSE'd into prev (target: current once before the branch, prev = v1+s1-64 recomputed); s-register ring shifted by one (current s1 vs s5); &pts (addiu sp,196) and sample scheduling. Derived rule (uoptinput readnxtinst, .scratch/D3Q/uoptinput.c:1678): a same-block LOD of a local assigned Uadd(x, const) (Adt/Hdt/Jdt/Ldt) is replaced by x with the constant folded into the load offset unless bigtree(20), treekilled (a leaf var redefined/killed since the def) or (count==1 && (!vreg || has_ilod)); curblk == blockno for every local of the procedure, so nested scopes do not stop it; has_ilod (m = *(actor+0x1D4) + K) stops it but the ilod is then reloaded after each pts store (pts is address-taken through sample). Rejected: u8/s16/u32 j, straight-line per-matrix pointer (m or prev), ilod-based def, inline sample, pts[i] indexing (no ptsOffset IV), current after the if, prev spellings (all 63-175).
extern u8 actors[];
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_150440A0(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_1503CB98(s32 arg0, s32 arg1, f32 arg2, u8 *arg3) {
    f32 length;
    f32 dir[3];
    f32 x;
    f32 y;
    f32 z;
    f32 nextX;
    f32 nextY;
    f32 nextZ;
    u8 *actor;
    f32 inverse;
    f32 scale;
    u8 *matrices;
    f32 mtx[4][4];
    f32 pts[5][3];
    s32 offset;
    s32 i;
    s32 ptsOffset;
    f32 *cursor;
    f32 *end;
    u8 *current;
    f32 *prev;
    f32 *sample;
    s32 j;
    f32 (*m)[4];

    actor = actors + arg0 * 0x32C;
    func_150A9B0C((f32 *)mtx, *(f32 *)(actor + 0xB8), *(f32 *)(actor + 0x40), *(f32 *)(actor + 0xC4), 1.0f, 1.0f, 1.0f);
    cursor = (f32 *)arg3;
    offset = 0x600;
    i = 0;
    ptsOffset = 0;
    end = cursor + 12;
    do {
        matrices = *(u8 **)(actor + 0x1D4);
        current = matrices + offset;
        if (i == 0) {
            prev = (f32 *)mtx;
        } else {
            prev = (f32 *)(matrices + (offset - 0x40));
        }
        dir[0] = prev[4];
        dir[1] = prev[5];
        dir[2] = prev[6];
        length = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        if (length != 0.0f) {
            inverse = 1.0f / length;
            dir[0] *= inverse;
            dir[1] *= inverse;
            dir[2] *= inverse;
        }
        x = cursor[0];
        y = cursor[1];
        z = cursor[2];
        nextX = cursor[3];
        nextY = cursor[4];
        nextZ = cursor[5];
        if (arg1 == 2) {
            sample = (f32 *)((u8 *)pts + ptsOffset);
            if (i == 0) {
                for (j = 24; j < 28; j++) {
                    m = (f32 (*)[4])(matrices + (j << 6));
                    pts[j - 24][0] = m[3][0];
                    pts[j - 24][1] = m[3][1];
                    pts[j - 24][2] = m[3][2];
                }
                pts[4][0] = (pts[3][0] - pts[2][0]) + pts[3][0];
                pts[4][1] = (pts[3][1] - pts[2][1]) + pts[3][1];
                pts[4][2] = (pts[3][2] - pts[2][2]) + pts[3][2];
            }
            x += (sample[0] - x) * arg2;
            y += (sample[1] - y) * arg2;
            z += (sample[2] - z) * arg2;
            nextX += (sample[3] - nextX) * arg2;
            nextY += (sample[4] - nextY) * arg2;
            nextZ += (sample[5] - nextZ) * arg2;
        }
        if (x == nextX && z == nextZ) {
            x += 1.0f;
        }
        func_150440A0(current, x, y, z, nextX, nextY, nextZ, dir[0], dir[1], dir[2]);
        scale = *(f32 *)(actor + 0x14C);
        func_15043EC8(current, scale, *(f32 *)(actor + 0x150), scale, x, y, z);
        cursor += 3;
        offset += 0x40;
        i++;
        ptsOffset += 0xC;
    } while (cursor < end);
    if (arg1 != 2) {
        arg3[0x4E] = 0x1E;
    }
}
