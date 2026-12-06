// func_15123A54 (src/game/camera/camera_camera.c): stage 3: full=285 text=283 reloc=0 shape=104; D11G first pass = the file's CONKER_DEFERRED_CANDIDATE C unwrapped (836 vs 839 insns, frame 0x130 vs 0x118; opcode diff only 37 lines). Derived target frame (top down): heading -4, savedDistance -8, direction[3] -20, s16 triangle[9] -40, hitZ/hitY/hitX/hitDistance -44..-56, one register-only word -60, s16 otherTriangle[9] -80, offsetZ -84, one word -88, offsetX -92, edgeA/edgeB/normal -104/-116/-128, otherZ/otherY/otherX/otherDistance -132..-144, one word -148, vertexA/B/C -160/-172/-184, then 4 uopt temp words: so the m2c temp_* locals must go (only 3 named register-only locals: oldDistance, the clamped distance, one more). Remaining text diffs: the target keeps 1.0f * 7E0 * ticks unfolded (lui 0x3f80; mul.s) where the literal 1.0f folds (the 1.0 must come through a non-literal spelling); 8E4 counter: ternary into the u8 field (stores in both arms), input&4 and the counter share v1; springApproachAngle args camera+0x37C (a0) and +0x8E0 (a2) hoisted as coloured addresses, not 2.0f in a3; offsetX/offsetZ products want the call result first; several bc1f/beqz to the 7F4 test keep nop slots (target L1838 not copyable: check .loc/scope there). An untested full rewrite (no temps, named locals at the target slots) is in the D11G task log
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void vec3Unit(void *, void *);
void springApproachAngle(void *, f32, void *, f32, f32, f32);
void func_150AD8B0(f32 *, f32 *, f32 *);
f32 func_150AD900(f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
extern u8 D_800C3671;
extern f32 D_800895B0;
extern f32 D_800A34DC;
extern f32 D_800A34E0;
extern f32 D_800A34E4;
extern f32 D_800A34E8;
extern f32 D_800A34EC;
extern f32 D_800A34F0;
extern f32 D_800A34F4;
extern f32 D_800A34F8;
extern u8 multiplayerActive;
extern u8 slowMotionDivisor;
extern f32 D_800DC000;

void func_15123A54(u8 *arg0) {
    f32 sp114;
    f32 sp110;
    f32 direction[3];
    s16 triangle[9];
    f32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    s16 other_triangle[9];
    f32 spC4;
    f32 spBC;
    f32 edge_a[3];
    f32 edge_b[3];
    f32 normal[3];
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 vertex_a[3];
    f32 vertex_b[3];
    f32 vertex_c[3];
    f32 old_distance;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 temp_v0;
    s32 temp_v1;
    u16 *temp_v0_4;
    u8 temp_t6;

    temp_fv1 = (*(f32 *)((u8 *)(arg0) + 0x374));
    sp110 = temp_fv1;
    (*(u8 *)((u8 *)(arg0) + 0x600)) = 0U;
    (*(f32 *)((u8 *)(arg0) + 0x604)) = temp_fv1;
    if (D_800C3671 == 0) {
        temp_fv0 = (*(f32 *)((u8 *)(arg0) + 0x6F8));
        if (temp_fv0 != 0.0f) {
            if (temp_fv0 < temp_fv1) {
                (*(f32 *)((u8 *)(arg0) + 0x374)) = temp_fv0;
            } else {
                (*(f32 *)((u8 *)(arg0) + 0x374)) = temp_fv1;
            }
        }
        if ((*(u8 *)((u8 *)(arg0) + 0x23C)) == 0) {
            if (((*(s32 *)((u8 *)(arg0) + 0x5F0)) & 0x10) && (*(*(u16 **)((u8 *)(arg0) + 0x36C)) & 0x10)) {
                (*(f32 *)((u8 *)(arg0) + 0x374)) = 130.0f;
            }
            if (((*(s16 *)((u8 *)(arg0) + 0x73C)) == 0) && ((*(s32 *)((u8 *)(arg0) + 0x5F0)) & 0x40)) {
                (*(f32 *)((u8 *)(arg0) + 0x374)) = 420.0f;
            }
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) & 0x403) {
                if ((*(u16 *)((u8 *)(arg0) + 0x36A)) & 4) {
                    (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 1U;
                    (*(s32 *)((u8 *)(arg0) + 0x8E8)) = 0xB4;
                    (*(f32 *)((u8 *)(arg0) + 0x8E0)) = 0.0f;
                } else {
                    temp_v1 = *(*(u16 **)((u8 *)(arg0) + 0x36C)) & 4;
                    if ((temp_v1 != 0) || ((*(u8 *)((u8 *)(arg0) + 0x8E4)) != 0)) {
                        temp_v0 = (*(u8 *)((u8 *)(arg0) + 0x8E4));
                        if ((temp_v0 != 0) && (temp_v1 != 0)) {
                            temp_t6 = temp_v0 + unscaledFrameTicks;
                            temp_v1 = temp_t6 & 0xFF;
                            (*(u8 *)((u8 *)(arg0) + 0x8E4)) = temp_t6;
                            if (temp_v1 >= 0x10) {
                                (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 0xFU;
                                temp_v0 = (*(u8 *)((u8 *)(arg0) + 0x8E4));
                            } else {
                                (*(u8 *)((u8 *)(arg0) + 0x8E4)) = (u8) temp_v1;
                                temp_v0 = (*(u8 *)((u8 *)(arg0) + 0x8E4));
                            }
                        }
                        if (temp_v0 == 0xF) {
                            (*(u8 *)((u8 *)(arg0) + 0x8EC)) = 1U;
                            (*(s32 *)((u8 *)(arg0) + 0x7B8)) = 0x14;
                            (*(f32 *)((u8 *)(arg0) + 0x374)) = 300.0f;
                            (*(f32 *)((u8 *)(arg0) + 0x348)) = 150.0f;
                            springApproachAngle(arg0 + 0x37C, (*(f32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x40)) - 180.0f, arg0 + 0x8E0, 1.5f, 2.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                            if (!(*(*(u16 **)((u8 *)(arg0) + 0x36C)) & 4)) {
                                (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 0U;
                            }
                        } else {
                            springApproachAngle(arg0 + 0x37C, (*(f32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x40)) - 180.0f, arg0 + 0x8E0, 2.0f, 4.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                        }
                        (*(f32 *)((u8 *)(arg0) + 0x39C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x37C)) * D_800A34DC);
                        if (((s32) (*(u8 *)((u8 *)(arg0) + 0x8E4)) < 0xF) && !(*(*(u16 **)((u8 *)(arg0) + 0x36C)) & 4)) {
                            if ((*(s16 *)((u8 *)(arg0) + 0x298)) == 0) {
                                (*(s32 *)((u8 *)(arg0) + 0x8E8)) -= unscaledFrameTicks;
                                if ((*(s32 *)((u8 *)(arg0) + 0x8E8)) <= 0) {
                                    (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 0U;
                                } else if (fabsf((*(f32 *)((u8 *)(arg0) + 0x37C)) - ((*(f32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x40)) - 180.0f)) <= 2.0f) {
                                    (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 0U;
                                }
                            } else {
                                (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 0U;
                            }
                        }
                    } else if ((*(u8 *)((u8 *)(arg0) + 0x8EC)) != 0) {
                        func_15124B18(arg0);
                        (*(u8 *)((u8 *)(arg0) + 0x8EC)) = 0U;
                        (*(u8 *)((u8 *)(arg0) + 0x8E4)) = 0U;
                    }
                }
            }
        } else {
            (*(f32 *)((u8 *)(arg0) + 0x39C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x37C)) * D_800A34E0);
        }
        sp114 = (*(f32 *)((u8 *)(arg0) + 0x39C));
        if (slowMotionDivisor != 0) {
            (*(f32 *)((u8 *)(arg0) + 0x37C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x37C)) + (1.0f * (*(f32 *)((u8 *)(arg0) + 0x7E0)) * (f32) unscaledFrameTicks));
            temp_fv0 = (*(f32 *)((u8 *)(arg0) + 0x37C)) * D_800A34E4;
            (*(f32 *)((u8 *)(arg0) + 0x39C)) = temp_fv0;
            sp114 = temp_fv0;
        } else if (randomU32() & 1) {
            (*(f32 *)((u8 *)(arg0) + 0x7E0)) = -1.0f;
        } else {
            (*(f32 *)((u8 *)(arg0) + 0x7E0)) = 1.0f;
        }
        if (((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D4))) + 0x95)) != 0) && ((*(s32 *)((u8 *)(arg0) + 0x5F0)) & 0x40)) {
            sp114 = (*(f32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x40)) + 180.0f;
            springApproachAngle(arg0 + 0x37C, sp114, arg0 + 0x844, 2.0f, 4.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
            temp_fv0 = (*(f32 *)((u8 *)(arg0) + 0x37C)) * D_800A34E8;
            (*(f32 *)((u8 *)(arg0) + 0x39C)) = temp_fv0;
            sp114 = temp_fv0;
            (*(f32 *)((u8 *)(arg0) + 0x374)) = (f32) D_800A34EC;
        }
        if ((*(s32 *)((u8 *)(arg0) + 0x2C)) != 0x2000) {
            temp_fa0 = (*(f32 *)((u8 *)(arg0) + 0x2F8)) - (*(f32 *)((u8 *)(arg0) + 0x2BC));
            temp_fv1 = (*(f32 *)((u8 *)(arg0) + 0x300)) - (*(f32 *)((u8 *)(arg0) + 0x2C4));
            (*(f32 *)((u8 *)(arg0) + 0x370)) = sqrtf((temp_fa0 * temp_fa0) + (temp_fv1 * temp_fv1));
            if (((*(s16 *)((u8 *)(arg0) + 0x73C)) != 0) || ((*(u8 *)((u8 *)(arg0) + 0x23C)) != 0) || ((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x102)) != 0) || ((temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x84)), ((temp_v0 & 0x1000) == 0)) && ((*(u8 *)((u8 *)(arg0) + 0x92C)) == 0) && !(temp_v0 & 0x40000) && !((*(s32 *)((u8 *)(arg0) + 0x5F0)) & 0x80))) {
                direction[0] = func_15047D60((*(f32 *)((u8 *)(arg0) + 0x39C)));
                direction[1] = 0.0f;
                temp_fv0 = func_15047C00((*(f32 *)((u8 *)(arg0) + 0x39C)));
                direction[2] = temp_fv0;
                if ((func_150AC9C0((*(f32 *)((u8 *)(arg0) + 0x2A4)), (*(f32 *)((u8 *)(arg0) + 0x2A8)) + 140.0f, (*(f32 *)((u8 *)(arg0) + 0x2AC)), direction[0], direction[1], temp_fv0, 0, triangle, &spE4, &spE8, &spEC, &spE0, 0, 0, (*(f32 *)((u8 *)(arg0) + 0x374)) + 30.0f) != 0) && (spE0 < (*(f32 *)((u8 *)(arg0) + 0x374)))) {
                    spBC = func_15047D60((*(f32 *)((u8 *)(arg0) + 0x39C)) + D_800A34F0) * (*(f32 *)((u8 *)(arg0) + 0x374));
                    spC4 = func_15047C00((*(f32 *)((u8 *)(arg0) + 0x39C)) + D_800A34F4) * (*(f32 *)((u8 *)(arg0) + 0x374));
                    vertex_a[0] = (f32) triangle[0];
                    vertex_a[1] = (f32) triangle[1];
                    vertex_a[2] = (f32) triangle[2];
                    vertex_b[0] = (f32) triangle[3];
                    vertex_b[1] = (f32) triangle[4];
                    vertex_b[2] = (f32) triangle[5];
                    vertex_c[0] = (f32) triangle[6];
                    vertex_c[1] = (f32) triangle[7];
                    vertex_c[2] = (f32) triangle[8];
                    vec3Delta(vertex_a, vertex_b, edge_a);
                    vec3Delta(vertex_a, vertex_c, edge_b);
                    func_150AD8B0(edge_b, edge_a, normal);
                    vec3Unit(normal, normal);
                    if ((D_800A34F8 < func_150AD900(direction, normal)) && (func_150AC9C0((*(f32 *)((u8 *)(arg0) + 0x2A4)) - spBC, (*(f32 *)((u8 *)(arg0) + 0x2A8)) + 140.0f, (*(f32 *)((u8 *)(arg0) + 0x2AC)) - spC4, spBC, 0.0f, spC4, 0, other_triangle, &sp8C, &sp90, &sp94, &sp88, 0, 0, (*(f32 *)((u8 *)(arg0) + 0x374)) + 30.0f) != 0) && ((temp_fv1 = sp8C - spE4, temp_fa0 = sp94 - spEC, (sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) < 1.0f)) || ((*(s32 *)((u8 *)(arg0) + 0x5F0)) & 0x10) || (temp_v0 = (*(u8 *)((u8 *)(arg0) + 0x23E)), (temp_v0 == 0xC)) || (temp_v0 == 9) || (temp_v0 == 0x38) || (temp_v0 == 0x39) || (temp_v0 == 0x37) || (temp_v0 == 0x3B) || (temp_v0 == 0x12) || (temp_v0 == 0x15) || (temp_v0 == 0x26) || (temp_v0 == 0x3A) || ((*(u8 *)((u8 *)(arg0) + 0x23C)) != 0))) {
                        old_distance = (*(f32 *)((u8 *)(arg0) + 0x374));
                        if ((*(s16 *)((u8 *)(arg0) + 0x73C)) != 0) {
                            temp_fv0 = spE0 - 16.0f;
                        } else {
                            temp_fv0 = spE0 - 12.0f;
                        }
                        if (temp_fv0 < 50.0f) {
                            spE0 = 50.0f;
                        } else {
                            spE0 = temp_fv0;
                        }
                        temp_fv1 = (*(f32 *)((u8 *)(arg0) + 0x374));
                        if (spE0 < temp_fv1) {
                            (*(f32 *)((u8 *)(arg0) + 0x374)) = spE0;
                        } else {
                            (*(f32 *)((u8 *)(arg0) + 0x374)) = temp_fv1;
                        }
                        if ((*(u8 *)((u8 *)(arg0) + 0x23E)) == 3) {
                            (*(f32 *)((u8 *)(arg0) + 0x348)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x348)) * ((*(f32 *)((u8 *)(arg0) + 0x374)) / old_distance));
                            if ((*(s32 *)((u8 *)(arg0) + 0x5F0)) & 0x10) {
                                temp_fv0 = (*(f32 *)((u8 *)(arg0) + 0x348));
                                temp_fv1 = (*(f32 *)((u8 *)(arg0) + 0x2C0)) - (*(f32 *)((u8 *)(arg0) + 0x354));
                                if (temp_fv0 < temp_fv1) {
                                    (*(f32 *)((u8 *)(arg0) + 0x348)) = temp_fv1;
                                } else {
                                    (*(f32 *)((u8 *)(arg0) + 0x348)) = temp_fv0;
                                }
                            }
                        }
                        (*(u8 *)((u8 *)(arg0) + 0x600)) = 1U;
                        (*(f32 *)((u8 *)(arg0) + 0x604)) = spE0;
                    }
                }
            }
            if ((*(u16 *)((u8 *)(arg0) + 0x7F4)) != 0) {
                (*(f32 *)((u8 *)(arg0) + 0x374)) = (f32) D_800DC000;
            }
            if ((*(u8 *)((u8 *)(arg0) + 0x23C)) != 0) {
                (*(f32 *)((u8 *)(arg0) + 0x370)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x374));
                (*(f32 *)((u8 *)(arg0) + 0x258)) = 0.0f;
                if ((*(s32 *)((u8 *)(arg0) + 0x84)) & 0x200000) {
                    if ((*(s32 *)((u8 *)(arg0) + 0x2C)) & 0x40) {
                        (*(f32 *)((u8 *)(arg0) + 0x974)) = 1.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x964)) = 1.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x978)) = 2.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x968)) = 2.0f;
                    } else {
                        (*(f32 *)((u8 *)(arg0) + 0x978)) = 8.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x968)) = 8.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x974)) = 6.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x964)) = 6.0f;
                    }
                    (*(f32 *)((u8 *)(arg0) + 0x984)) = 0.0f;
                    (*(f32 *)((u8 *)(arg0) + 0x988)) = 0.0f;
                }
            } else {
                if (((*(s32 *)((u8 *)(arg0) + 0x7B8)) != 0) || (temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x2C)), ((temp_v0 & 0x100) != 0)) || ((temp_v0 & 0x80) && (*(*(u16 **)((u8 *)(arg0) + 0x36C)) & 0x10))) {
                    (*(f32 *)((u8 *)(arg0) + 0x3B4)) = 6.0f;
                    (*(f32 *)((u8 *)(arg0) + 0x3B8)) = 10.0f;
                } else if ((multiplayerActive != 0) || ((*(s32 *)((u8 *)(arg0) + 0x84)) & 0x200000)) {
                    if (temp_v0 & 0x40) {
                        (*(f32 *)((u8 *)(arg0) + 0x974)) = 1.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x978)) = 2.0f;
                    } else {
                        (*(f32 *)((u8 *)(arg0) + 0x974)) = 6.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x978)) = 8.0f;
                    }
                    springApproach((f32 *) (arg0 + 0x964), (*(f32 *)((u8 *)(arg0) + 0x974)), (f32 *) (arg0 + 0x984), 1.0f, 2.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                    springApproach((f32 *) (arg0 + 0x968), (*(f32 *)((u8 *)(arg0) + 0x978)), (f32 *) (arg0 + 0x988), 1.0f, 2.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                    (*(f32 *)((u8 *)(arg0) + 0x3B4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x964));
                    (*(f32 *)((u8 *)(arg0) + 0x3B8)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x968));
                } else if (((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x102)) != 0) || ((*(u8 *)((u8 *)(arg0) + 0x8EC)) != 0) || (((*(u8 *)((u8 *)(arg0) + 0x92C)) != 0) && ((*(u16 *)((u8 *)(arg0) + 0x920)) & 0x40))) {
                    (*(f32 *)((u8 *)(arg0) + 0x3B4)) = 6.0f;
                    (*(f32 *)((u8 *)(arg0) + 0x3B8)) = 8.0f;
                } else if (((*(u16 *)((u8 *)(arg0) + 0x36A)) & 3) || (temp_v0 & 0x40)) {
                    (*(f32 *)((u8 *)(arg0) + 0x3B4)) = 1.0f;
                    (*(f32 *)((u8 *)(arg0) + 0x3B8)) = 2.0f;
                } else {
                    (*(f32 *)((u8 *)(arg0) + 0x3B4)) = 2.0f;
                    (*(f32 *)((u8 *)(arg0) + 0x3B8)) = 3.0f;
                }
                if (slowMotionDivisor == 0) {
                    if ((*(u8 *)((u8 *)(arg0) + 0x600)) != 0) {
                        if (((*(s16 *)((u8 *)(arg0) + 0x73C)) != 0) || (multiplayerActive != 0)) {
                            springApproach((f32 *) (arg0 + 0x370), (*(f32 *)((u8 *)(arg0) + 0x374)), (f32 *) (arg0 + 0x258), 8.0f, 10.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                        } else {
                            springApproach((f32 *) (arg0 + 0x370), (*(f32 *)((u8 *)(arg0) + 0x374)), (f32 *) (arg0 + 0x258), 6.0f, 8.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                        }
                    } else {
                        springApproach((f32 *) (arg0 + 0x370), (*(f32 *)((u8 *)(arg0) + 0x374)), (f32 *) (arg0 + 0x258), (*(f32 *)((u8 *)(arg0) + 0x3B4)), (*(f32 *)((u8 *)(arg0) + 0x3B8)), (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                    }
                } else if ((D_800895B0 == 0.0f) && (((*(u8 *)((u8 *)(arg0) + 0x3E8)) != 0) || ((*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x3D0))) + 0x102)) != 0))) {
                    springApproach((f32 *) (arg0 + 0x370), 200.0f, (f32 *) (arg0 + 0x258), 4.0f, 8.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                } else {
                    springApproach((f32 *) (arg0 + 0x370), 200.0f, (f32 *) (arg0 + 0x258), 0.5f, 1.0f, (*(f32 *)((u8 *)(arg0) + 0x7B4)));
                }
            }
            (*(f32 *)((u8 *)(arg0) + 0x2F8)) = (f32) ((func_15047D60(sp114) * (*(f32 *)((u8 *)(arg0) + 0x370))) + (*(f32 *)((u8 *)(arg0) + 0x2BC)));
            temp_fv0 = func_15047C00(sp114);
            temp_fa1 = (*(f32 *)((u8 *)(arg0) + 0x2C4));
            temp_fa0 = (*(f32 *)((u8 *)(arg0) + 0x2F8)) - (*(f32 *)((u8 *)(arg0) + 0x2BC));
            temp_ft4 = (temp_fv0 * (*(f32 *)((u8 *)(arg0) + 0x370))) + temp_fa1;
            (*(f32 *)((u8 *)(arg0) + 0x300)) = temp_ft4;
            temp_ft5 = temp_ft4 - temp_fa1;
            temp_fv0 = sqrtf((temp_fa0 * temp_fa0) + (temp_ft5 * temp_ft5));
            (*(f32 *)((u8 *)(arg0) + 0x370)) = temp_fv0;
            if ((2.0f * (*(f32 *)((u8 *)(arg0) + 0x374))) < temp_fv0) {
                temp_v0_4 = (*(u16 **)((u8 *)(arg0) + 0x36C));
                temp_v1 = *temp_v0_4;
                if ((temp_v1 & 3) && (multiplayerActive == 0)) {
                    *temp_v0_4 = temp_v1 & 0xFFFC;
                    (*(u16 *)((u8 *)(arg0) + 0x36A)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x36A)) & 0xFFFC);
                }
            }
            (*(f32 *)((u8 *)(arg0) + 0x374)) = sp110;
        }
    }
}
