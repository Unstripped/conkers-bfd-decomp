// func_151E565C (src/game/game_20AE20.c): stage 4: full=456 text=403 reloc=18 shape=90; frame 0xC0 + s0-s5 + result home 0x9C/team home 0xAC/cfe temp 0x4C match (block-scoped s8 *entry in the 0x80 arm and s32 *p for the zero loop give the target's two extra words before the call temps); final 4-bit section is a 4-trip loop uopt unrolls (reloc-only D_800E0AB1..3 vs D_800E0AB0+k); case 9 is if/else (key=4 / key=0); switch on u8 field 0x42 uses jtbl_800ABA38_game (11 words). Remaining: battle stats loop regalloc: constant 6 (x*6 and the 3rd call arg) and &playerActorCount win s3/s5 so the actors IV (target s3) and i*2 IV (target s4) spill to 0x44/0x48 (+3 insns); ranking loop shares &stats[i]/&stats[j] between 2nd/3rd compares instead of 1st/2nd; race branch D_800E0AAA=-1 uses s5 (target fresh li -1)
s32 func_150859AC(s16, s16);
extern s32 D_8008FD78;
extern u16 D_800D18A0;
extern s8 D_800E0BE6;
extern s32 pathProgressEntries;
extern s32 maxPlayerIndex;
#define D10C_D_80087270 (*(s8 (*)[])&D_80087270)

s32 func_151E565C(void) {
    s32 i;
    s32 j;
    s16 limit;
    s16 score;
    s16 other;
    s8 key;
    s8 mask;
    s32 team;
    s32 goal;
    s32 count;
    s32 alive;
    s32 result;
    s32 stats[16];

    result = 0;
    if (matchOver != 0) {
        return 1;
    }
    if (modeOptions[3] >= 3 && D_8008FD78 <= 0) {
        D_800E0AAA = -1;
        result = 1;
    }
    if (D_8008FDC8 != 0) {
        limit = -1;
        for (i = 0; i < playerActorCount; i++) {
            if (D_800E0BE6 != 0 && *(s16 *)(D_8008FDD4 + i * 2 + 0x46) >= D_800E0BE6) {
                result = 1;
                limit = D_800E0BE6;
            }
            if ((D_800D18A0 & (1 << i)) && D_800E0AB0[i] == -1) {
                D_800E0AB0[i] = D_800E0AA9--;
            }
        }
        D_800E0AAA = -1;
        if (D_800BE618 - D_8008FD70 < 2 || D_8008FD94 - D_8008FD70 <= 0) {
            result = 1;
        }
        if (D_8008FDC0 & 0x80) {
            for (i = 0; i < humanPlayerCount; i++) {
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                } else {
                    s8 *entry = (s8 *)(pathProgressEntries + i * 0x84);

                    if (entry[0x2A] == 0x7F) {
                        D_800E0AC0[i] = entry[0x29];
                    } else {
                        D_800E0AC0[i] = entry[0x2A];
                    }
                }
            }
        } else {
            for (i = 0; i < humanPlayerCount; i++) {
                if (D10C_D_80087270[i] == 10) {
                    continue;
                }
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                    continue;
                }
                D_800E0AC0[i] = 1;
                score = *(s16 *)(D_8008FDD4 + i * 2 + 0x46);
                if (score >= limit) {
                    score += 1000;
                }
                score -= ((s16 *)D_800E0AD0)[i];
                for (j = 0; j < playerActorCount; j++) {
                    if (j == i) {
                        continue;
                    }
                    if (D_800E0AB0[j] != -1) {
                        continue;
                    }
                    if (D10C_D_80087270[j] == 10) {
                        continue;
                    }
                    other = *(s16 *)(D_8008FDD4 + j * 2 + 0x46);
                    if (other >= limit) {
                        other += 1000;
                    }
                    other -= ((s16 *)D_800E0AD0)[j];
                    if (score < other) {
                        D_800E0AC0[i]++;
                    } else if (score == other) {
                        if (*(s16 *)(*(u8 **)(actors + j * 0x32C + 0x31C) + 0x1AA) < *(s16 *)(*(u8 **)(actors + i * 0x32C + 0x31C) + 0x1AA)) {
                            D_800E0AC0[i]++;
                        } else if (*(s16 *)(*(u8 **)(actors + i * 0x32C + 0x31C) + 0x1AA) == *(s16 *)(*(u8 **)(actors + j * 0x32C + 0x31C) + 0x1AA) && j < i && maxPlayerIndex < j) {
                            D_800E0AC0[i]++;
                        }
                    }
                }
            }
        }
        matchOver = result;
        return result;
    }
    {
        s32 *p;

        for (p = stats; p < &stats[16]; p++) {
            *p = 0;
        }
    }
    for (i = 0; i < playerActorCount; i++) {
        team = *(u8 *)(actors + i * 0x32C + 0x128);
        stats[team] += *(s16 *)(D_8008FDD4 + i * 2 + 0x46);
        stats[team + 4] += func_150859AC(i, 3) * 6 + func_150859AC(i, 4);
        stats[team + 8] = func_150859AC(team, 6);
        stats[team + 12] += *(s16 *)(*(u8 **)(actors + i * 0x32C + 0x31C) + 0x1AA);
    }
    key = 8;
    goal = -1;
    switch (*(u8 *)(D_8008FDD4 + 0x42)) {
        case 0:
            goal = modeOptions[4];
            break;
        case 2:
        case 8:
        case 10:
            goal = modeOptions[0x12];
            break;
        case 9:
            if (modeOptions[3] < 3) {
                key = 4;
            } else {
                key = 0;
            }
            break;
    }
    if (goal > 0) {
        for (i = 0; i < D_800E0BB0; i++) {
            if (stats[key + i] >= goal) {
                result = 1;
                D_800E0AAA = i;
            }
        }
    }
    hudLayoutSetPosition(0x14, 0x14);
    for (i = 0; i < D_800E0BB0; i++) {
        if (D_800E0AB0[i] != -1) {
            D_800E0AC0[i] = D_800E0AB0[i];
            continue;
        }
        D_800E0AC0[i] = 1;
        for (j = 0; j < D_800E0BB0; j++) {
            if (j == i) {
                continue;
            }
            if (D_800E0AB0[j] != -1) {
                continue;
            }
            if (stats[i + key] < stats[j + key]) {
                D_800E0AC0[i]++;
            } else if (stats[i + key] == stats[j + key]) {
                if (stats[i] < stats[j]) {
                    D_800E0AC0[i]++;
                } else if (stats[i] == stats[j] && stats[j + 12] < stats[i + 12]) {
                    D_800E0AC0[i]++;
                }
            }
        }
    }
    mask = 0;
    count = 0;
    for (i = 0; i < playerActorCount; i++) {
        if (D10C_D_80087270[i] != 10) {
            team = *(u8 *)(actors + i * 0x32C + 0x128);
            if (!(D_800D18A0 & (1 << i))) {
                mask |= 1 << team;
            }
        }
    }
    alive = 0;
    for (j = 0; j < 4; j++) {
        if (mask & (1 << j)) {
            count++;
            if (D_800E0AA8 & (1 << j)) {
                alive++;
            }
        } else if (D_800E0AB0[j] == -1) {
            D_800E0AB0[j] = D_800E0AA9;
            D_800E0AA9--;
        }
    }
    if (alive == 0 || count < 2) {
        result = 1;
        D_800E0AAA = -1;
    }
    matchOver = result;
    return result;
}
