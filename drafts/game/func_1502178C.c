// func_1502178C (src/game/game_49D30.c): stage 3: full=311 text=272 reloc=24 shape=176 (431 lines expected, got 494; frame 0xE8 ok after splitting). Uses R5D_F(p,off) view macro. -9999.0f/-10000.0f/0.01f at D_80096A00/A04/A08 must be C literals (target hoists them in fs5/fs4/fs3 across the loop); D_80096A0C (182.04) stays extern (reloaded in loop). Needs 3 new literal pools. Mine uses s0-s8 (target s0-s6) and hoists 255.0f; target keeps 255.0f/180.0f as lui+mtc1 inside the loop; func_1510E7A4 14-arg call, func_1506160C(u8*,u8,u8,u8,u8) with (u32) float arg, D_800D35DC=(actor-D_800CC2D0)/0x32C+1 around the call
#define R5D_F(p, o) (*(f32 *)((u8 *)(p) + (o)))
extern u8 D_800D35DC;
extern f32 D_80096A0C;
extern void *D_800C35F0[];
extern u8 *D_800C3958[];
void func_15062BDC(u8 *, f32, f32);
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

void func_1502178C(void *arg0, s32 arg1, s32 arg2) {
    f32 outValue;
    s32 end;
    Vec3f old;
    s32 flag;
    s32 i;
    u8 *actor;
    u8 *entry;
    f32 angle;
    f32 value;
    f32 height;

    if (D_800C35EA[arg1] == 1) {
        D_800C3638 = 0;
        if (arg2 != -1) {
            i = arg2;
            end = arg2 + 1;
        } else {
            i = 0;
            end = D_800C363A[arg1];
        }
        for (; i < end; i++) {
            if (((u16 *)D_800C35C8[arg1])[i] != 0 && *(u16 *)((u8 *)D_800C35F0[arg1] + i * 8) == 2) {
                actor = func_15083E90(*((u8 *)D_800C35F0[arg1] + i * 8 + 2));
                if (actor != NULL && actor == (u8 *)arg0) {
                    old.x = R5D_F(actor, 0x14);
                    old.y = R5D_F(actor, 0x18);
                    old.z = R5D_F(actor, 0x1C);
                    entry = D_800C3958[arg1] + i * 0x44;
                    R5D_F(actor, 0x14) = R5D_F(D_800C3958[arg1] + i * 0x44, 0);
                    R5D_F(actor, 0x18) = R5D_F(D_800C3958[arg1] + i * 0x44, 0x38) + R5D_F(D_800C3958[arg1] + i * 0x44, 4);
                    R5D_F(actor, 0x1CC) = R5D_F(actor, 0x18);
                    R5D_F(actor, 0x1C) = R5D_F(D_800C3958[arg1] + i * 0x44, 8);
                    if (D_800C3C88 == 0) {
                        R5D_F(actor, 0x3C) = (R5D_F(actor, 0x1C) - old.z) * (R5D_F(actor, 0x1C) - old.z) +
                                             (R5D_F(actor, 0x14) - old.x) * (R5D_F(actor, 0x14) - old.x);
                        if (R5D_F(actor, 0x3C) != 0.0f) {
                            R5D_F(actor, 0x3C) = 2.0f * sqrtf(R5D_F(actor, 0x3C));
                        }
                    } else {
                        R5D_F(actor, 0x3C) = 0.0f;
                    }
                    if (*(f32 **)(actor + 0x31C) != NULL) {
                        **(f32 **)(actor + 0x31C) = 2.0f * R5D_F(actor, 0x3C);
                    }
                    R5D_F(actor, 0x54) = 0.0f;
                    *(u16 *)(actor + 0xCC) = 0;
                    D_800D35DC = (((u8 *)arg0 - &D_800CC2D0) / 0x32C) + 1;
                    flag = 0;
                    func_1510E7A4((s32)(actor + 0x188), (s32)(actor + 0x18C), (s32)&outValue, (s32)(actor + 0x118),
                                  (s32)(actor + 0x184), (s32)(actor + 0x1A2), R5D_F(actor, 0x14),
                                  R5D_F(actor, 0x18), R5D_F(actor, 0x1C), R5D_F(actor, 0x18), 0, (s32)actor,
                                  -10000.0f, R5D_F(arg0, 0x18));
                    D_800D35DC = 0;
                    R5D_F(actor, 0x180) = outValue;
                    actor[0xD0] = 0;
                    R5D_F(actor, 0x28) = R5D_F(actor, 0x18) - R5D_F(actor, 0x180);
                    if (*(s32 *)actor == 1) {
                        value = R5D_F(actor, 0x118);
                        if (-10000.0f != value && R5D_F(actor, 0x18) < value) {
                            actor[0xAD] = 1;
                        } else {
                            actor[0xAD] = 0;
                            *(u16 *)(actor + 0xB2) = 0;
                        }
                    }
                    entry = D_800C3958[arg1] + i * 0x44;
                    if (-9999.0f != R5D_F(entry, 0x18)) {
                        flag = 1;
                        R5D_F(actor, 0x14C) = R5D_F(entry, 0x18) * 0.01f;
                        R5D_F(actor, 0x154) = R5D_F(D_800C3958[arg1] + i * 0x44, 0x18) * 0.01f;
                        entry = D_800C3958[arg1] + i * 0x44;
                    }
                    if (-9999.0f != R5D_F(entry, 0x1C)) {
                        flag = 1;
                        R5D_F(actor, 0x150) = R5D_F(entry, 0x1C) * 0.01f;
                        R5D_F(actor, 0x158) = R5D_F(D_800C3958[arg1] + i * 0x44, 0x1C) * 0.01f;
                    }
                    if (flag != 0) {
                        func_15062BDC(actor, R5D_F(actor, 0x14C), R5D_F(actor, 0x150));
                    }
                    R5D_F(actor, 0xB8) = R5D_F(D_800C3958[arg1] + i * 0x44, 0xC);
                    angle = R5D_F(D_800C3958[arg1] + i * 0x44, 0x10) + 180.0f;
                    while (angle >= 360.0f) {
                        angle -= 360.0f;
                    }
                    while (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    *(s16 *)(actor + 0x78) = (u32)(angle * D_80096A0C) - 0x4000;
                    *(s16 *)(actor + 0x7A) = (u32)(angle * D_80096A0C) - 0x4000;
                    *(s16 *)(actor + 0x76) = (u32)(angle * D_80096A0C) - 0x4000;
                    R5D_F(actor, 0x40) = angle;
                    R5D_F(actor, 0xC4) = R5D_F(D_800C3958[arg1] + i * 0x44, 0x14);
                    height = R5D_F(D_800C3958[arg1] + i * 0x44, 0x34);
                    if (height < 0.0f) {
                        R5D_F(D_800C3958[arg1] + i * 0x44, 0x34) = 0.0f;
                    } else {
                        if (height > 255.0f) {
                            height = 255.0f;
                        }
                        R5D_F(D_800C3958[arg1] + i * 0x44, 0x34) = height;
                    }
                    func_1506160C(actor, 1, (u32)R5D_F(D_800C3958[arg1] + i * 0x44, 0x34), 0, 0);
                    R5D_F(actor, 0x2C) = R5D_F(actor, 0x14);
                    R5D_F(actor, 0x30) = R5D_F(actor, 0x18);
                    R5D_F(actor, 0x34) = R5D_F(actor, 0x1C);
                }
            }
        }
        D_800C3638 = 1;
    }
}
