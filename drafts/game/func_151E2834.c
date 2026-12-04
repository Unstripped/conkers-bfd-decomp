// func_151E2834 (src/game/game_20AE20.c): stage 3: full=297 text=330 reloc=7 shape=21 (D9AT lever pass, base 3c7aae32; needs the file-level levers in the comment: D_80087270 s8[], D_8008FDBC u16, moved declarations; frame 0x50 only with the tagged dead 'if (level) {}' FAKE). Derived rule: most of the ~230 register renames are ONE extra ugen ring temp - the target reuses the shift loop's 'la D_800E0C00' temp (t6) for the LFTR end bound (addu a2,t0,t6); this C emits a second la (t.G la $15), so every later ring temp is one off (the ring before the loop matches). The uopt ucode of both address uses is identical either way, so ugen register state decides (mini repro .scratch/D9AT/mini m4/m5: identical ucode reuses or not depending on preceding statements). Target loop allocation: C00 dest IV v0, n/slot a3, C00 base v1, source IV a0; here 'from' (adjsave 30, one block) colours v0 first and pushes the IV to v1. Tried: source index i/level/next/used and dest from/next/used grid (i or level gives IV v0 but shifts n/bound/base, no la reuse; level also puts level in s0, frame 0x58), pre-loop from + from++ (all four accesses become pointers), boolean ternary for D_8008FDC8 (adds branches). No natural replacement for the FAKE found: the function has no local if-without-else assignment that a self-assigning ternary could carry (the node source that removed func_1515C6F4's FAKE).
/* func_151E2834 (D9AP first pass). File-level changes in the copy this draft needs:
 * D_80087270 declared `extern s8 D_80087270[];` (src majority; other users respelled D_80087270[0]/[slot]),
 * D_8008FDBC declared u16 (src majority; lhu at 0x2AB0), and the existing declarations of
 * D_8008FDC0, playerControllerChannel, D_8008FDC8, func_100226F0, Game20F9A0SpawnConfig and
 * previewActorConfigs moved above this function. */
extern u16 D_8008FDC0;
extern u8 playerControllerChannel[4];
extern s8 D_8008FDC8;
typedef struct Game20F9A0SpawnConfig {
    f32 scale;
    s8 yOffset;
    u8 model, appearance, pad7;
} Game20F9A0SpawnConfig;

void func_100226F0(void *, u32);
extern Game20F9A0SpawnConfig previewActorConfigs[];
/* D9AT lever pass (base 3c7aae32): the levers above reproduce D9AP's score (full=297). Derived:
 * (1) Most of the ~230 register renames are ONE extra ugen ring temp: the target reuses the shift loop's
 * `la D_800E0C00` temp (t6) for the LFTR end bound (`addu a2,t0,t6`); this C emits a second `la` (ugen t.G
 * `la $15, D_800E0C00`), so every later ring temp is one register off (the ring before the loop matches).
 * The uopt ucode of the two address uses is the same either way (`lda;lod;ixa` / `lod t0;lda;add`): ugen's
 * reuse depends on its own state (.scratch/D9AT/mini m4/m5: identical ucode reuses or not with the preceding
 * statements). (2) Target allocation in the loop: C00 dest IV v0, n/slot a3, C00 base v1, source IV a0; here
 * `from` (adjsave 30, one block) colours v0 first and pushes the IV to v1. Source index `i` or `level`
 * (shared with later code) gives the IV v0 but shifts n/bound/base and still no la reuse; `level` also
 * moves level to s0 (frame 0x58, diff 255). A pre-loop `from` with `from++` strength-reduces all four
 * accesses (no index IV). */
typedef struct D9ATModeEntry {
    s16 field0;
    s16 level;
    s8 rules;
    s8 field5;
    s8 pad6[2];
    s8 field8;
    s8 pad9;
} D9ATModeEntry;
extern u8 gamePaused;
extern s8 D_8008FD9C;
extern s32 D_8008FD78;
extern s8 D_8008FD7C;
extern s8 D_8008FD88;
extern s8 D_80087264;
extern s8 D_80087268;
extern s8 D_800D2130;
extern s16 D_800D2132;
extern s8 D_8008FF37[];
extern s16 D_800AB77C[];
extern s16 D_800AB790[];

void func_151E2834(void) {
    s32 i;
    s32 from;
    s32 next;
    s32 level;
    s32 rowMask;
    s32 mask;
    s32 slot;
    D9ATModeEntry *entry;
    s32 used;
    s8 value;

    entry = &((D9ATModeEntry *)modeMenuEntries)[*(s8 *)(D_8008FDD4 + 0x42)];
    if (modeOptions[3] < 3) {
        modeOptions[3] = 0;
    }
    if (D_8008FD9C != 0 && D_8008FD70 != 0) {
        for (slot = D_8008FD70; slot < 16 - D_8008FD70; slot++) {
            from = slot + D_8008FD70;
            D_8008FE44[slot] = D_8008FE44[from];
            D_800E0C00[slot] = D_800E0C00[from];
        }
    }
    D_8008FD9C = 0;
    D_8008FD70 = 0;
    func_15017790();
    D_800BE3E4 = 0;
    func_100226F0(D_8008FDD4 + 0x66, 0x30);
    func_100226F0(D_8008FDD4 + 0x46, 0x20);
    func_100226F0(D_800E0AD0, 0x20);
    pauseRequested = 0;
    gamePaused = 0;
    menuState = 0;
    activeSaveSlot = -1;
    playerControllerChannel[1] = 0xFF;
    playerControllerChannel[2] = 0xFF;
    playerControllerChannel[3] = 0xFF;
    level = entry->level;
    D_8008FDC8 = entry->field5 < 0;
    rowMask = modeOptionRowMasks[entry->rules];
    D_8008FDC0 = D_800AB77C[entry->rules];
    D_8008FDBC = D_800AB790[entry->rules] | 1;
    if (rowMask & 0x80000) {
        D_800D23A8 = modeOptions[0x13];
    } else {
        D_800D23A8 = 0;
    }
    if (rowMask & 8) {
        D_8008FD78 = modeOptions[3] * 3600;
    } else {
        D_8008FD78 = 0;
    }
    if (rowMask & 0x10000) {
        D_800E0BD0 = modeOptions[0x10];
    } else {
        D_800E0BD0 = 2;
    }
    if ((rowMask & 4) && D_8008FD78 == 0) {
        D_8008FDC0 |= 2;
        D_8008FDBC &= 0xFFFE;
    }
    if (D_8008FDC0 & 0x80) {
        D_8008FDC0 |= 0x1000;
    }
    if ((rowMask & 0x20000) && modeOptions[0x11] != 0) {
        D_8008FDC0 |= 0x20;
    }
    if ((D_8008FDC0 & 0x100) && D_8008FD78 != 0) {
        D_8008FDC0 &= 0xFEFF;
        D_8008FDC0 |= 0x200;
    }
    D_80087260 = modeOptions[2];
    D_800D2130 = 3;
    D_80087264 = 0;
    D_800D2132 = 0;
    D_80087268 = modeOptions[4];
    if (modeOptions[3] >= 3) {
        D_80087260 = 99;
    }
    if (entry->field8 == 8) {
        i = 0;
        do {
            D_80087270[i] = 8;
            i++;
        } while (i < 16);
        D_8008FD70 = func_151E24F0(NULL);
    }
    mask = 1;
    D_8008FD88 = 1;
    if (D_8008FE44[1] != -1) {
        mask |= 2;
        playerControllerChannel[1] = D_8008FE44[1];
        D_8008FD88++;
    }
    if (D_8008FE44[2] != -1) {
        mask |= 4;
        D_8008FD88++;
        playerControllerChannel[2] = D_8008FE44[2];
    }
    if (D_8008FE44[3] != -1) {
        mask |= 8;
        playerControllerChannel[3] = D_8008FE44[3];
        D_8008FD88++;
    }
    for (i = 4; i < 16; i++) {
        if (D_8008FE44[i] != -1) {
            mask |= 1 << i;
            D_8008FD88++;
        }
    }
    if (entry->field8 != 8) {
        if (choicePickEnabled) {
            for (i = 0; D_8008FE44[i] >= 0 && i < 4; i++) {
                D_80087270[i] = previewActorConfigs[D_800E0B90[i]].appearance;
            }
            next = i;
        } else {
            next = 0;
        }
        for (i = next; i < 16; i++) {
            D_80087270[i] = entry->field8;
            if (*(s8 *)(D_8008FDD4 + 0x42) == 7) {
                if (D_8008FE44[i] < -1) {
                    D_80087270[i] = 11;
                }
            } else if (*(s8 *)(D_8008FDD4 + 0x42) == 2) {
                if (D_800E0C00[i] == 0) {
                    D_80087270[i] = 11;
                }
            } else if (*(s8 *)(D_8008FDD4 + 0x42) == 8) {
                if (D_800E0C00[i] != 0) {
                    D_80087270[i] = 3;
                } else {
                    D_80087270[i] = (randomU32() & 0xF) + 17;
                }
            } else if (D_800E0C00[i] != 0 && entry->field8 == 4) {
                D_80087270[i] = 3;
            } else if (D_8008FE44[i] < -1 && entry->field8 == 11) {
                D_80087270[i] = (i & 3) + 12;
            }
        }
    }
    D_800E0B99 = 2;
    playerActorCount = D_8008FD88;
    humanPlayerCount = 0;
    D_800E0AA8 = 0;
    for (i = 0; i < D_8008FD88; i++) {
        if (D_8008FE44[i] >= 0) {
            humanPlayerCount++;
            D_800E0AA8 |= 1 << D_800E0C00[i];
        }
    }
    D_8008FD94 = humanPlayerCount;
    D_800BE618 = playerActorCount;
    func_100226F0(D_800E0BB8, 0x10);
    D_800E0AAA = -1;
    D_800E0AA9 = 4;
    for (i = 0; i < 16; i++) {
        D_800E0AB0[i] = -1;
        D_800E0AC0[i] = 0;
    }
    used = 0;
    if (D_8008FDC8 != 0) {
        D_800E0AA9 = playerActorCount;
        next = 0;
        for (i = 0; i < D_8008FD88; i++) {
            value = D_8008FE44[i];
            if (value >= 0) {
                D_800E0C00[i] = value;
                used |= 1 << D_800E0C00[i];
            } else {
                while (used & (1 << next)) {
                    next++;
                }
                D_800E0C00[i] = next;
                used |= 1 << next;
                next++;
            }
        }
    }
    bestLapTimes[0] = -1;
    bestLapTimes[1] = -1;
    raceTotalTimes[0] = -1;
    raceTotalTimes[1] = -1;
    cachedScores[0] = 0;
    cachedScores[1] = 0;
    func_151E7EF8();
    if (level) { // FAKE: adds uopt CFG nodes (first-use s0 cost) so the -1 constant web splits instead of taking s0
    }
    matchOver = 0;
    D_800D2E40 = 0;
    D_8008FD7C = D_80087270[0];
    func_1501C730(6, level, 0, D_8008FF37[D_8008FD88], mask);
}
