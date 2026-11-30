// func_1502F9FC (src/game/game_58F80.c): stage 6: full=23 text=23 reloc=0 shape=10; D4G first pass: SHL/Game58F80Command gDPSetTileSize form, gdl = the parameter (needs prototype void *func_1502F9FC(Game58F80Command *, s32) at game_58F80.c:661, gives s0/ra like target), u16 uls/ult/lrs/lrt locals, struct-index re-read of actors[arg1] for the loop IV (recomputed like target). Remaining: ring t-names in the two-word store (target ugen evaluates 5-i before word0 and has one extra dead ring alloc before lrt&0xFFF, brute-force ringbf in .scratch/D4G) and move v1,s0 after word1's first ops. Tried: w1 first (18, wrong store order), tileNum s32/u8 local, (u16)lrt, u32 vars with casts, word0 operand order.
typedef struct D4GTileActor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x275];
    s16 tileS[2];
    s16 tileT[2];
    u8 pad282[0xAA];
} D4GTileActor;

void *func_1502F9FC(Game58F80Command *gdl, s32 arg1) {
    D4GTileActor *actor;
    s32 kind;
    s32 tile;
    s32 i;
    Game58F80TileExtent *extent;
    u16 uls, ult, lrs, lrt;

    actor = &((D4GTileActor *)&actors)[arg1];
    kind = actor->kind;
    if (kind == 0x89 || kind == 0xBA) {
        return func_150C3160(gdl, actor);
    }
    if (kind == 0) {
        tile = 14;
    } else if (kind == 0x96) {
        tile = 7;
    } else if (kind == 0x28) {
        tile = 4;
    } else if (kind == 1 || kind == 2 || kind == 3 || kind == 4) {
        tile = 5;
    } else {
        tile = 0;
    }
    if (D_800C5338[kind] != 0) {
        for (i = 0; i != 2; i++) {
            extent = &D_800C5338[kind][tile];
            uls = ((D4GTileActor *)&actors)[arg1].tileS[i] + 2;
            ult = ((D4GTileActor *)&actors)[arg1].tileT[i] + 2;
            lrs = extent->width * 4 - 2;
            lrt = extent->height * 4 - 2;
            {
                Game58F80Command *g = gdl++;
                g->first = SHL(0xF2, 24, 8) | SHL(uls, 12, 12) | SHL(ult, 0, 12);
                g->second = SHL(5 - i, 24, 3) | SHL(lrs, 12, 12) | SHL(lrt, 0, 12);
            }
        }
    }
    return gdl;
}
