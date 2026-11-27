// func_1508C5B8 (src/game/game_B4080.c): stage 3: full=329 text=284 reloc=9 shape=89 (275 vs 261 insns, frame 0xC0 matches); structured C from asm: dist[]/ids[] top-3 insertion (loop writes slot+1 first), x0/bx/cx three copies of actor x (target dx = bx-ax not folded), u8 a/b cursor pair with u8++ masks; remaining: s-reg ownership (a=s3,b=s2 in target), D_8008FD8C address hoisted into s7, branch-likely delay forms, D_800D23B0 loaded via s6 address
extern f32 D_8009DA68;

s32 func_1508C5B8(s32 arg0, s32 arg1) {
    f32 dist[4];
    s8 ids[4];
    s32 *owners;
    u8 *fp;
    u8 *cur;
    f32 ax;
    f32 bx;
    f32 cx;
    f32 dx;
    f32 dz;
    f32 d;
    s32 count;
    s32 player;
    s32 cand;
    s32 n;
    s32 id;
    u8 a;
    u8 b;
    u8 type;

    a = *(u8 *)((u8 *)D_800D23B0 + 0x1700);
    b = *(u8 *)((u8 *)D_800D23B0 + 0x1701);
    owners = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    if (arg1 != 0) {
        player = 0;
        if (D_8008FD90 > 0) {
            fp = &actors;
            do {
                ax = *(f32 *)(fp + 0x14);
                bx = *(f32 *)(fp + 0x14);
                cx = *(f32 *)(fp + 0x14);
                count = D_8008FD8C;
                for (n = 0; n < 3; n++) {
                    ids[n] = -1;
                    dist[n] = D_8009DA68;
                }
                for (cand = D_8008FD90; cand < count; cand++) {
                    if (owners[player] != owners[cand] &&
                        !(*(s32 *)((u8 *)D_800D23B0 + player * 4 + 0x16C0) & (0x10001 << cand))) {
                        dx = bx - ax;
                        dz = cx - *(f32 *)(fp + 0x1C);
                        if (player == *(s32 *)((u8 *)D_800D23B0 + cand * 4 + 0x11C)) {
                            dx *= 0.5f;
                            dz *= 0.5f;
                        }
                        d = dx * dx + dz * dz;
                        if (d < dist[2]) {
                            n = 2;
                            do {
                                dist[n + 1] = dist[n];
                                ids[n + 1] = ids[n];
                                dist[n] = d;
                                ids[n] = cand;
                                n--;
                            } while (n >= 0 && d < dist[n]);
                        }
                    }
                }
                for (n = 0; n < 3; n++) {
                    id = ids[n];
                    if (id != -1) {
                        *(s32 *)((u8 *)D_800D23B0 + player * 4 + 0x16C0) &= ~(0x10001 << id);
                        *(s32 *)((u8 *)D_800D23B0 + id * 4 + 0x16C0) &= ~(0x10001 << player);
                        func_1508C1A4(player, id);
                    }
                }
                player++;
                fp += 0x32C;
            } while (player < D_8008FD90);
        }
    }
    if (arg1 != 0) {
        cur = &actors + a * 0x32C;
        do {
            type = cur[0x128];
            n = 0;
            do {
                b++;
                if (b >= D_8008FD8C) {
                    a++;
                    if (a >= D_8008FD8C - 1) {
                        a = 0;
                    }
                    b = a + 1;
                    cur = &actors + a * 0x32C;
                    type = cur[0x128];
                }
                *(s32 *)((u8 *)D_800D23B0 + a * 4 + 0x16C0) &= ~(0x10001 << b);
                *(s32 *)((u8 *)D_800D23B0 + b * 4 + 0x16C0) &= ~(0x10001 << a);
                n++;
            } while (n < 0x40 && ((D_800D18A0 & ((1 << a) | (1 << b))) || type == (&actors + b * 0x32C)[0x128]));
            func_1508C1A4(a, b);
            arg1--;
        } while (arg1 != 0);
    }
    *(u8 *)((u8 *)D_800D23B0 + 0x1700) = a;
    *(u8 *)((u8 *)D_800D23B0 + 0x1701) = b;
    return *(s32 *)((u8 *)D_800D23B0 + arg0 * 4 + 0x16C0);
}
