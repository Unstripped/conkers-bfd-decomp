// func_150A00F0 (src/game/game_CD5A0.c): stage 3 as extern: full=32 text=9 reloc=16 shape=28 (one lui at per peeled store, +3 insns). LEVER (.bss carve, Q0415): defining 'GameCD5A0Record D_800D3010[10];' (global, 0x800D3010-0x800D3088, .bss 0x80) in game_CD5A0.c makes the whole file instruction-identical (only %lo addends / reloc symbol names differ; static conflicts with the file's extern). C body is final; only the carve is missing.
typedef struct GameCD5A0Record {
    u32 active : 1;
    u32 enabled : 1;
    u32 kind : 4;
    u32 reserved : 26;
    u32 field_4;
    u32 field_8;
} GameCD5A0Record;

/* LEVER (.bss carve): text matches only when this TU DEFINES the array
 * (shared `lui at` across the peeled-iteration stores, Q0415):
 *     GameCD5A0Record D_800D3010[10];   -- 0x800D3010..0x800D3088, .bss 0x80
 * As an extern, IDO emits one `lui at` per store (+3 instructions). */
extern GameCD5A0Record D_800D3010[];

void func_150A00F0(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        D_800D3010[i].active = 0;
        D_800D3010[i].field_4 = 0;
        D_800D3010[i].field_8 = 0;
    }
}
