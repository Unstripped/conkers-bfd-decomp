// func_1506D584 (src/game/game_981E0.c): stage 5: full=13 text=13 reloc=0 shape=3 (78 insns vs target 77): statement order channel1/channel2/packed before 'scale = ...' puts the ring right (lw t0,720(a0) vs target t1, andi t7 ok). Remaining: target keeps lui v0,%hi(commandArg) (address in v0, packed in a3) while ours lui a3; target channel2 is sra t8,a3,16 -> andi a2,t8,0xff (not in place, no move) before bc1f with nop in beq delay slot; ours sra a2 -> andi t9 -> move a2 (in place, +1 insn) with the call-side andi in the beq delay slot. channel1 (sra a1; andi t7,a1; move a1,t7) and packed (andi t0; move a3,t0) in-place patterns match. Tried: packed_ptr=&commandArg (no effect), channel2 s32 masked at assignment / compound / u8 local / declaration order / statement order, channel2 & 0xFF at the call. func_1507E7E4 real definition takes u8 params 2,3 (file declares s32): lever untested.
void func_1507E7E4(u8 *, s32, s32, s32, s32);
extern f32 D_80099D48;

void func_1506D584(void) {
    f32 scale;
    s32 packed;
    s32 channel1;
    s32 channel2;

    if (currentActor[0x70] != 0x2A) {
        packed = commandArg;
        channel1 = (packed >> 24) & 0xFF;
        channel2 = (packed >> 16) & 0xFF;
        packed &= 0xFFFF;
        scale = *(f32 *)(*(u8 **)(currentActor + 0x2D0) + 0x10);
        if (scale == 0.0f) {
            scale = D_80099D48;
        }
        if (packed != 0xFFFF) {
            packed = (u32)((f32)(u32)packed / scale) & 0xFFFF;
        }
        func_1507E7E4(currentActor, channel1, channel2, packed, 0);
    }
}
