// func_150538CC (src/game/game_80B80.c): stage 1: score=none (raw m2c starter, not compiled); first pass spent on func_151E3344. 1027 insns, frame 0xF8, two jump tables: jtbl_80099378_game (17 words, switch on actor state-2 at 0x53F88) and jtbl_800993C0_game (15 words, at 0x5406C); m2c needs the tables supplied (labels inserted into a copy of the .s, see .scratch/D11E/work/f538.s + jt538.s). Next: reuse game_80B80.c struct127/actor views, prototypes from the file (yawFromXZDelta, actorApproachXZVelocity, func_15059C84...), write switches as real C.
/* D11E first-pass starter: raw m2c output (jump tables jtbl_80099378_game 17 entries, jtbl_800993C0_game 15 entries supplied by hand); not yet compiled. */
dk: waiting for shared lock (held by: exclusive make expected [pid 13851424])
? actorApproachXZVelocity(?, void *, ?, ?, s32);    /* extern */
? actorCollideWithActors(void *, u8);               /* extern */
? actorDestroy(void *, ?);                          /* extern */
? actorPlaySound(s32, void *);                      /* extern */
? actorPlayTrackedSound(s32, void *, ?, ?, s32, s32, s32); /* extern */
? actorResolveGroundContact(void *, s32);           /* extern */
? actorTurnMovingAngle(void *, ?);                  /* extern */
void *findActorByUniqueId(?);                       /* extern */
s32 findPlayerInFrontArc(void *, u8, ?, ?);         /* extern */
s32 findProgressEntry(void *);                      /* extern */
? func_10010154(s32, void *, ?, ?, s32);            /* extern */
s32 func_100107F8(void *);                          /* extern */
s32 func_10010894(void *, void *);                  /* extern */
f32 func_150484A0(f32, f32);                        /* extern */
? func_15058898(void *, f32);                       /* extern */
? func_15059C84(void *);                            /* extern */
? func_1505A770(void *);                            /* extern */
s32 func_1505C7D8(void *, u8);                      /* extern */
? func_1506E6FC();                                  /* extern */
? func_15081690(f32, void *, f32, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32, s32); /* extern */
s32 func_15081E78(void *, s32, s32);                /* extern */
? func_15087350(s32, ?, f32);                       /* extern */
void *func_150883B0(s32, s32, f32 *, s32 *);        /* extern */
? func_150D7120(void *, ?, ?);                      /* extern */
? func_150D728C(?, void *, f32 *, ?, s32);          /* extern */
s32 func_15104634(f32, f32, f32, f32 *);            /* extern */
? func_15174690(u8, ?, ?, ?, s32, s32, s32, s32, s32); /* extern */
s32 func_151EF610();                                /* extern */
? pathProgressFreeExtra(void *);                    /* extern */
s32 vec3Normalize(f32 *, f32 *, ?, ?);              /* extern */
u16 yawFromXZDelta(f32, f32, s32 *, ?);             /* extern */
extern u16 D_8008FDBC;
extern f32 D_80099368;
extern f32 D_8009936C;
extern f32 D_80099370;
extern f32 D_80099374;
extern f32 D_800993BC;
extern f32 D_800993FC;
extern f32 D_80099400;
extern f32 D_80099404;
extern s32 D_800CC260;
extern f32 D_800D239C;
extern f32 D_800D23A0;
extern f32 D_800D23A4;
extern ? actors;
extern s32 commandArg;
extern s32 contactSlotMask;
extern u8 currentActorIndex;
extern f32 currentActorX;
extern f32 currentActorY;
extern f32 currentActorZ;
extern s32 frameTicks;
extern s8 matchOver;
extern u8 menuState;
extern u8 multiplayerActive;
extern s32 pathProgressEntries;

void func_150538CC(void *arg0) {
    s8 spF7;
    f32 spEC;
    s32 spE8;
    s32 spE4;
    s32 spE0;
    s32 spDC;
    f32 spD8;
    f32 spD4;
    f32 spD0;
    f32 spCC;
    f32 spC8;
    f32 spC4;
    s32 spC0;
    s32 spBC;
    f32 spB4;
    f32 spA8;
    f32 spA4;
    f32 spA0;
    f32 sp9C;
    f32 sp98;
    void *sp88;
    void *sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    s32 sp60;
    f32 *temp_v1;
    f32 temp_fa1;
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft2;
    f32 temp_ft3;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fa0;
    f32 var_fa1;
    f32 var_ft4;
    f32 var_ft4_2;
    f32 var_ft5;
    f32 var_fv0;
    f32 var_fv1;
    f32 var_fv1_2;
    f32 var_fv1_3;
    s32 *temp_a0_2;
    s32 temp_a0;
    s32 temp_t0;
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t9;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1_2;
    s32 var_a0;
    u16 temp_t2;
    u16 temp_t3;
    u16 temp_v0_6;
    u32 temp_hi;
    u8 temp_t8;
    void *temp_a0_3;
    void *temp_a1;
    void *temp_t1;
    void *temp_t4;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_14;
    void *temp_v0_4;
    void *temp_v1_3;
    void *var_v1;

    spF7 = 0;
    temp_t6 = arg0->unk278;
    spE8 = (s32) temp_t6;
    spE4 = 0;
    spE0 = (s32) arg0->unk284;
    if ((temp_t6 == 2) || (temp_t6 == 0x12)) {
        temp_v0 = arg0->unk282;
        if (temp_v0 != 0) {
            if (frameTicks < (s32) temp_v0) {
                arg0->unk282 = (u16) (temp_v0 - frameTicks);
            } else {
                arg0->unk282 = 0U;
                arg0->unk24 = 1.0f;
            }
        }
    }
    if ((spE8 == 0xD) || (spE8 == 0xE)) {
        temp_v0_2 = findProgressEntry(arg0);
        if (temp_v0_2 != -1) {
            if (spE8 == 0xD) {
                var_ft4 = D_80099368;
                spC0 = 1;
                spC8 = 200.0f;
            } else {
                var_ft4 = 0.0f;
                spC0 = -1;
                spC8 = 30.0f;
            }
            spDC = temp_v0_2;
            spCC = var_ft4;
            func_15087350(temp_v0_2, 0, var_ft4);
            temp_v0_3 = arg0->unk221;
            var_ft4_2 = var_ft4;
            arg0->unk328 = 1;
            if (temp_v0_3 == -1) {
                spCC = var_ft4_2;
                temp_v0_4 = func_150883B0(spDC, spC0, &spC4, &spBC);
                temp_a0 = arg0->unk124;
                var_ft4_2 = spCC;
                var_v1 = temp_v0_4;
                if ((temp_a0 != 0) && ((temp_v0_4 + 0x32C) == ((temp_a0 * 0x32C) + &actors))) {
                    var_v1 = NULL;
                }
            } else {
                var_v1 = (temp_v0_3 * 0x32C) + &actors;
            }
            if ((var_v1 != NULL) && ((temp_t1 = var_v1->unk31C, (temp_t1->unk120 != 0)) || ((s32) var_v1->unk125 > 0))) {
                var_v1 = NULL;
                arg0->unk221 = -1;
            }
            if (var_v1 != NULL) {
                var_fv1 = var_v1->unk14 - arg0->unk14;
                var_ft5 = var_v1->unk18 - arg0->unk18;
                spD0 = var_v1->unk1C - arg0->unk1C;
                var_ft4_2 = (var_fv1 * var_fv1) + (spD0 * spD0);
            } else {
                var_ft5 = spD4;
                spBC = (D_8008FDBC & 0x40) != 0;
                var_fv1 = spD8;
                spC4 = 0.5f;
            }
            if ((s32) arg0->unk81 < 0xA) {
                var_v1 = NULL;
            }
            if ((var_v1 == NULL) || (D_8009936C < var_ft4_2) || (spE8 == 0xE)) {
                var_fv1 = D_800D239C - arg0->unk14;
                var_ft5 = (D_800D23A0 + 100.0f) - arg0->unk18;
                temp_t0 = spDC * 0x84;
                temp_v1 = (f32 *) (pathProgressEntries + temp_t0);
                spD0 = D_800D23A4 - arg0->unk1C;
                temp_fv0 = *temp_v1;
                var_fa0 = var_fv1 * var_fv1;
                *temp_v1 = temp_fv0 + ((spC4 - temp_fv0) * 0.125f);
                temp_t4 = (void *) (pathProgressEntries + temp_t0);
                temp_t4->unk2F = (s8) spBC;
                var_fa1 = spD0 * spD0;
            } else {
                arg0->unk221 = (s8) ((s32) (var_v1 - &actors) / 812);
                var_fa0 = var_fv1 * var_fv1;
                var_fa1 = spD0 * spD0;
            }
            temp_fv0_2 = sqrtf(var_fa0 + (var_ft5 * var_ft5) + var_fa1);
            if (temp_fv0_2 > 1.0f) {
                if (temp_fv0_2 < spC8) {
                    spC8 = temp_fv0_2;
                }
                temp_ft4 = spC8 / temp_fv0_2;
                temp_fv1 = var_fv1 * temp_ft4;
                temp_ft5 = var_ft5 * temp_ft4;
                temp_fa1 = spD0 * temp_ft4;
                spD8 = temp_fv1;
                spD4 = temp_ft5;
                spD0 = temp_fa1;
                var_fv1 = temp_fv1;
                var_ft5 = temp_ft5;
                arg0->unk76 = yawFromXZDelta(-temp_fv1, temp_fa1, &pathProgressEntries, 0);
            }
            arg0->unk14 = (f32) (arg0->unk14 + var_fv1);
            arg0->unk18 = (f32) (arg0->unk18 + var_ft5);
            arg0->unk1C = (f32) (arg0->unk1C + spD0);
            if (func_15104634(arg0->unk14, arg0->unk1C, arg0->unk18 + 50.0f, &spB4) > 0) {
                temp_fv0_3 = spB4 + 50.0f;
                if (arg0->unk18 < temp_fv0_3) {
                    arg0->unk18 = temp_fv0_3;
                }
            }
            arg0->unk89 = 1;
            arg0->unk103 = 1U;
            arg0->unk3C = 0.0f;
        }
        temp_t3 = arg0->unkB2 + 1;
        temp_t2 = temp_t3 & 1;
        arg0->unkB2 = temp_t3;
        arg0->unkB2 = temp_t2;
        if (temp_t2 & 0xFFFF) {
            arg0->unk83 = (u8) (arg0->unk83 + 1);
        }
        if ((matchOver != 0) || (menuState != 0)) {
            arg0->unk83 = 1U;
            spF7 = 1;
        }
        temp_v0_5 = arg0->unk81;
        if ((s32) temp_v0_5 < 0xA) {
            arg0->unk81 = (u8) (temp_v0_5 + 1);
        }
    }
    if ((s32) arg0->unk80 < 0x64) {
        if (arg0->unk102 != 0) {
            arg0->unk82 = 0x28U;
        }
        temp_a0_2 = (arg0->unk126 * 0x32C) + &actors;
        temp_v0_6 = yawFromXZDelta(temp_a0_2->unk14 - arg0->unk14, arg0->unk1C - temp_a0_2->unk1C, temp_a0_2, 0);
        temp_v1_2 = arg0->unk82;
        arg0->unk78 = temp_v0_6;
        if (((((s32) (temp_v0_6 - arg0->unk76) >> 8) + temp_v1_2) & 0xFF) < (temp_v1_2 * 2)) {
            temp_a0_3 = (arg0->unk126 * 0x32C) + &actors;
            temp_fv1_2 = ((temp_a0_3->unk18 + (f32) arg0->unk224) - arg0->unk18) * D_80099370;
            spA4 = temp_fv1_2;
            spA8 = actorDistance3D(temp_a0_3, arg0);
            actorTurnMovingAngle(arg0, 0x300);
            var_fv1_2 = temp_fv1_2;
            if ((arg0->unk102 != 0) && (spA8 < (arg0->unk3C * 16.0f))) {
                var_fv0 = 90.0f;
                if (var_fv1_2 > 90.0f) {
                    goto block_55;
                }
                var_fv0 = -90.0f;
                if (var_fv1_2 < -90.0f) {
block_55:
                    var_fv1_2 = var_fv0;
                }
                temp_fv0_4 = arg0->unk20;
                arg0->unk20 = (f32) (temp_fv0_4 + ((var_fv1_2 - temp_fv0_4) * D_80099374));
            }
        }
    }
    temp_v0_7 = arg0->unk82;
    if ((s32) temp_v0_7 >= 9) {
        arg0->unk82 = (u8) (temp_v0_7 - 1);
    }
    if (arg0->unk103 != 0) {
        func_15059C84(arg0);
    }
    switch (spE8) {                                 /* switch 1 */
    case 2:                                         /* switch 1 */
    case 12:                                        /* switch 1 */
    case 18:                                        /* switch 1 */
        if (arg0->unk3C != 0.0f) {
            arg0->unkB8 = (f32) (arg0->unkB8 + (15.0f * (f32) frameTicks));
            if (func_100107F8(arg0) == 0) {
                func_10010154(((func_151EF610() % 2) + 0x22F) & 0xFFFF, arg0, 0x7530, 0x1F4, 0x3E8);
            }
        }
        break;
    case 3:                                         /* switch 1 */
    case 4:                                         /* switch 1 */
    case 5:                                         /* switch 1 */
    case 6:                                         /* switch 1 */
    case 9:                                         /* switch 1 */
    case 10:                                        /* switch 1 */
    case 11:                                        /* switch 1 */
    case 13:                                        /* switch 1 */
    case 15:                                        /* switch 1 */
    case 17:                                        /* switch 1 */
        sp60 = spE8;
        arg0->unkB8 = (f32) (-func_150484A0(arg0->unk20, arg0->unk3C) * D_800993BC);
        switch (spE8) {                             /* switch 2 */
        case 4:                                     /* switch 2 */
        case 5:                                     /* switch 2 */
        case 9:                                     /* switch 2 */
        case 10:                                    /* switch 2 */
        case 13:                                    /* switch 2 */
            temp_v0_8 = arg0->unkA8;
            if ((s32) temp_v0_8 < 0x1E) {
                arg0->unkA8 = (u8) (temp_v0_8 + frameTicks);
            } else if (func_100107F8(arg0) == 0) {
                func_10010154(((randomU32() % 3U) + 0x2EE) & 0xFFFF, arg0, 0x7530, 0x1F4, 0x3E8);
            }
            break;
        case 3:                                     /* switch 2 */
        case 6:                                     /* switch 2 */
        case 11:                                    /* switch 2 */
        case 17:                                    /* switch 2 */
            if ((findPlayerInFrontArc(arg0, arg0->unk124, 0x200, 0x41700000) != -1) && (arg0->unkA9 == 0)) {
                func_10010154(((randomU32() & 3) + 0x43E) & 0xFFFF, arg0, 0x7530, 0x7D0, 0x834);
                arg0->unkA9 = 1U;
            }
            break;
        }
        break;
    }
    arg0->unk104 = 1;
    if (arg0->unk103 != 0) {
        func_1505A770(arg0);
    }
    currentActorX = arg0->unk14;
    currentActorY = arg0->unk18;
    currentActorZ = arg0->unk1C;
    spEC = arg0->unk18;
    func_15058898(arg0, arg0->unk30);
    actorResolveGroundContact(arg0, arg0->unk180);
    if (spE0 != 0) {
        temp_ft2 = arg0->unk14 - arg0->unk2C;
        sp98 = temp_ft2;
        sp9C = arg0->unk18 - arg0->unk30;
        spA0 = arg0->unk1C - arg0->unk34;
        temp_fv0_5 = sqrtf((spA0 * spA0) + ((sp98 * sp98) + (sp9C * sp9C)));
        if (temp_fv0_5 != 0.0f) {
            var_fv1_3 = 1.0f / temp_fv0_5;
        } else {
            var_fv1_3 = D_800993FC;
        }
        temp_ft1 = temp_ft2 * var_fv1_3;
        temp_ft3 = sp9C * var_fv1_3;
        temp_ft0 = spA0 * var_fv1_3;
        sp98 = temp_ft1;
        sp9C = temp_ft3;
        spA0 = temp_ft0;
        func_15081690(temp_fv0_5, arg0, arg0->unk2C, arg0->unk30, arg0->unk34, temp_ft1, temp_ft3, temp_ft0, arg0->unk31C + 0xB0, temp_fv0_5, 0, 0, 0, -1, 0, 0);
        temp_v0_9 = func_15081E78(arg0, arg0->unk31C + 0xB0, spE8);
        if (temp_v0_9 != 0) {
            spF7 = 1;
            if (temp_v0_9 == 1) {
                temp_v0_10 = arg0->unk124;
                if ((s32) temp_v0_10 > 0) {
                    temp_a1 = (temp_v0_10 * 0x32C) - 0x32C + &actors;
                    temp_v1_3 = temp_a1->unk31C;
                    if ((temp_v1_3 != NULL) && (temp_v1_3->unkAF != 0)) {
                        sp88 = temp_a1;
                        if (func_10010894(temp_a1, temp_a1) == 0) {
                            sp88 = temp_a1;
                            actorPlaySound((randomU32() % 3U) + 0x53B, temp_a1);
                        }
                    }
                }
            }
        }
    } else {
        if ((arg0->unk103 != 0) && ((arg0->unkF4 & 0x18000) || (spEC != arg0->unk18))) {
            temp_fv0_6 = arg0->unk3C;
            if (temp_fv0_6 > 0.0f) {
                spE4 = 1;
                arg0->unk3C = (f32) (temp_fv0_6 * 0.5f);
                if ((spE8 == 0) && (arg0->unk3C > 20.0f) && (arg0->unkF4 & 0x10000)) {
                    temp_hi = randomU32() % 9U;
                    if ((s32) temp_hi < 2) {
                        var_a0 = temp_hi + 0x18;
                    } else {
                        var_a0 = temp_hi + 0x29;
                    }
                    actorPlayTrackedSound(var_a0, arg0, 0x7530, 0, 0x1F4, 0x5DC, 5);
                    func_15174690(currentActorIndex, 0, 0x14, 0, 0x199, 4, 0xAA, 0xFF, 0);
                }
            }
        }
        if (arg0->unkD0 != 0) {
            temp_v0_11 = func_1505C7D8(arg0, currentActorIndex);
            if (temp_v0_11 != 0) {
                D_800CC260 = temp_v0_11;
                arg0->unk89 = 1;
                spE4 |= 8;
                arg0->unk3C = (f32) (arg0->unk3C * D_80099400);
                if (spE8 == 0xF) {
                    temp_v0_12 = findActorByUniqueId(6);
                    if (temp_v0_12 != NULL) {
                        if (temp_v0_12->unk104 != 0) {
                            temp_t7 = arg0->unkF8;
                            arg0->unk83 = 6U;
                            arg0->unkF8 = (s32) (temp_t7 | 0x01000000);
                        }
                        arg0->unk76 = yawFromXZDelta(temp_v0_12->unk14 - arg0->unk14, arg0->unk1C - temp_v0_12->unk1C, NULL);
                        arg0->unk20 = (f32) (arg0->unk20 * D_80099404);
                    }
                } else {
                    temp_t9 = arg0->unk108 & 0x7F;
                    if (temp_t9 < 0x19) {
                        temp_v0_13 = (temp_t9 * 0x32C) + &actors;
                        arg0->unk76 = yawFromXZDelta(arg0->unk2C - temp_v0_13->unk14, temp_v0_13->unk1C - arg0->unk34, NULL);
                    }
                    arg0->unk20 = 35.0f;
                    arg0->unk24 = 6.0f;
                }
            }
        }
        if (spE8 == 0xF) {
            actorApproachXZVelocity(0, arg0, 0x3F800000, 0x3F800000, 0);
            actorCollideWithActors(arg0, currentActorIndex);
            if (((s32) contactSlotMask >> 1) != 0) {
                temp_v0_14 = findActorByUniqueId(6);
                if (contactSlotMask & (1 << ((s32) (temp_v0_14 - &actors) / 812))) {
                    commandArg = 0xFF0100A7;
                    sp74 = temp_v0_14;
                    func_1506E6FC();
                    if (sp74 != NULL) {
                        arg0->unk76 = yawFromXZDelta(arg0->unk14 - sp74->unk14, sp74->unk1C - arg0->unk1C, NULL);
                    }
                    arg0->unk20 = 38.0f;
                    arg0->unk24 = 5.0f;
                    arg0->unk3C = 40.0f;
                }
            }
        }
        if ((arg0->unk103 != 0) && (arg0->unk28 == 0.0f)) {
            spE4 |= 2;
        }
        if (spE4 != 0) {
            if (spE8 == 0x11) {
                arg0->unk1CA = 0U;
            }
            if (multiplayerActive != 0) {
                arg0->unk1CA = 0U;
            }
        }
        arg0->unk40 = (f32) ((f32) (arg0->unk76 + 0x4000) * 0.005493164f);
        if (arg0->unk28 == 0.0f) {
            arg0->unk7F = (u8) (arg0->unk7F + 1);
            if (arg0->unk232 != 0) {
                arg0->unk18 = (f32) arg0->unk30;
                spF7 = 1;
            }
        }
    }
    if ((s32) arg0->unk7F >= 0x1F) {
        spF7 = 1;
    }
    temp_t8 = arg0->unk83 - 1;
    arg0->unk83 = temp_t8;
    if (!(temp_t8 & 0xFF)) {
        spF7 = 1;
    }
    if (arg0->unk1CA == 0) {
        spF7 = 1;
    }
    if (spF7 != 0) {
        switch (spE8) {                             /* switch 3; irregular */
        case 13:                                    /* switch 3 */
            if (spE4 & 8) {
                func_150D7120(arg0 + 0x14, 0xFF, 1);
            } else {
                sp68 = currentActorX - arg0->unk2C;
                sp6C = currentActorY - arg0->unk30;
                sp70 = currentActorZ - arg0->unk34;
                if (vec3Normalize(&sp68, &sp68, 0, 0) != 0) {
                    func_150D728C(0, arg0 + 0x14, &sp68, 0xFF, 1);
                }
            }
            pathProgressFreeExtra(arg0);
            break;
        case 14:                                    /* switch 3 */
            pathProgressFreeExtra(arg0);
            break;
        }
        actorDestroy(arg0, 1);
        return;
    }
    arg0->unk103 = 1U;
}
