// func_1506B3B8 (src/game/game_981E0.c): stage 6: full=13 text=11 reloc=2 shape=6 (78/78 insns, frame 32 ok, index spilled at sp+0x19 ok): only diff is the D_80099A3C table address: target has 'lui t3,%hi(D_80099A3C)' hoisted after the call (lo folded into the final 'lbu t3,%lo(D_80099A3C)(t3)') and the compare reads D_80099A3C via its own 'lui t7; lbu t7,%lo(t7)'; ours CSEs one 'lui v1; addiu v1' lda candidate coloured v1 and the scalar compare read is rewritten as lbu t7,0(v1). Same with (&D)[i], *(&D+i), u8* cast, local table pointer, 1-D and [][10] array declaration (game_83300.c declares D_80099A3C as u8 [][10]; D_80099A3E/43 = row0 +2/+7). Frame trick: u8 pad (FAKE) declared first puts the narrow locals so index lands at sp+0x19; s16 diff, u8 sign, u8 absDiff, u8 index.
s32 func_1505A630(f32, f32, s32);
extern u8 D_80099A3C;
extern u8 D_80099A3E;
extern u8 D_80099A43;

void func_1506B3B8(void) {
    u8 pad; // FAKE: frame pad, puts index at sp+0x19
    s16 diff;
    u8 sign;
    u8 absDiff;
    u8 index;

    index = 0;
    diff = (*(u16 *)((u8 *)currentActor + 0x7A) + (*(u8 *)((u8 *)currentActor + 0x1FD) << 8)) - func_1505A630(*(f32 *)((u8 *)&actors + 0x14) - *(f32 *)((u8 *)currentActor + 0x14), *(f32 *)((u8 *)currentActor + 0x1C) - *(f32 *)((u8 *)&actors + 0x1C), 0);
    sign = diff >> 8;
    absDiff = diff >> 8;
    if (sign & 0x80) {
        absDiff = -sign;
    }
    if (absDiff < D_80099A3C) {
        index = 1;
    } else {
        if (D_80099A43 < absDiff) {
            index = 5;
        } else if (D_80099A3E < absDiff) {
            index = 2;
        }
        if (diff < 0) {
            index = index + 4;
        } else {
            index = index + 3;
        }
    }
    *(s8 *)((u8 *)currentActor + 0x138) = 0;
    *(s16 *)((u8 *)currentActor + 0x244) = (&D_80099A3C)[index];
    *(s16 *)((u8 *)currentActor + 0x21C) = 0x4E20;
}
