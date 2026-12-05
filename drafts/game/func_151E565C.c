// func_151E565C (src/game/game_20AE20.c): stage 4: full=425 text=365 reloc=18 shape=90; frame 0xC0, s0-s5, result home 0x9C, team home 0xAC, f4 call temp 0x4C all match. Locals i,j,s16 limit/score/other, s8 key/mask, team, goal(s32), count, alive, result, stats[16]; block-scoped s32 *p (zero loop) and u8 *actor (stats loop body) give the two words before the cfe call temps; D10CMatchState view of D_8008FDD4 (score[] at 0x46, mode at 0x42); final 4-bit section is a 4-trip loop uopt unrolls (reloc-only D_800E0AB1..3); case 9 is if/else; switch uses jtbl_800ABA38_game (11 words). Remaining regalloc only: constant 6 (x*6 + 3rd call arg) and &playerActorCount take callee-saved regs where the target keeps the actors IV (s3) and i*2 IV (s4), so +3 insns of IV spills; ranking loop shares &stats[i]/&stats[j] between the 2nd/3rd compares (target 1st/2nd); race-branch D_800E0AAA=-1 uses the coloured -1 (target fresh li); limit/-1/D_80087270 regs shifted. Tried: (s16)6, 6U, *3*2, dead-if CFG probe (worse), ternary score (frame +8), entry/p/actor block-local combos, D_80087270 as (*(s8 (*)[])).
typedef struct D10CPlayerTally {
    s16 kills;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} D10CPlayerTally;

typedef struct D10CMatchState {
    u8 pad0[0x42];
    u8 mode;
    u8 pad43[3];
    s16 score[16];
    D10CPlayerTally tally[4];
} D10CMatchState;

#define D10C_MATCH ((D10CMatchState *)D_8008FDD4)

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
            if (D_800E0BE6 != 0 && D10C_MATCH->score[i] >= D_800E0BE6) {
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
                if (D10C_D_80087270[i] == 10) {
                    continue;
                }
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                    continue;
                }
                D_800E0AC0[i] = 1;
                score = D10C_MATCH->score[i];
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
                    other = D10C_MATCH->score[j];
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
        stats[team] += D10C_MATCH->score[i];
        stats[team + 4] += func_150859AC(i, 3) * 6 + func_150859AC(i, 4);
        stats[team + 8] = func_150859AC(team, 6);
        stats[team + 12] += *(s16 *)(*(u8 **)(actor + 0x31C) + 0x1AA);
    }
    key = 8;
    goal = -1;
    switch (D10C_MATCH->mode) {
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
