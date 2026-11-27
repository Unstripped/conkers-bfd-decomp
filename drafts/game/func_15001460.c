// func_15001460 (src/game/game_2DF70.c): stage 3: full=260 text=258 reloc=0 shape=20; frame 0x138 + callee-saved set + register colouring match (struct tri[4]{s16 v[3]} gives multu j,6; s16 *vtx[32]; 12-byte D_800DBE3C records; 8-byte D_800DBE40; for (j=0;..); cmd = arg0 + i gives the beqzl/lw ra delay slot). 323 vs 325 insns: still missing (a) fresh lw arg0 + separate lb t8/lb v1 loads after the null test (cmd must be an &arg0[i] expression candidate in a1 with i,arg0 in memory), (b) op copy v0=v1, (c) case-5 loop must keep k and an addu a1,k source (non-IV): ((u8 *)&arg0[i])[1+k] with k=0 before if(op==5) reproduces it, (d) spill slot 0x30 vs 0x34
typedef struct {
    u32 w0;
    u32 w1;
} R4DCmd;

typedef struct {
    s16 v[3];
} R4DTri;

typedef struct {
    s16 minX;
    s16 minZ;
    s16 maxX;
    s16 maxZ;
} R4DBoundsXZ;

typedef struct {
    s16 *p[3];
} R4DVtxTri;

extern s32 D_800D2C28[];
extern u8 D_800D2C68;
extern s32 D_800DBE38;
extern s16 **D_800DBE3C;
extern R4DBoundsXZ *D_800DBE40;
extern s16 *D_800DBE44;
extern s8 D_800DBE63;

void func_15001460(R4DCmd *arg0) {
    s32 i;
    s32 n;
    R4DCmd *cmd;
    s32 op;
    s32 j;
    s32 count;
    u32 w;
    s16 first;
    s32 last;
    s16 *vtx[32];
    s32 k;
    R4DTri tri[4];
    s16 min[3];
    s16 max[3];

    if (arg0 != 0) {
        i = 0;
        n = D_800DBE38;
        cmd = arg0 + i;
        if (*(s8 *)cmd != -0x21) {
            op = *(s8 *)cmd;
            do {
                count = 0;
                if ((op >> 4) == 1) {
                    tri[0].v[0] = (cmd->w1 >> 25) & 0x1F;
                    tri[0].v[1] = (cmd->w1 >> 20) & 0x1F;
                    tri[0].v[2] = (cmd->w1 >> 15) & 0x1F;
                    tri[1].v[0] = (cmd->w1 >> 10) & 0x1F;
                    tri[1].v[1] = (cmd->w1 >> 5) & 0x1F;
                    tri[1].v[2] = cmd->w1 & 0x1F;
                    tri[2].v[0] = (cmd->w0 >> 10) & 0x1F;
                    tri[2].v[1] = (cmd->w0 >> 5) & 0x1F;
                    tri[2].v[2] = cmd->w0 & 0x1F;
                    tri[3].v[0] = (cmd->w0 >> 23) & 0x1F;
                    tri[3].v[1] = (cmd->w0 >> 18) & 0x1F;
                    tri[3].v[2] = ((cmd->w1 >> 30) & 3) | ((cmd->w0 >> 13) & 0x1C);
                    count = 4;
                } else if (op == 6) {
                    tri[0].v[0] = (cmd->w0 >> 17) & 0x1F;
                    tri[0].v[1] = (cmd->w0 >> 9) & 0x1F;
                    tri[0].v[2] = (cmd->w0 >> 1) & 0x1F;
                    tri[1].v[0] = (cmd->w1 >> 17) & 0x1F;
                    tri[1].v[1] = (cmd->w1 >> 9) & 0x1F;
                    tri[1].v[2] = (cmd->w1 >> 1) & 0x1F;
                    count = 2;
                } else if (op == 1) {
                    w = cmd->w1;
                    if (((w >> 24) & 0xF) != 0) {
                        w = D_800D2C28[(w >> 24) & 0xF] + w - (D_800D2C68 << 24);
                    }
                    first = ((s32)cmd->w0 >> 12) & 0xFF;
                    last = ((s32)cmd->w0 >> 1) & 0x7F;
                    for (k = (s16)(last - first); k < first; k++) {
                        vtx[k] = (s16 *)w;
                        w += 0x10;
                    }
                } else {
                    k = 0;
                    if (op == 5) {
                        for (; k < 3; k++) {
                            tri[0].v[k] = ((u8 *)cmd)[1 + k] >> 1;
                        }
                        count = 1;
                    }
                }
                for (j = 0; j < count; j++) {
                    if ((u32)vtx[0] >= 0x100001) {
                        s32 c;
                        for (c = 0; c < 3; c++) {
                            if (*(u8 *)&D_800DBE63 == 0) {
                                min[c] = max[c] = vtx[tri[j].v[0]][c];
                                for (k = 1; k < 3; k++) {
                                    if (vtx[tri[j].v[k]][c] < min[c]) {
                                        min[c] = vtx[tri[j].v[k]][c];
                                    } else if (max[c] < vtx[tri[j].v[k]][c]) {
                                        max[c] = vtx[tri[j].v[k]][c];
                                    }
                                    if (vtx[tri[j].v[k]][c] < min[c]) {
                                        min[c] = vtx[tri[j].v[k]][c];
                                    } else if (max[c] < vtx[tri[j].v[k]][c]) {
                                        max[c] = vtx[tri[j].v[k]][c];
                                    }
                                }
                            } else {
                                min[c] = -0x8000;
                                max[c] = 0x7FFF;
                            }
                        }
                    }
                    for (k = 0; k < 3; k++) {
                        ((R4DVtxTri *)D_800DBE3C)[n].p[k] = vtx[tri[j].v[k]];
                    }
                    D_800DBE40[n].minX = min[0];
                    D_800DBE40[n].maxX = max[0];
                    D_800DBE40[n].minZ = min[2];
                    D_800DBE40[n].maxZ = max[2];
                    D_800DBE44[n * 2] = min[1];
                    D_800DBE44[n * 2 + 1] = max[1];
                    n++;
                }
                i++;
                cmd = arg0 + i;
                op = *(s8 *)cmd;
            } while (op != -0x21);
        }
        D_800DBE38 = n;
    }
}
