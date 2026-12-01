// func_15003570 (src/game/game_305D0.c): stage 6: full=14 text=9 reloc=1 shape=1; only s2/s3 swapped between the D_80091D20 size IV and the store IV (target: size IV s2, store IV s3, LFTR end D_800BC444 on the store IV). u32 rom + val local + p = odd + buf + local dst pointer fix rom/v1/LFTR; uopt -l5: dst IV adjsave 13.67 > size IV 10.33 so dst colours first. Tried decl orders, local sizes ptr, pointer walks, do-while, statement orders, 580s permuter (no gain)
void func_10004074(s32);
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
extern u8 D_1A37E0;
extern u16 D_80091D20;
extern s16 D_800B87A0;

void func_15003570(void) {
    u8 *buf;
    u32 rom;
    s32 i;
    s32 odd;
    u8 *p;
    s32 val;
    s16 *dst;

    buf = func_10003C40(0x10, 1, 2, 0);
    rom = (u32)&D_1A37E0;
    dst = &D_800B87A0;
    for (i = 0; i < 0x1E52; i++) {
        if (rom & 1) {
            rom--;
            odd = 1;
        } else {
            odd = 0;
        }
        func_10004514(rom, (s32)buf, 0x10, 1);
        p = odd + buf;
        val = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
        dst[i] = val;
        rom += (&D_80091D20)[i] + odd;
    }
    func_10004074((s32)buf);
}
