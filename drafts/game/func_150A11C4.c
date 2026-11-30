// func_150A11C4 (src/game/game_CDE80.c): stage 1: score=none; D5C3 first pass: m2c with the two jump tables (jtbl_8009F5B0_game 0x68, jtbl_8009F618_game 0x28; script .scratch/D5C3/m2c11c4.py) gives the full structure, decoded in the draft header (u64[3] zone-membership bitsets, two scan loops, 26-way switch); no compilable C yet (budget spent on 2E4C/25D4/1DA0). Key fact found: func_150A25D4's 4th parameter is a u64 (prevbits from D_800D30F0), so a3 is padding.
/* func_150A11C4 first-pass notes (D5C3): m2c starter (needs the jtbl rodata: .scratch/D5C3/m2c11c4.py inserts jtbl labels + .rodata from the ROM) -- not yet compilable C.
 * Decoded: per-actor zone membership with u64[3] bitsets: mask (sp98) = cached scenePointBounds[D_800D30D0[idx]-1].mask if the actor is inside that s16 box (0x1A..0x24), else D_800D30B8; loop 1 (for i, bits>>=1 via func_10026800, bits==0 -> base+=64, next word, continue) ANDs mask with each containing box (min priority 0x18 -> D_800D30D0[idx]=i+1) or clears bit i via *p ^= func_100268A4(1, i-base); mask |= D_800D30A0; prev = idx<16 ? D_800D30F0[idx] : NULL (prev word read then zeroed per 64 zones); loop 2 calls func_150A1DA0(actor, zone, 0) for set bits and switches on zone->flags>>2 (jtbl_8009F5B0_game, 26 entries; case 1 nests jtbl_8009F618_game on zone->mode, 10 entries), then *prev |= 1<<(i-base); func_150A25D4(zone, actor, cameraIndex, prevbits) passes prevbits as a u64 (stack 0x10/0x14). */
void func_150A11C4(struct Game1A0100Actor *arg0) {
    u32 spCC;
    s32 spC8;
    s16 spBE;
    void *spB8;
    ? spB0;
    s32 sp98;
    u32 sp8C;
    s32 sp88;
    u32 sp84;
    s32 sp80;
    s32 sp68;
    s32 sp50;
    ? *var_v1_3;
    ? *var_v1_5;
    f32 temp_ft0;
    s16 temp_s3;
    s16 temp_s5;
    s16 var_t1;
    s16 var_t1_2;
    s32 *var_s6;
    s32 *var_v0;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 temp_ft5;
    s32 temp_lo;
    s32 temp_ret_2;
    s32 temp_ret_4;
    s32 temp_ret_5;
    s32 temp_s0;
    s32 temp_t2;
    s32 temp_t2_2;
    s32 temp_t3;
    s32 temp_t4;
    s32 temp_t4_2;
    s32 temp_t4_3;
    s32 temp_t4_4;
    s32 temp_t4_5;
    s32 temp_t5;
    s32 temp_t5_2;
    s32 temp_t5_3;
    s32 temp_t7_2;
    s32 temp_t8;
    s32 temp_t8_2;
    s32 temp_t9;
    s32 temp_t9_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v1;
    s32 var_v1_6;
    s8 var_a1;
    u16 *temp_a1;
    u16 var_s0;
    u16 var_s0_2;
    u16 var_s2;
    u16 var_s2_2;
    u16 var_s4;
    u32 temp_a0_3;
    u32 temp_t3_2;
    u32 temp_t5_4;
    u32 temp_t6;
    u64 temp_ret;
    u64 temp_ret_3;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_a0_6;
    void *temp_t2_3;
    void *temp_t7;
    void *temp_t8_3;
    void *temp_t9_3;
    void *temp_t9_4;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *var_s5;
    void *var_v0_5;
    void *var_v1_2;
    void *var_v1_4;

    spCC = 0x3E8;
    spC8 = (s32) arg0->unk127;
    temp_t7 = arg0->unk318;
    spB8 = temp_t7;
    if (temp_t7 == NULL) {
        spC8 = 0xFF;
    } else if (D_800D3274 != 0) {
        func_150A104C(spB8, D_800D3270, D_800D3274);
    }
    temp_ft5 = (s32) arg0->unk1C;
    temp_s3 = (s16) (s32) arg0->unk14;
    temp_s5 = (s16) (s32) arg0->unk18;
    var_t1 = (s16) temp_ft5;
    if (arg0->unk127 != 0xFF) {
        spBE = (s16) temp_ft5;
        dialogueClearRequests(arg0->unk127, arg0->unk127);
        var_t1 = spBE;
    }
    spBE = var_t1;
    func_150829D8(arg0);
    var_t1_2 = var_t1;
    arg0->unk120 = -0x2710;
    D_800D3278 = 0;
    temp_lo = (s32) (arg0 - &actors) / 812;
    var_v1 = 0;
    sp50 = temp_lo;
    if (temp_lo < 0x10) {
        temp_a1 = (temp_lo * 2) + &D_800D30D0;
        temp_v0 = *temp_a1;
        if ((s32) temp_v0 > 0) {
            temp_a0 = (void *) ((temp_v0 * 0x28) + scenePointBounds);
            temp_a0_2 = temp_a0 - 0x28;
            if ((temp_a0->unk-E < temp_s3) && (temp_s3 < temp_a0_2->unk1C) && (temp_a0_2->unk1E < temp_s5) && (temp_s5 < temp_a0_2->unk20) && (temp_a0_2->unk22 < var_t1_2)) {
                var_v0 = &sp98;
                if (var_t1_2 < temp_a0_2->unk24) {
                    var_v1_2 = temp_a0_2;
                    do {
                        temp_t2 = var_v1_2->unk0;
                        temp_t3 = var_v1_2->unk4;
                        var_v0 += 2;
                        var_v1_2 += 8;
                        var_v0->unk-8 = temp_t2;
                        var_v0->unk-4 = temp_t3;
                    } while (var_v0 != &spB0);
                    var_v1 = 1;
                }
            }
        }
        *temp_a1 = 0;
    }
    var_s6 = &sp98;
    if (var_v1 == 0) {
        var_v1_3 = &D_800D30B8;
        var_v0_2 = &sp98;
        do {
            temp_t4 = var_v1_3->unk0;
            temp_t5 = var_v1_3->unk4;
            var_v1_3 += 8;
            var_v0_2 += 2;
            var_v0_2->unk-8 = temp_t4;
            var_v0_2->unk-4 = temp_t5;
        } while (var_v1_3 != &D_800D30D0);
    }
    temp_a0_3 = scenePointCount;
    var_s2 = 0;
    var_s4 = 0;
    sp88 = sp98;
    sp8C = sp9C;
    if (temp_a0_3 != 0) {
        do {
            if ((sp88 == 0) && (sp8C == 0) && (temp_t2_2 = var_s6->unk8, temp_t3_2 = var_s6->unkC, var_s4 += 0x40, var_s2 = var_s4, var_s6 += 2, sp88 = temp_t2_2, sp8C = temp_t3_2, ((var_s4 < temp_a0_3) == 0))) {
                var_s0 = var_s2 + 1;
            } else {
                if (sp8C & 1) {
                    temp_a0_4 = (void *) ((var_s2 * 0x28) + scenePointBounds);
                    if ((temp_a0_4->unk1A < temp_s3) && (temp_s3 < temp_a0_4->unk1C) && (temp_a0_4->unk1E < temp_s5) && (temp_s5 < temp_a0_4->unk20) && (temp_a0_4->unk22 < var_t1_2) && (var_v0_3 = &sp98, var_v1_4 = temp_a0_4, ((var_t1_2 < temp_a0_4->unk24) != 0))) {
                        do {
                            temp_t8 = var_v0_3->unk0;
                            temp_t9 = var_v0_3->unk4;
                            var_v0_3 += 2;
                            temp_t4_2 = temp_t8 & var_v1_4->unk0;
                            temp_t5_2 = temp_t9 & var_v1_4->unk4;
                            var_v1_4 += 8;
                            var_v0_3->unk-4 = temp_t5_2;
                            var_v0_3->unk-8 = temp_t4_2;
                        } while (var_v0_3 != &spB0);
                        if ((sp50 < 0x10) && ((u8) temp_a0_4->unk18 < spCC)) {
                            *(&D_800D30D0 + (sp50 * 2)) = var_s2 + 1;
                            spCC = (u32) temp_a0_4->unk18;
                        }
                    } else {
                        spBE = var_t1_2;
                        temp_ret = func_100268A4(0, 1, 0, var_s2 - var_s4);
                        var_s6->unk4 = (s32) (var_s6->unk4 ^ (u32) temp_ret);
                        var_s6->unk0 ^= temp_ret;
                    }
                }
                var_s0 = var_s2 + 1;
                spBE = var_t1_2;
                temp_ret_2 = func_10026800(sp88, sp8C, 0, 1);
                sp88 = temp_ret_2;
                sp8C = (u32) (u64) temp_ret_2;
            }
            var_s2 = var_s0;
        } while (var_s0 < temp_a0_3);
        var_s6 = &sp98;
        var_s4 = 0;
    }
    var_v1_5 = &D_800D30A0;
    var_v0_4 = &sp98;
    do {
        temp_t4_3 = var_v1_5->unk0;
        temp_t5_3 = var_v1_5->unk4;
        var_v1_5 += 8;
        temp_t8_2 = var_v0_4->unk0 | temp_t4_3;
        temp_t9_2 = var_v0_4->unk4 | temp_t5_3;
        var_v0_4 += 2;
        var_v0_4->unk-4 = temp_t9_2;
        var_v0_4->unk-8 = temp_t8_2;
    } while ((u32) var_v1_5 < (u32) &D_800D30B8);
    if (sp50 < 0x10) {
        var_s5 = (sp50 * 0x18) + &D_800D30F0;
        sp80 = var_s5->unk0;
        sp84 = var_s5->unk4;
        var_s5->unk4 = 0U;
        var_s5->unk0 = 0;
    } else {
        var_s5 = NULL;
    }
    var_s2_2 = 0;
    sp88 = sp98;
    sp8C = sp9C;
    if (temp_a0_3 != 0) {
        do {
            if ((sp88 == 0) && (sp8C == 0)) {
                var_s4 += 0x40;
                var_s2_2 = var_s4;
                if (var_s4 >= temp_a0_3) {
                    var_s0_2 = var_s2_2 + 1;
                } else {
                    temp_t4_4 = var_s6->unk8;
                    temp_t5_4 = var_s6->unkC;
                    var_s6 += 2;
                    sp88 = temp_t4_4;
                    sp8C = temp_t5_4;
                    if (var_s5 != NULL) {
                        sp80 = var_s5->unk8;
                        sp84 = var_s5->unkC;
                        var_s5 += 8;
                        var_s5->unk4 = 0;
                        var_s5->unk0 = 0;
                    }
                    goto block_55;
                }
            } else {
block_55:
                if (sp8C & 1) {
                    temp_s0 = var_s2_2 * 0x34;
                    if (func_150A1DA0(arg0, temp_s0 + scenePointTable, 0) == 0) {
                        var_v0_5 = scenePointTable + temp_s0;
                        temp_t6 = (u8) var_v0_5->unk15 >> 2;
                        switch (temp_t6) {          /* switch 1 */
                        case 0:                     /* switch 1 */
                            if ((spB8 != NULL) && (var_v0_5->unk17 != 0xC)) {
                                func_1512D560(spB8, 1, temp_s0 + scenePointTable);
                                spB8->unk700 = var_s2_2;
                            }
                            break;
                        case 1:                     /* switch 1 */
                            temp_t4_5 = var_v0_5->unk17;
                            switch (temp_t4_5) {    /* switch 2 */
                            case 0:                 /* switch 2 */
                                arg0->unkF8 = (s32) (arg0->unkF8 & ~4);
                                break;
                            case 1:                 /* switch 2 */
                                arg0->unkF8 = (s32) (arg0->unkF8 & ~2);
                                break;
                            case 2:                 /* switch 2 */
                                arg0->unk120 = (s16) (var_v0_5->unk8 + var_v0_5->unk2);
                                break;
                            case 3:                 /* switch 2 */
                                arg0->unkF8 = (s32) (arg0->unkF8 | 2);
                                break;
                            case 4:                 /* switch 2 */
                                func_15055C88(arg0);
                                break;
                            case 5:                 /* switch 2 */
                                temp_a0_5 = arg0->unk31C;
                                if ((temp_a0_5->unk95 == 0) && (arg0->unk104 == 0) && (arg0->unk1CA != 0) && (arg0->unk89 == 0) && ((temp_a0_5->unk11A == 0) || (currentLevel == 6)) && (arg0->unk44 > 8.0f)) {
                                    var_a1 = 0;
                                    temp_t7_2 = ((u32) (var_v0_5->unk10 * D_8009F640) - temp_a0_5->unk4C) & 0xFFFF;
                                    var_v1_6 = temp_t7_2;
                                    if (((f32) (var_v0_5->unk8 + var_v0_5->unk2) < (arg0->unk18 + 250.0f)) && (arg0->unk28 == 0.0f)) {
                                        var_v1_6 = (temp_t7_2 - 0x8000) & 0xFFFF;
                                        var_a1 = 1;
                                    }
                                    if ((var_v1_6 >= 0x2001) && (var_v1_6 < 0x6000)) {
                                        temp_a0_5->unk97 = var_a1;
                                        arg0->unk31C->unk96 = 0;
                                        temp_t9_3 = arg0->unk31C;
                                        arg0->unk8A = 0x12;
                                        temp_t9_3->unk95 = (s8) (var_s2_2 + 1);
                                        temp_t2_3 = (void *) (scenePointTable + temp_s0);
                                        if (temp_t2_3->unk18 != 0) {
                                            temp_a0_6 = arg0->unk31C;
                                            temp_a0_6->unk95 = (s8) (temp_a0_6->unk95 | 0x80);
                                        }
                                    }
                                }
                                break;
                            case 6:                 /* switch 2 */
                                arg0->unkF8 = (s32) (arg0->unkF8 | 4);
                                break;
                            case 7:                 /* switch 2 */
                                arg0->unkF4 = (s32) (arg0->unkF4 | 0x100000);
                                break;
                            case 8:                 /* switch 2 */
                                temp_v1 = 1 << sp50;
                                if (var_v0_5->unk18 != 0) {
                                    D_800DF0E1 |= temp_v1;
                                } else {
                                    D_800DF0E0 |= temp_v1;
                                }
                                break;
                            case 9:                 /* switch 2 */
                                arg0->unkF8 = (s32) (arg0->unkF8 | 0x08000000);
                                break;
                            }
                            break;
                        case 2:                     /* switch 1 */
                            func_150A23E4(temp_s0 + scenePointTable);
                            break;
                        case 7:                     /* switch 1 */
                            if (var_v0_5->unk20 == 0) {
                                if (func_1000E46C(var_v0_5->unk17, 0x64, var_v0_5->unk18, 0) != 0) {
                                    temp_v0_2 = (void *) (scenePointTable + temp_s0);
                                    if (func_1000E46C(temp_v0_2->unk17, 0, temp_v0_2->unk1C, 0) != 0) {
                                        temp_t8_3 = (void *) (scenePointTable + temp_s0);
                                        temp_t8_3->unk20 = 1;
                                    }
                                }
                            } else {
                                var_v0_5->unk20 = 1;
                            }
                            break;
                        case 14:                    /* switch 1 */
                            if ((spC8 != 0xFF) && !(sp84 & 1)) {
                                func_1000D96C(var_v0_5->unk17, var_v0_5->unk18, var_v0_5->unk1C & 0xFF);
                                temp_v0_3 = (void *) (scenePointTable + temp_s0);
                                temp_v1_2 = temp_v0_3->unk17;
                                if (temp_v1_2 != 0) {
                                    func_1000E46C(temp_v1_2, 0, temp_v0_3->unk20 & 0xFFFF, 0);
                                }
                            }
                            break;
                        case 25:                    /* switch 1 */
                            if (var_v0_5->unk17 == 0) {
                                D_80041FD8 = (s8) var_v0_5->unk18;
                            }
                            break;
                        case 4:                     /* switch 1 */
                            func_150A24C0(temp_s0 + scenePointTable, spC8);
                            break;
                        case 8:                     /* switch 1 */
                            func_10023720();
                            func_100267A0(func_150A1040(0xB0000054), &sp68);
                            func_10023764();
                            if ((func_150A1040(sp68) == 0x01090C2B) && (D_800C35EA == 0) && (arg0->unk1CA != 0)) {
                                temp_v0_4 = (void *) (scenePointTable + temp_s0);
                                func_15172E7C(arg0, (s32) temp_v0_4->unk17, temp_v0_4->unk18);
                                temp_t9_4 = (void *) (scenePointTable + temp_s0);
                                if (currentLevel != temp_t9_4->unk17) {
                                    temp_ft0 = arg0->unk18;
                                    arg0->unk125 = 0xFFU;
                                    arg0->unk1CC = temp_ft0;
                                }
                            }
                            break;
                        case 11:                    /* switch 1 */
                            dialogueRequest(arg0, temp_s0 + scenePointTable, 1, var_v0_5->unk17, var_v0_5->unk18);
                            break;
                        case 12:                    /* switch 1 */
                            func_150A25D4(temp_s0 + scenePointTable, arg0, spC8, sp80, sp84);
                            break;
                        case 3:                     /* switch 1 */
                            if (var_v0_5->unk17 == 5) {
                                func_151AE06C(arg0, temp_s0 + scenePointTable);
                            }
                            break;
                        case 13:                    /* switch 1 */
                            if ((spC8 != 0xFF) && !(sp84 & 1) && (menuState == 0) && (arg0->unk1CA != 0) && (D_800C35EA == 0)) {
                                if (var_v0_5->unk17 == 0) {
                                    var_v0_5->unk14 = 1;
                                    var_v0_5 = scenePointTable + temp_s0;
                                }
                                func_1501D348(currentLevel, var_v0_5->unk18, 0, 0, 0);
                                temp_v0_5 = (void *) (scenePointTable + temp_s0);
                                temp_v0_5->unk1C = (s32) (temp_v0_5->unk1C + 1);
                            }
                            break;
                        }
                        if (var_s5 != NULL) {
                            temp_ret_3 = func_100268A4(0, 1, 0, var_s2_2 - var_s4);
                            var_s5->unk4 = (s32) (var_s5->unk4 | (u32) temp_ret_3);
                            var_s5->unk0 = (s32) (var_s5->unk0 | temp_ret_3);
                        }
                    }
                }
                var_s0_2 = var_s2_2 + 1;
                temp_ret_4 = func_10026800(sp88, sp8C, 0, 1);
                sp88 = temp_ret_4;
                sp8C = (u32) (u64) temp_ret_4;
                temp_ret_5 = func_10026800(sp80, sp84, 0, 1);
                sp80 = temp_ret_5;
                sp84 = (u32) (u64) temp_ret_5;
            }
            var_s2_2 = var_s0_2;
        } while (var_s0_2 < temp_a0_3);
    }
}
