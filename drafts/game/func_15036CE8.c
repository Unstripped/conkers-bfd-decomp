// func_15036CE8 (src/game/game_64120.c): stage 6: text-identical per D3G 2026-11-29 (objdump .text differs only in %lo offsets of its own .rodata; lead did not re-run deadsweep): switch (D_800C3FFA) { case 0: ...; default: mode = 0xC; break; }, -99999.0f literals at each use, u8 mode, FAKE s32 pad[5]. Needs a rodata lever: the object then owns jtbl_80098254_game (0x100) + three -99999.0f words 0x80098354..0x8009835C ahead of func_15036F34's table: game_64120 LAYOUTS gain (0, 0x100, <hi>, <lo>), (0x100, 0xC), every old range shifts by 0x10C (extent 0x3DC), plus us-rodata.ld/us.json/evidence entries | stage 6: full=4 text=0 reloc=4 shape=0; text-identical (D3G 2026-11-29): switch (D_800C3FFA) { case 0: ...; default: mode = 0xC; break; }, -99999.0f literals at each use, u8 mode, FAKE s32 pad[5]. Needs a rodata lever: the object then owns jtbl_80098254_game (0x100) + three -99999.0f words 0x80098354..0x8009835C ahead of func_15036F34's table: game_64120 LAYOUTS gain (0, 0x100, <hi>, <lo>), (0x100, 0xC), every old range shifts by 0x10C (extent 0x3DC), plus us-rodata.ld/us.json/evidence entries
extern u8 D_800C35EA;
extern f32 D_800C3FE8[3];
extern void *currentActor;
extern u8 currentActorIndex;
extern u8 D_800C3FFA;

void func_15036CE8(void) {
    Game64120Record *record;
    s32 first;
    s32 pad[5]; // FAKE: unused words, target slot spacing
    s32 last;
    u8 mode;
    Game64120InitBlock *block;

    record = &actors[currentActorIndex];
    block = record->block324;
    if (block != 0) {
        switch (record->pad0[4]) {
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            if (D_800C3FFA == 0) {
                D_800C3FFA = 1;
                return;
            }
            break;
        }
        if (D_800C35EA == 1 && D_800C3FFA == 0) {
            D_800C3FFA = 1;
            return;
        }
        first = 0;
        last = 1;
        switch (D_800C3FFA) {
        case 0:
            mode = 7;
            last = 0;
            first = 1;
            if (*(u16 *)((u8 *)currentActor + 0x2F8) & 0x100) {
                block->field3A[0] = 0x2D;
                block->field40[0] = 0x40;
            } else if (-99999.0f == block->first[0]) {
                D_800C3FFA = 1;
                return;
            }
            break;
        default:
            mode = 0xC;
            break;
        }
        if (D_800C3FFA == 0 && !(*(u16 *)((u8 *)currentActor + 0x2F8) & 0x100)) {
            D_800C3FE8[0] = -99999.0f;
            D_800C3FE8[1] = -99999.0f;
            D_800C3FE8[2] = -99999.0f;
        } else {
            func_150379DC(D_800C3FE8, mode, 0, currentActorIndex, 90.0f, 0xFF, 0);
        }
        func_15038620(mode, 0, D_800C3FE8, currentActorIndex, first, 0,
                       D_800C3FFA, 3, 0, 0, 0, last, 0);
        D_800C3FFA++;
    }
}
