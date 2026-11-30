// func_1502178C (src/game/game_49D30.c): stage 6: full=22 text=14 reloc=8 shape=17 (429 vs 431 insns? n=429 incl. pseudo; frame 0xE8 ok, s0-s6/fs0-fs5 ok). D4N: continue-style loop (file's 15021DB8 style) made end memory-resident (adjsave vs first-use cost); start local + for(i = start); f32 old[3] array (keeps dead old[1] store); one-conversion yaw local stored x3; clamped = h > 255 ? 255 : h temp; operands rec[4] + rec[0x38] and x^2 + z^2 (IDO emits right operand first); actor->z store before actor->1CC; no value local (-10000.0f != field: c.eq literal first, Q1708); flag = 0 before D_800D35DC store (candidate bit tie: flag t0). FAKE: D_800D35DC = flag (direct sb zero store, Q1154; literal 0 colours &D_800D35DC). Left: (a) (s32)&outValue cvt(lda) PRE-hoisted into a2 early + spill slot of &D_800C35C8[set] at 0xA8 vs 0xAC (a lower-bit chain reserves -60); (b) entry v0 vs v1. Also reloc-only forever: target has R_MIPS_HI16/LO16 D_7FFFC000 for the u32-conversion lui 0x8000 / addiu -0x4000 pair -> best case text-identical reloc-only. Literals: -9999.0f/-10000.0f/0.01f (D_80096A00/A04/A08) as C literals, D_80096A0C extern.
extern u8 D_800D35DC;
extern f32 D_80096A0C;
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);

void func_1502178C(void *arg0, s32 set, s32 index) {
    s32 i;
    f32 outValue;
    s32 start;
    s32 end;
    u8 *actor;
    u8 *entry;
    f32 old[3];
    f32 angle;
    s32 flag;
    f32 height;
    f32 clamped;
    s16 yaw;

    if (D_800C35EA[set] == 1) {
        D_800C3638 = 0;
        if (index != -1) {
            start = index;
            end = index + 1;
        } else {
            start = 0;
            end = D_800C363A[set];
        }
        for (i = start; i < end; i++) {
            if (D_800C35C8[set][i] == 0) {
                continue;
            }
            if (D_800C35F0[set][i].kind != 2) {
                continue;
            }
            actor = findActorByUniqueId(D_800C35F0[set][i].actor);
            if (actor == NULL || actor != arg0) {
                continue;
            }
            old[0] = *(f32 *)(actor + 0x14);
            old[1] = *(f32 *)(actor + 0x18);
            old[2] = *(f32 *)(actor + 0x1C);
            *(f32 *)(actor + 0x14) = *(f32 *)(D_800C3958[set] + i * 0x44);
            *(f32 *)(actor + 0x18) = *(f32 *)(D_800C3958[set] + i * 0x44 + 4) + *(f32 *)(D_800C3958[set] + i * 0x44 + 0x38);
            *(f32 *)(actor + 0x1C) = *(f32 *)(D_800C3958[set] + i * 0x44 + 8);
            *(f32 *)(actor + 0x1CC) = *(f32 *)(actor + 0x18);
            if (D_800C3C88 == 0) {
                *(f32 *)(actor + 0x3C) = (*(f32 *)(actor + 0x14) - old[0]) * (*(f32 *)(actor + 0x14) - old[0]) +
                                         (*(f32 *)(actor + 0x1C) - old[2]) * (*(f32 *)(actor + 0x1C) - old[2]);
                if (*(f32 *)(actor + 0x3C) != 0) {
                    *(f32 *)(actor + 0x3C) = 2.0f * sqrtf(*(f32 *)(actor + 0x3C));
                }
            } else {
                *(f32 *)(actor + 0x3C) = 0.0f;
            }
            if (*(f32 **)(actor + 0x31C) != NULL) {
                **(f32 **)(actor + 0x31C) = 2.0f * *(f32 *)(actor + 0x3C);
            }
            *(f32 *)(actor + 0x54) = 0.0f;
            *(u16 *)(actor + 0xCC) = 0;
            flag = 0;
            D_800D35DC = (((u8 *)arg0 - actors) / 0x32C) + 1;
            func_1510E7A4((s32)(actor + 0x188), (s32)(actor + 0x18C), (s32)&outValue, (s32)(actor + 0x118),
                          (s32)(actor + 0x184), (s32)(actor + 0x1A2), *(f32 *)(actor + 0x14),
                          *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), *(f32 *)(actor + 0x18), 0, (s32)actor,
                          -10000.0f, *(f32 *)((u8 *)arg0 + 0x18));
            D_800D35DC = flag;
            *(f32 *)(actor + 0x180) = outValue;
            actor[0xD0] = 0;
            *(f32 *)(actor + 0x28) = *(f32 *)(actor + 0x18) - *(f32 *)(actor + 0x180);
            if (*(s32 *)actor == 1) {
                if (-10000.0f != *(f32 *)(actor + 0x118) && *(f32 *)(actor + 0x18) < *(f32 *)(actor + 0x118)) {
                    actor[0xAD] = 1;
                } else {
                    actor[0xAD] = 0;
                    *(u16 *)(actor + 0xB2) = 0;
                }
            }
            entry = D_800C3958[set] + i * 0x44;
            if (-9999.0f != *(f32 *)(entry + 0x18)) {
                flag = 1;
                *(f32 *)(actor + 0x14C) = *(f32 *)(entry + 0x18) * 0.01f;
                *(f32 *)(actor + 0x154) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x18) * 0.01f;
                entry = D_800C3958[set] + i * 0x44;
            }
            if (-9999.0f != *(f32 *)(entry + 0x1C)) {
                flag = 1;
                *(f32 *)(actor + 0x150) = *(f32 *)(entry + 0x1C) * 0.01f;
                *(f32 *)(actor + 0x158) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x1C) * 0.01f;
            }
            if (flag != 0) {
                actorSetScale(actor, *(f32 *)(actor + 0x14C), *(f32 *)(actor + 0x150));
            }
            *(f32 *)(actor + 0xB8) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0xC);
            angle = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x10) + 180.0f;
            while (angle >= 360.0f) {
                angle -= 360.0f;
            }
            while (angle < 0.0f) {
                angle += 360.0f;
            }
            yaw = (u32)(angle * D_80096A0C) - 0x4000;
            *(s16 *)(actor + 0x78) = yaw;
            *(s16 *)(actor + 0x7A) = yaw;
            *(s16 *)(actor + 0x76) = yaw;
            *(f32 *)(actor + 0x40) = angle;
            *(f32 *)(actor + 0xC4) = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x14);
            height = *(f32 *)(D_800C3958[set] + i * 0x44 + 0x34);
            if (height < 0.0f) {
                *(f32 *)(D_800C3958[set] + i * 0x44 + 0x34) = 0.0f;
            } else {
                clamped = (height > 255.0f) ? 255.0f : height;
                *(f32 *)(D_800C3958[set] + i * 0x44 + 0x34) = clamped;
            }
            func_1506160C(actor, 1, (u32)*(f32 *)(D_800C3958[set] + i * 0x44 + 0x34), 0, 0);
            *(f32 *)(actor + 0x2C) = *(f32 *)(actor + 0x14);
            *(f32 *)(actor + 0x30) = *(f32 *)(actor + 0x18);
            *(f32 *)(actor + 0x34) = *(f32 *)(actor + 0x1C);
        }
        D_800C3638 = 1;
    }
}
