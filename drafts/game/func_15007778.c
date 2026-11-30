// func_15007778 (src/game/game_33990.c): stage 6 TEXT-IDENTICAL pending .bss carve: full=5 text=0 reloc=8 shape=5 (reloc = %lo label vs sym+off only: D_800BE3D9..DB, D_800D2E69). Needs u8 D_800BE3D8[4] defined in the TU (shared lui at + reverse sb order, Q0184/Q1855) and the one-line for (Q1842 li order). Carve proof: .scratch/D4M/bss_extent.md (game_33990 .bss = 0x800BE2F0..0x800BE430, 12 objects, whole-file variant .scratch/D4M/extent/game_33990.c text-identical with nm offsets = addr-0x800BE2F0)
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
extern u8 *gameFlags;
extern u8 D_800D2E60[];
extern s16 D_800BE3DC;
extern s8 D_800BE3DE;
extern s8 D_80082BC0;
u8 D_800BE3D8[4]; // ORIG: TU-defined .bss (one shared lui at for the four sb at 0x15007810); needs the .game_bss_33990 carve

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
        gameFlags[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        D_800D2E60[i] = 0;
    }
    for (i = 0; i < 4; i++) ((s8 *)D_800BE3D8)[i] = -1; // LAYOUT: one-line for gives the unrolled li order t9,t0,t1,t2 (Q1842)
}
