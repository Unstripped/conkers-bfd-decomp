// func_1502F01C (src/game/game_58F80.c): stage 6: full=9 text=11 reloc=0 shape=1; D4G: same frame 0x88, same s0-s7/fp set, same 153 insns. Keys: index*3 not CSE'd across the call (first read through a 2-D view ((u8 (*)[3])(info + 8))[i][selection], second flat info[i*3 + 10]) frees fp for &modelInfoTable; no slot/tiles-after-values (tiles declared before values gives values at 0x68); nested if (values[i] != X) { if (actor[i+0x6C] == 0) store } else store reproduces the b/sb + dead sb. Remaining: selection u8 var vs its ucvt candidate swap roles (target: load into v0=ucvt used by compare and else index, var v1 used by then-arm -10; mine the reverse), animation coloured a1 (target v1 + move a1 in jal slot, move a0,s4 in bnez slot). Needs prototype void *func_1502F01C(Game58F80Command *, s32) at game_58F80.c:663. Tried: selection s32 / expr re-reads / flat else index (worse).
void *func_1502F01C(Game58F80Command *gdl, s32 arg1) {
    s32 kind;
    u8 selected[2];
    u8 *actor;
    u8 *record;
    s32 i;
    Game58F80TileExtent *tiles;
    s32 values[2];

    actor = &actors + arg1 * 0x32C;
    kind = actor[4];
    record = 0;
    for (i = 0; i != 2; i++) {
        u8 selection = actor[i + 0x6C];

        if (selection >= 10) {
            selected[i] = selection - 10;
        } else {
            u8 animation;

            selected[i] = ((u8 (*)[3])((u8 *)modelInfoTable[kind] + 8))[i][selection];
            animation = actor[0x6F];
            if (animation != 0 && record == 0) {
                record = func_1507E908(actor, animation);
            }
            if (record != 0) {
                values[0] = record[0];
                values[1] = record[1];
                if (record != 0) {
                    if (values[i] != ((u8 *)modelInfoTable[kind])[i * 3 + 10]) {
                        if (actor[i + 0x6C] == 0) {
                            selected[i] = values[i];
                        }
                    } else {
                        selected[i] = values[i];
                    }
                }
            }
        }
    }
    tiles = D_800C5338[actor[4]];
    if (tiles != 0) {
        { Game58F80Command *g = gdl++; g->first = 0xDB060018; g->second = tiles[selected[0]].words[0]; }
        { Game58F80Command *g = gdl++; g->first = 0xDB06001C; g->second = tiles[selected[1]].words[0]; }
        { Game58F80Command *g = gdl++; g->first = 0xDB060028; g->second = tiles[actor[0x68]].words[0]; }
        { Game58F80Command *g = gdl++; g->first = 0xDB06002C; g->second = tiles[actor[0x69]].words[0]; }
    }
    return gdl;
}
