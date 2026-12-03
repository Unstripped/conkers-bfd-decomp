// func_15111AF4 (src/game/game_13D350.c): stage 6: full=4 text=2 reloc=2 shape=4 (D8BA lever pass, base 6b6c6017; draft updated to current names: viewScissorEmit, screenFillRect, identityMtx). Reloc 2 = own jtbl_800A2F30_game (6 entries, switch(i)). Remaining text: yaw lwc1 $f2,500(sp) must sit in the currentLevel==0x41 test block before 'bne v1,0x41' (ugen record order, not as1: as1probe line-number grids do not move a load across the branch). Derived rule (D3Z/D4J, uopt 7.1 source, re-checked): stack-param range = (live & avail) | appear, avail from first appearance flows to every successor, so any yaw appearance in/before the test block also puts the else-if screenFillRect path in the range (f2 saved round the call, 34); the target's range {test block, then-arm} + reload at the join needs an appearance whose avail does not reach the else path -- no C construct found; rlod-move only applies to loop-first blocks and lands after the branch. Kept 2 FAKE no-code CFG nodes (env/FC colour). See .scratch/D4J/notes.txt, .scratch/D3Z/notes.txt.
typedef struct D3CEntry {
    u16 width;
    u16 height;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
} D3CEntry;
typedef struct D3CQuad {
    s32 tex;
    s32 kind;
} D3CQuad;
typedef struct D3CBytes2 {
    u8 v[2];
} D3CBytes2;
typedef struct D3CHalves2 {
    s16 v[2];
} D3CHalves2;

extern D3CBytes2 D_800891EC;
extern D3CBytes2 D_800891F0;
extern D3CHalves2 D_800891F4;
extern D3CBytes2 D_800891F8;
extern D3CBytes2 D_800891FC;
extern D3CEntry D_800A2DA0[];
extern u8 drawBufferIndex;
extern u8 *D_800DBEB0;
extern s32 D_800DBE88[][2];
extern u8 identityMtx[];
void func_150A7790(void *, s32);
Game13D350Command *func_15110CFC(Game13D350Command *, s32 *, s32, s32, s32, u32, u32, u32, u32, f32, f32, f32,
                                 u8, f32 *, s32, s32 *, s32 *, D3CQuad *, s32 *, D3CBytes2 *, D3CBytes2 *,
                                 D3CHalves2 *, D3CBytes2 *, D3CBytes2 *, s32);

Game13D350Command *func_15111AF4(Game13D350Command *arg0, f32 x, f32 y, f32 z, f32 pitch, f32 yaw, f32 roll,
                                 s32 visible) {
    s32 i;
    s32 end;
    s32 j;
    s32 idx;
    s32 start;
    s32 mode;
    s32 *table;
    f32 mtx[16];
    f32 viewMtx[16];
    s32 vtx;
    s32 count;
    s32 first;
    D3CQuad quads[4];
    s32 kind;
    s32 lastKind;
    f32 fov;
    u8 colour[3];
    D3CBytes2 sp104 = D_800891EC;
    D3CBytes2 sp100 = D_800891F0;
    D3CHalves2 spFC = D_800891F4;
    D3CBytes2 spF8 = D_800891F8;
    D3CBytes2 spF4 = D_800891FC;

    { Game13D350Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    arg0 = viewScissorEmit(arg0, D_80082FA6, 0, 0, 0, 0);
    arg0 = func_1501A680(arg0);
    if (maxPlayerIndex != 1) {
        fov = 80.0f;
    } else {
        fov = 95.0f;
    }
    if (currentLevel == 0x41) {
        yaw -= 119.0f;
        if (yaw < 0.0f) {
            yaw += 360.0f;
        }
    } else if (currentLevel == 0x3C ||
               (currentLevel == 0x13 && D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1))) {
        arg0 = screenFillRect(arg0, (s32)*(f32 *)((u8 *)renderViews + renderPlayerIndex * 0x180 + 0x2C),
                             (s32)*(f32 *)((u8 *)renderViews + renderPlayerIndex * 0x180 + 0x24),
                             (s32)(*(f32 *)((u8 *)renderViews + renderPlayerIndex * 0x180 + 0x30) - 1.0f),
                             (s32)*(f32 *)((u8 *)renderViews + renderPlayerIndex * 0x180 + 0x28), 0, 0, 0);
    }
    colour[0] = ((u8 *)levelSettings)[5];
    colour[1] = ((u8 *)levelSettings)[6];
    colour[2] = ((u8 *)levelSettings)[7];
    { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game13D350Command *env; do {} while (0); env = arg0; // FAKE
    if (colour[0] + colour[1] + colour[2] == 0x2FD) {
        { Game13D350Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    } else {
        arg0++; env->w0 = 0xFB000000; env->w1 = _SHIFTL(colour[0], 24, 8) | _SHIFTL(colour[1], 16, 8) | _SHIFTL(colour[2], 8, 8) | _SHIFTL(0xFF, 0, 8);
        { Game13D350Command *command = arg0++; do {} while (0); command->w0 = 0xFC129A25; command->w1 = 0xFF37FFFF; } // FAKE
    } }
    { Game13D350Command *command = arg0++; command->w0 = 0xEF08AC0F; command->w1 = 0x0F0A4004; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5500000; command->w1 = 0x07000000; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5481000; command->w1 = 0x00080200; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000F407C; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5400800; command->w1 = 0x01080200; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x010F407C; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5000100; command->w1 = 0x06000000; }
    func_151102CC(mtx, pitch, yaw, roll);
    func_150A7A48(mtx, renderViews[renderPlayerIndex].payload, viewMtx);
    func_150A7790(viewMtx, (s32)(D_800DBEB0 + (((renderPlayerIndex * 2) + drawBufferIndex) << 6)));
    { Game13D350Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = (u32)(D_800DBEB0 + (((renderPlayerIndex * 2) + drawBufferIndex) << 6)); }
    { Game13D350Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)identityMtx; }
    { Game13D350Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = *(u16 *)((u8 *)renderViews + renderPlayerIndex * 0x180 + 0xB8); }
    table = D_800891BC[levelSettings->selection];
    count = 0;
    vtx = D_800DBE88[renderPlayerIndex][drawBufferIndex];
    first = 0;
    lastKind = -1;
    if (visible < 0) {
        visible = 0;
    }
    end = (currentLevel == 12) ? 6 : 5;
    start = (currentLevel != 25) ? 0 : 4;
    for (i = start; i < end; i++) {
        switch (i) {
        case 0:
            if (yaw <= 180.0f && fov < yaw) {
                continue;
            }
            if (180.0f < yaw && yaw < 360.0f - fov) {
                continue;
            }
            break;
        case 1:
            if (270.0f + fov < yaw || yaw < 270.0f - fov) {
                continue;
            }
            break;
        case 2:
            if (180.0f + fov < yaw || yaw < 180.0f - fov) {
                continue;
            }
            break;
        case 3:
            if (90.0f + fov < yaw || yaw < 90.0f - fov) {
                continue;
            }
            break;
        case 4:
            if (-90.0f + fov < pitch || pitch < -90.0f - fov) {
                continue;
            }
            break;
        case 5:
            if (90.0f + fov < pitch || pitch < 90.0f - fov || visible < 300) {
                continue;
            }
            break;
        }
        if (D_800A2DA0[i].h4 == D_800A2DA0[i].hA) {
            mode = 0x78;
        } else if (D_800A2DA0[i].h6 == D_800A2DA0[i].hC) {
            mode = 0x79;
        } else {
            mode = 0x7A;
        }
        idx = (i == 5) ? 0 : i;
        arg0 = func_15110CFC(arg0, &vtx, table[idx], 0, 2, D_800A2DA0[i].width, D_800A2DA0[i].height, 0x3C, 0x1E, D_800A2DA0[i].h4,
                             D_800A2DA0[i].h6, D_800A2DA0[i].h8, mode, mtx, visible, &count, &first, quads, &lastKind, &sp104,
                             &sp100, &spFC, &spF8, &spF4, idx);
    }
    if (count != 0) {
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(1, 24, 8) | _SHIFTL(count, 12, 8) | _SHIFTL(count, 1, 7); command->w1 = vtx + first * 16; }
        for (j = 0; j < count; j += 4) {
            kind = quads[j >> 2].kind;
            { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = quads[j >> 2].tex; }
            { Game13D350Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF000; }
            { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = quads[j >> 2].tex + spFC.v[kind]; }
            { Game13D350Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xF0000000; command->w1 = _SHIFTL(6, 24, 3) | _SHIFTL(spF8.v[kind], 14, 10); }
            if (kind != lastKind) {
                lastKind = kind;
                { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xD7, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 11, 3) | _SHIFTL(spF4.v[kind], 8, 3) | _SHIFTL(1, 1, 7); command->w1 = 0xFFFFFFFF; }
            }
            { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0x05, 24, 8) | (_SHIFTL((j + 2) * 2, 16, 8) | _SHIFTL(j * 2, 8, 8) | _SHIFTL((j + 1) * 2, 0, 8)); command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0x05, 24, 8) | (_SHIFTL((j + 3) * 2, 16, 8) | _SHIFTL(j * 2, 8, 8) | _SHIFTL((j + 2) * 2, 0, 8)); command->w1 = 0; }
        }
    }
    return arg0;
}
