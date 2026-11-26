// func_1500707C (src/game/game_33990.c): stage 3: full=5 text=5 reloc=0 shape=1; one instruction short: target keeps the unused first func_151DD4E0 result with move s1,v0 (s1 live across the second call), so flags lands in s2; ours drops the move and puts flags in s1. Dead if (unused) {} (FAKE) after the second call restores the 8-register save set but not the move; declaration orders: no change. Fill loop now matches as a buffer[index] for loop (u32 buffer = D_800BE358, not strength-reduced).
void func_10024F10(void);
s32 func_151DD4E0(u8 *, u8, u8 *);
extern u8 D_8002AC5C;
extern u8 D_800BE358[];
extern u8 D_800BE3D8[];
extern u8 D_800BE900[];

void func_1500707C(s32 arg0) {
    s32 i;
    s32 index;
    s32 next_index;
    s32 unused;
    u8 *flags;
    u32 buffer;

    buffer = (u32)D_800BE358;
    for (index = 0; index < 8; index++) {
        ((u8 *)buffer)[index] = 0xFF;
    }
    func_10024F10();
    flags = D_800BE3D8;
    index = 0;
    if (D_8002AC5C == 0) {
        do {
            i = (index * 0x10) + 4;
            if (arg0 == *(s8 *)flags) {
                next_index = i + 1;
                unused = func_151DD4E0(D_800BE900, i, (u8 *)buffer);
                func_151DD4E0(D_800BE900, next_index, (u8 *)buffer);
                if (unused) {
                }
            }
            index++;
            flags++;
        } while (index != 4);
    }
}
