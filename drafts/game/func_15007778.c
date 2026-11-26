// func_15007778 (src/game/game_33990.c): stage 3: full=21 text=10 reloc=11 shape=15; everything matches except the final 4 stores of -1 to D_800BE3D8[0..3]: target shares one 'lui at' and stores in reverse (DB,DA,D9,D8) after four li's (t9,t0,t1,t2); ours (forward loop, unrolled) gives li/lui/sb per byte (+3 insns). Reverse loops and do-while reuse a0 (-1) instead; explicit statements unroll the 9-byte D_800D2E60 loop; s8[] decl and one-line for: no change.
typedef struct Game33990Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 padD;
    s8 bank;
    u8 padF;
} Game33990Record;
extern u8 D_800BE3F8[];
extern s16 D_800BE3DC;
extern s8 D_800BE3DE;
extern s8 D_80082BC0;
extern u8 D_800BE3D8[];
extern u8 D_800D2E60[];
extern u8 *D_800D2E4C;

void func_15007778(void) {
    Game33990Record *records;
    s32 i;

    records = (Game33990Record *)D_800BE3F8;
    records[0].index = -1;
    records[1].index = -1;
    records[2].index = -1;
    records[0].bank = -1;
    records[1].bank = -1;
    records[2].bank = -1;
    D_800BE3DC = -1;
    D_800BE3DE = 0;
    D_80082BC0 = 1;
    for (i = 0; i < 0x1B; i++) {
        D_800D2E4C[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        D_800D2E60[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        ((s8 *)D_800BE3D8)[i] = -1;
    }
}
