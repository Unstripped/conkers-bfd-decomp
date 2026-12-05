// func_151E565C (src/game/game_20AE20.c): stage 4 (D10C; n=707 vs 706 so stage 3 by the instruction count): full=425 text=365 reloc=18 shape=90; D10G diagnosis (uopt_trace -l 5/6 + uoptreg2.c cupcosts): the 6/&playerActorCount saved registers are a consequence, not a cause: the stats-loop IVs (actors+i*0x32C, i*2) are coloured before them (adj 20.5/20.3) and pick caller-saved a2/t2 (spilled around the 3 calls) because their caller cost (about 40 = 4 call boundaries x loop frequency 10) does not beat firstUseCost = 0.25 x curstaticno (161 nodes -> 40.25, ties to caller-saved); the leftover s3/s5 then go to 6 (x6 multu + narrowed arg) and &playerActorCount. Two prerequisites found: (1) the block-scoped 'u8 *actor = actors + i*0x32C' local defeats the shared IV (actor var spilled at 84(sp)); write both accesses as '(actors + i * 0x32C)[0x128]' and '*(u8 **)((actors + i * 0x32C) + 0x31C)' (same pointer-sum form, else ixa vs pointer sum give two IVs, Q2253); (2) about 2 fewer CFG nodes: probes deleting the final 'if (alive == 0 || count < 2)' or the unrolled loop's inner if give the target's whole stats loop (s3/s4 IVs, sll/subu/sll x6, li a1,6, playerActorCount rebuilt each pass) and adding one dead if back undoes it. No natural node-removing spelling found yet: case 9 if->assign+if, continue chains -> || / else-if / else, goal>0 folded into the for, j!=4 / j<=3, p!=end, do-while zero loop all leave the IVs caller-saved. Lever seen: declaring func_150859AC(s16, u16) makes the arg 6 a u32 constant (li a1,6, full 416 with the inline IVs) but conflicts with the s16 definition in game_B21B0.c.
typedef struct D10GPlayerTally {
    s16 kills;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} D10GPlayerTally;

typedef struct D10GMatchState {
    u8 pad0[0x42];
    u8 mode;
    u8 pad43[3];
    s16 score[16];
    D10GPlayerTally tally[4];
} D10GMatchState;

#define D10G_MATCH ((D10GMatchState *)D_8008FDD4)

s32 func_150859AC(s16, s16);
extern s32 D_8008FD78;
extern u16 D_800D18A0;
extern s8 D_800E0BE6;
extern s32 pathProgressEntries;
extern s32 maxPlayerIndex;
#define D10G_D_80087270 (*(s8 (*)[])&D_80087270)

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
            if (D_800E0BE6 != 0 && D10G_MATCH->score[i] >= D_800E0BE6) {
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
                    if (*(s8 *)(pathProgressEntries + i * 0x84 + 0x2A) == 0x7F) {
                        D_800E0AC0[i] = *(s8 *)(pathProgressEntries + i * 0x84 + 0x29);
                    } else {
                        D_800E0AC0[i] = *(s8 *)(pathProgressEntries + i * 0x84 + 0x2A);
                    }
                }
            }
        } else {
            for (i = 0; i < humanPlayerCount; i++) {
                if (D10G_D_80087270[i] == 10) {
                    continue;
                }
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                    continue;
                }
                D_800E0AC0[i] = 1;
                score = D10G_MATCH->score[i];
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
                    if (D10G_D_80087270[j] == 10) {
                        continue;
                    }
                    other = D10G_MATCH->score[j];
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
        u8 *actor = actors + i * 0x32C;

        team = actor[0x128];
        stats[team] += D10G_MATCH->score[i];
        stats[team + 4] += func_150859AC(i, 3) * 6 + func_150859AC(i, 4);
        stats[team + 8] = func_150859AC(team, 6);
        stats[team + 12] += *(s16 *)(*(u8 **)(actor + 0x31C) + 0x1AA);
    }
    key = 8;
    goal = -1;
    switch (D10G_MATCH->mode) {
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
        if (D10G_D_80087270[i] != 10) {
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
