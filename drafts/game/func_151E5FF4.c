// func_151E5FF4 (src/game/game_20AE20.c): stage 6 (text-identical, reloc-only): full=4 text=2 reloc=2 shape=4; matched with ONE FAKE (D10G): uopt binopwithconst types a stride constant by its index operand and readnxtinst drops a 32-bit int cvt on a bare variable, so (u32)var/0x32CU/sizeof/u32 copy locals all reuse the divisions' coloured s32 812 (multu); the target's shift chain is a u32 812 of its own, reachable only through a cvt of a non-variable: (u32)(victimIndex | 0) (FAKE) gives text-identical; the remaining reloc diff is splat reading D_8008FDBC raw (lui 0x8009/lhu -0x244; D_8008FDBC=0x8008FDBC, ROM bytes equal). Natural u32-expression forms ((u32)(victim[0x124]-1)) colour the expression separately (v0 + move a3,v0).
typedef struct D10GPlayerTally {
    s16 kills;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} D10GPlayerTally;

typedef struct D10GMatchState {
    u8 pad0[0x46];
    s16 score[16];
    D10GPlayerTally tally[4];
} D10GMatchState;

#define D10G_MATCH ((D10GMatchState *)D_8008FDD4)

s32 func_1000F568(s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);
void func_10010630(u16, void *, s32, s32, s32);

void func_151E5FF4(u8 *victim, u8 *killer, s32 cause) {
    u8 *owner;
    s32 killerIndex;
    s32 victimIndex;
    s32 pad1;
    s32 sound;
    s32 delay;
    s32 variant;
    s32 pad2[2];

    owner = victim;
    victimIndex = (victim - actors) / 0x32C;
    if (victimIndex >= playerActorCount) {
        victimIndex = victim[0x124] - 1;
        if (victimIndex >= 0) {
            owner = &actors[(u32)(victimIndex | 0) * 0x32C]; // FAKE: `| 0` keeps the (u32) cast (uopt drops a cast on a bare variable), so 0x32C gets a u32 constant of its own and expands to shifts instead of reusing the divisions' coloured s32 divisor
        }
    }
    if (victimIndex < 0 || victimIndex >= playerActorCount || victimIndex >= playerActorCount) {
        return;
    }
    killerIndex = (killer - actors) / 0x32C;
    D_800E0BB8[killerIndex] = victimIndex | 0x80;
    if (victimIndex < humanPlayerCount) {
        if (D_800E0C00[victimIndex] != D_800E0C00[killerIndex]) {
            D10G_MATCH->tally[victimIndex].kills++;
            if (cause == 0x2E) {
                D10G_MATCH->tally[victimIndex].unk4++;
            }
        }
        if (killer[0x1CA] <= 0 && D_800E0C00[victimIndex] == D_800E0C00[killerIndex] && cause != 0x2D) {
            D10G_MATCH->tally[victimIndex].unkA++;
        }
    }
    if (killer[0x1CA] <= 0) {
        if (D10G_MATCH->score[victimIndex] < 9999 && D_800E0C00[victimIndex] != D_800E0C00[killerIndex]) {
            D10G_MATCH->score[victimIndex]++;
            if ((u16)D_8008FDBC & 0x200) {
                func_15085710(D_800E0C00[victimIndex] != 0, 10, 1);
            }
        }
    }
    if (killerIndex < humanPlayerCount) {
        D10G_MATCH->tally[killerIndex].unk8++;
    }
    if (owner != killer && *(u8 **)(killer + 0x31C) != NULL && owner[0x1CA] != 0) {
        sound = 0;
        delay = 0;
        (*(u8 **)(owner + 0x31C))[0xAF] = 0;
        variant = 0;
        if (cause == 0x33) {
            if ((*(u8 **)(killer + 0x31C))[0x78] == 0x21 || (*(u8 **)(killer + 0x31C))[0x78] == 0x22) {
                func_10010630(0x510, killer, 0x61A8, 0x12C, 0x190);
            }
        } else if (owner[4] == 0x75 && killer[0x1CA] <= 0) {
            if (killer[4] == owner[4]) {
                if (killerIndex < humanPlayerCount && D10G_MATCH->tally[killerIndex].unkA >= 4) {
                    sound = 0x665;
                    variant = 4;
                }
            } else if (cause == 0x34) {
                if ((randomU32() & 3) == 3) {
                    sound = 0x52A;
                }
            } else {
                sound = 0x4D1;
                variant = 3;
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x6D60, 0x320, 0xBB8, 0);
            }
        } else if (owner[4] == 0x80) {
            s32 kind = -1;

            if (victim != owner && *(s32 *)victim == 4) {
                kind = *(u16 *)(victim + 0x278);
            }
            if (killer[4] == owner[4]) {
                if (killerIndex < humanPlayerCount && D10G_MATCH->tally[killerIndex].unkA >= 4) {
                    variant = 8;
                    sound = 0x65A;
                }
            } else if (kind == 2) {
                if (killer[0x1CA] <= 0 || (randomU32() & 7) == 0) {
                    variant = 3;
                    sound = 0x571;
                }
            } else if ((*(u8 **)(killer + 0x31C))[0x1AC] != 0) {
                if (cause != 0x21) {
                    if (killer[0x1CA] <= 0 || (randomU32() & 3) == 3) {
                        variant = 4;
                        sound = 0x582;
                        delay = 0x1E;
                    }
                }
            } else if (cause == 0x2E) {
                delay = 0x1E;
                if ((*(u8 **)(owner + 0x31C))[0x78] == 0x23 && (randomU32() & 3) == 0) {
                    sound = 0x587;
                } else {
                    sound = 0x579;
                    variant = 3;
                }
            } else if (cause == 0x2F) {
                if (randomU32() & 1) {
                    sound = 0x588;
                    delay = 0x1E;
                }
            } else if (cause == 0x2C) {
                sound = 0x56D;
                variant = 7;
                delay = 0x3C;
            } else if (cause == 0x21 || cause == 0x20 || cause == 0x31) {
                if (killer[0x1CA] <= 0 || (randomU32() & 7) == 3) {
                    sound = 0x571;
                    variant = 3;
                    delay = 0x1E;
                }
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x7D00, 0x258, 0x7D0, delay);
            }
        } else if (owner[4] == 0x3B) {
            s32 kind = -1;

            if (victim != owner && *(s32 *)victim == 4) {
                kind = *(u16 *)(victim + 0x278);
            }
            if (kind == 2) {
                if (killer[0x1CA] <= 0 || (randomU32() & 7) == 7) {
                    sound = 0x538;
                    variant = 3;
                }
            } else if (cause == 0x2E) {
                sound = 0x52F;
                variant = 3;
                delay = 0x1E;
            } else if (cause == 0x2C || cause == 0x2F) {
                sound = 0x540;
                variant = 2;
                delay = 0x3C;
            } else if (cause == 0x25 || cause == 0x26) {
                if (victimIndex & 1) {
                    if (killer[0x1CA] >= 2) {
                        sound = 0x55F - killer[0x1CA];
                        delay = 0x1E;
                    }
                } else {
                    sound = 0x565 - killer[0x1CA];
                    delay = 0x1E;
                }
            } else if (cause == 0x21) {
                if ((randomU32() & 3) == 3) {
                    sound = 0x52C;
                    delay = 0x1E;
                }
            } else if (cause == 0x20) {
                s32 roll = randomU32() & 0xF;

                if (roll != 0) {
                    roll++;
                }
                if (roll < 4) {
                    sound = roll + 0x52B;
                    delay = 0x1E;
                }
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x7D00, 0x258, 0x7D0, delay);
            }
        } else if (owner[4] == 0x88 && killer[0x1CA] <= 0) {
            if (cause == 0x34) {
                if ((randomU32() & 3) == 3) {
                    sound = 0x52A;
                }
            } else if (cause == 0x21) {
                sound = 0x41A;
            } else {
                sound = 0x415;
                delay = 0x1E;
                variant = 5;
            }
            if (sound != 0) {
                if (variant != 0) {
                    sound = func_1000F568(sound, variant);
                }
                func_10010558(sound, owner, 0x6D60, 0x320, 0xBB8, delay);
            }
        }
    }
}
