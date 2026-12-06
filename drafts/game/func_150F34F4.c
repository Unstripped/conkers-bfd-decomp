// func_150F34F4 (src/game/game_120950.c): stage 6+ / text-identical reloc-only: full=6 text=2 reloc=4 shape=6; D11H first pass: fdiff TEXT OK + --reloc-ok RELOC-EQUIV OK; only diff = loop-2 bounds reloc actors+0x32C/actors+20300 vs splat labels D_800CC5FC/D_800D121C (same addresses). Keys: s32 index = field_13C-100 in arm-local blocks (keeps subtraction, .endb gives b/lw ra + nop), (s16) on the field_76 product (ring), tmp reused for stickX (f12), n reused as loop-1 counter and loop-2 count, int 0 for field_3C<0, field_7E store after field_76, loop1 p=&actors[n] in body (t0/t1).
typedef struct Game120950Actor {
    s32 field_0;
    u8 field_4;
    u8 pad5[0x13];
    f32 field_18;
    u8 pad1C[0x4];
    f32 field_20;
    f32 field_24;
    f32 field_28;
    u8 pad2C[0x10];
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    u8 pad48[0x2E];
    u16 field_76;
    u16 field_78;
    u16 field_7A;
    u8 pad7C[0x2];
    u8 field_7E;
    u8 pad7F[0x1];
    u8 field_80;
    u8 pad81[0x2];
    u8 field_83;
    u8 pad84[0x2];
    u8 field_86;
    u8 pad87[0x24];
    u8 field_AB;
    u8 padAC[0x1];
    u8 field_AD;
    u8 padAE[0xA];
    f32 field_B8;
    u8 padBC[0x4];
    f32 field_C0;
    f32 field_C4;
    u8 padC8[0x30];
    s32 field_F8;
    u8 padFC[0x6];
    u8 field_102;
    u8 field_103;
    u8 field_104;
    u8 pad105[0x13];
    f32 field_118;
    u8 pad11C[0x20];
    u8 field_13C;
    u8 field_13D;
    u8 pad13E[0x8C];
    u8 field_1CA;
    u8 pad1CB[0x1];
    f32 field_1CC;
    u8 pad1D0[0x48];
    s32 field_218;
    u8 pad21C[0x6];
    u8 field_222;
    u8 pad223[0xF];
    u8 field_232;
    u8 pad233[0x29];
    s32 field_25C;
    u8 pad260[0xCC];
} Game120950Actor;
typedef struct { u16 buttons; s8 stickX; s8 stickY; } Game120950Input;

void func_150585F0(void *, f32);
void func_15059140(void *);
/* Raw callee overwrites a2 at 15059628 before reading it. */
void actorBeginPickedUp(void *, s32);
u8 func_150599C8(void *, u8, u16);
void actorApproachXZVelocity(f32, void *, f32, f32, u8);
f32 padStickSpeed(void *);
s32 yawFromXZDelta(f32, f32, s32);
void func_1506E5FC(void);
void func_1506E8D8(void);
f32 func_150F34A0(s32, f32);

void actorStartAnimation(void *, u16, f32, f32, f32, f32, s32);
/* Raw callee consumes global commandArg, not incoming arguments. */
void func_15073FA0(void);
f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern s32 maxPlayerIndex;
extern f32 D_800A1988;
extern f32 D_800A198C;
extern f32 D_800A1990;
extern f32 D_800A1994;
extern f32 D_800A1998;
extern f32 D_800A199C;
extern f32 D_800A19A0;
extern f32 D_800A19A4;
extern f32 D_800A19A8;
extern f32 D_800A19AC;
extern f32 D_800A19B0;
extern f32 D_800A19B4;
extern f32 D_800A19B8;
extern f32 D_800A19BC;
extern f32 D_800A19C0;
extern f32 D_800A19C4;
extern f32 D_800A19C8;
extern f32 D_800A19CC;
extern f32 D_800A19D0;
extern f32 D_800A19D4;
extern u16 playerButtonsPressed;
extern void **playerPadTable;
extern s32 currentLevel;
extern u8 currentActorIndex;
extern s8 D_800CBDD3;
extern u8 pickUpCandidateTag;
extern s32 D_800CC280;
extern void *currentControllerPad;
extern s32 currentButtons;
extern u8 actors[];                             /* unknown layout; byte-addressed storage */
extern u8 D_800CC5FC[];                             /* unknown layout; byte-addressed storage */
extern u8 D_800D121C[];                             /* unknown layout; byte-addressed storage */
extern void *currentActor;
extern f32 actorFrameDelta;
extern s32 commandArg;
extern f32 D_800DDDC8[];                             /* unknown layout; byte-addressed storage */
extern u8 D_800DDE3C[];                             /* unknown layout; byte-addressed storage */
extern u8 menuState;

#define D11H_ACTORS ((Game120950Actor *)actors)
#define D11H_PAD ((Game120950Input *)currentControllerPad)

void func_150F34F4(Game120950Actor *actor) {
    u16 yaw;
    f32 speed;
    f32 decel;
    f32 tmp;
    f32 pitch;
    f32 accel;
    f32 animSpeed;
    s32 anim;
    s32 j;
    f32 threshold;
    Game120950Actor *p;
    s32 n;
    f32 dist;
    f32 best;

    threshold = 0.0f;
    actor->field_AB = 1;
    actor->field_80 = 1;
    actor->field_222 = 0;
    currentButtons = playerButtonsPressed;
    currentControllerPad = *playerPadTable;
    if (maxPlayerIndex >= currentActorIndex && D_800DDE3C[currentActorIndex] != 0 &&
        D_800DDDC8[currentActorIndex] > 0.75f && menuState != 2) {
        D11H_PAD->stickX = 0;
        D11H_PAD->stickY = 0;
        D11H_PAD->buttons = 0;
        currentButtons = 0;
    }
    actor->field_F8 |= 0x40;
    actor->field_1CC = actor->field_18;
    if (actor->field_103 != 0) {
        actor->field_103--;
    }
    if (actor->field_104 != 0) {
        func_150585F0(actor, 0.25f);
        func_15059140(actor);
        actor->field_40 = ((s16)actor->field_7A + 0x4000) * 0.0054931640625f;
        if (actor->field_13C != 0) {
            s32 index;
            Game120950Actor *other;

            index = actor->field_13C - 100;
            other = &D11H_ACTORS[index];
            other->field_13D = 0;
            other->field_3C = actor->field_3C;
            other->field_232 = 0x21;
            other->field_218 = 0;
            other->field_104 = 0;
            other->field_F8 &= ~0x400;
            actor->field_13C = 0;
        }
    } else if (actor->field_102 == 0) {
        actor->field_AD = 0;
        yaw = yawFromXZDelta(D11H_PAD->stickX, D11H_PAD->stickY, 0);
        speed = padStickSpeed(currentControllerPad);
        if (D11H_PAD->buttons & 0x10) {
            speed = 0.0f;
        }
        yaw += D_800CC280;
        actor->field_78 = actor->field_7A;
        if (speed > 1.0f) {
            actor->field_78 = yaw;
        }
        actor->field_44 = speed * D_800A1988;
        actor->field_232 = 7;
        actor->field_218 = 0;
        if ((currentButtons & 0xC000) || actor->field_28 > 100.0f) {
            actor->field_232 = 8;
            actor->field_102 = 1;
        }
        func_15052590((void *)actor);
        if (pickUpCandidateTag != 0) {
            if (actor->field_28 > 30.0f) {
                commandArg = 0xFF010074;
                func_1506E8D8();
                actorBeginPickedUp(&D11H_ACTORS[pickUpCandidateTag - 100], currentActorIndex);
                actor->field_13C = pickUpCandidateTag;
                actor->field_102 = 1;
            }
            actor->field_20 = 23.0f;
        }
        if (actor->field_18 < actor->field_118) {
            actor->field_102 = 1;
            actor->field_86 = 1;
            actor->field_20 = -6.0f;
        }
    } else {
        accel = actor->field_3C;
        if (accel > 60.0f) {
            accel = 60.0f;
        }
        pitch = D11H_PAD->stickY * 1.25f;
        if (D11H_PAD->buttons & 0x10) {
            pitch = 0.0f;
        }
        if (actor->field_13C != 0) {
            if (!(D11H_PAD->buttons & 0x10)) {
                actor->field_18 -= 16.0f * actorFrameDelta;
            }
        } else {
            best = 1000.0f;
            for (n = 0; n < 25; n++) {
                p = &D11H_ACTORS[n];
                if (p->field_0 != 0 && p->field_1CA != 0 && p->field_28 == 0.0f && p->field_232 != 0x21 &&
                    (p->field_4 == 0x9C || p->field_4 == 0x9D)) {
                    dist = actorDistanceXZ(currentActor, p);
                    if (dist < best) {
                        actor->field_222 = n;
                        best = dist;
                    }
                }
            }
        }
        if (pitch < -90.0f) {
            pitch = -90.0f;
        }
        if (pitch > 90.0f) {
            pitch = 90.0f;
        }
        if (actor->field_18 > D_800A198C) {
            if (actor->field_20 > -30.0f) {
                actor->field_20 -= 1.5f;
            }
            pitch = 40.0f;
        }
        tmp = D11H_PAD->stickX;
        actor->field_C4 += (tmp - actor->field_C4) * (D_800A1990 * actorFrameDelta);
        actor->field_76 -= (s16)(actor->field_C4 * actorFrameDelta * D_800A1994 * ((100.0f - accel) * D_800A1998) * 220.0f);
        actor->field_7E = 25;
        func_150599C8(actor, 8, actor->field_76);
        actor->field_C0 = 0.0f;
        accel = 0.0f;
        decel = D_800A199C;
        if (actor->field_18 < actor->field_118) {
            if (actor->field_86 == 0) {
                actor->field_86 = 1;
                actor->field_3C = 0.0f;
                actor->field_20 = -6.0f;
            }
        } else if (actor->field_86 != 0) {
            actor->field_86 = 0;
            actor->field_20 = 9.0f;
        }
        if (!(D11H_PAD->buttons & 0x10)) {
            if (D11H_PAD->buttons & 0x8000) {
                actor->field_C0 = -22.0f;
                accel = 1.0f;
                decel = D_800A19A0;
            }
            if (D11H_PAD->buttons & 0x4000) {
                actor->field_C0 = 30.0f;
                if (actor->field_20 < 0.0f) {
                    actor->field_C0 -= actor->field_20 * D_800A19A4;
                }
                accel = 1.5f;
                decel = D_800A19A8;
            }
        }
        actorApproachXZVelocity(actor->field_C0, actor, accel, decel, 1);
        actor->field_40 = ((s16)actor->field_7A + 0x4000) * 0.0054931640625f;
        actor->field_24 = pitch * D_800A19AC * (200.0f - actor->field_3C);
        if (actor->field_13C == 0) {
            if (actor->field_20 > 26.0f) {
                actor->field_20 = 26.0f;
            }
            if (actor->field_20 < -34.0f) {
                actor->field_20 = -34.0f;
            }
        }
        tmp = fabsf(pitch * 0.5f);
        if (actor->field_86 != 0) {
            tmp *= D_800A19B0;
            actor->field_24 *= D_800A19B4;
        }
        if (actor->field_24 == 0.0f) {
            if (fabsf(actor->field_20) < 1.5f) {
                actor->field_20 = 0.0f;
            } else if (actor->field_20 > 0.0f) {
                actor->field_24 = D_800A19B8;
            } else {
                actor->field_24 = D_800A19BC;
            }
        } else if (tmp * D_800A19C0 < actor->field_20 && actor->field_24 < 0.0f) {
            actor->field_24 = 0.0f;
        } else if (actor->field_20 < -tmp * 1.5f && actor->field_24 > 0.0f) {
            actor->field_24 = 0.0f;
        }
        actor->field_AD = 10;
        if (D11H_PAD->buttons & 0x10) {
            actor->field_B8 += (D11H_PAD->stickY - actor->field_B8) * D_800A19C4;
            actor->field_20 = 0.0f;
            actor->field_24 = 0.0f;
        } else {
            actor->field_B8 = (actor->field_20 - threshold) * -2.0f;
            if (actor->field_B8 > 40.0f) {
                actor->field_B8 = 40.0f;
            } else if (actor->field_B8 < -55.0f) {
                actor->field_B8 = -55.0f;
            }
        }
        accel = actor->field_20;
        D_800CBDD3 = 1;
        func_15059140(actor);
        D_800CBDD3 = 0;
        if (actor->field_13C != 0 && actor->field_28 < 50.0f) {
            threshold = 50.0f;
        }
        if (!(D11H_PAD->buttons & 0x10)) {
            if (pickUpCandidateTag != 0 && actor->field_13C == 0) {
                if (D11H_ACTORS[pickUpCandidateTag - 100].field_28 == 0.0f) {
                    actor->field_18 = D11H_ACTORS[pickUpCandidateTag - 100].field_18 + 70.0f;
                    actor->field_20 = 20.0f;
                    actorBeginPickedUp(&D11H_ACTORS[pickUpCandidateTag - 100], currentActorIndex);
                    actor->field_13C = pickUpCandidateTag;
                    commandArg = 0xFF010074;
                    func_1506E8D8();
                }
            }
            if (actor->field_13C != 0) {
                if (actor->field_25C & 2) {
                    s32 index;
                    Game120950Actor *other;

                    actor->field_25C &= ~2;
                    index = actor->field_13C - 100;
                    other = &D11H_ACTORS[index];
                    other->field_13D = 0;
                    other->field_3C = actor->field_3C;
                    other->field_232 = 0x21;
                    other->field_218 = 0;
                    other->field_104 = 0;
                    other->field_F8 &= ~0x400;
                    actor->field_13C = 0;
                    actor->field_20 = 0.0f;
                    commandArg = 0x76;
                    func_1506E8D8();
                }
            } else if ((currentButtons & 0x2000) && actor->field_103 == 0) {
                n = 0;
                if (currentLevel == 0x3C) {
                    for (j = 1; j < 25; j++) {
                        if (D11H_ACTORS[j].field_0 != 0 && D11H_ACTORS[j].field_4 == 0x25) {
                            n++;
                        }
                    }
                    if (n < 5) {
                        commandArg = 6;
                        actor->field_103 = 4;
                        func_15073FA0();
                    }
                }
            }
        }
        if (actor->field_28 <= threshold) {
            actor->field_3C *= D_800A19C8;
            if ((D11H_PAD->buttons & 0x4000) || actor->field_86 != 0 || actor->field_13C != 0) {
                if (actor->field_13C != 0) {
                    if (actor->field_20 < -10.0f) {
                        commandArg = 0xFF0100A7;
                        func_1506E5FC();
                        commandArg = 0xFF060372;
                        func_1506E8D8();
                    }
                } else if (actor->field_18 < 0.0f) {
                    commandArg = 0xFF010072;
                    func_1506E8D8();
                }
                if (actor->field_13C == 0) {
                    actor->field_20 = 20.0f;
                } else if (actor->field_86 == 0) {
                    actor->field_20 = 38.0f;
                }
                pitch = -80.0f;
            } else {
                actor->field_20 = accel * -1.0f;
                actor->field_102 = 0;
                actor->field_28 = D_800A19CC;
                actor->field_B8 = 0.0f;
            }
        }
        if (!(D11H_PAD->buttons & 0x10)) {
            actor->field_B8 += 20.0f;
        } else {
            actor->field_20 = actor->field_B8 * D_800A19D0;
        }
        if (actor->field_86 != 0) {
            actor->field_83 = 0;
            if (fabsf(pitch) > 8.0f || actor->field_C0 > 7.0f) {
                animSpeed = 1.0f;
            } else {
                animSpeed = 0.5f;
            }
        } else {
            animSpeed = func_150F34A0((s32)actor, pitch);
        }
        anim = 15;
        if (actor->field_B8 > 40.0f && pitch > 20.0f) {
            anim = 17;
        }
        if (actor->field_3C < 20.0f && actor->field_C0 <= 0.0f && pitch == 0.0f) {
            anim = 24;
        }
        if (actor->field_3C < 0) {
            anim = 31;
        }
        if (actor->field_13C != 0) {
            anim = 23;
            animSpeed += D_800A19D4;
        }
        actorStartAnimation(actor, anim, animSpeed, 9.0f, 0.0f, 0.0f, 0);
    }
}
