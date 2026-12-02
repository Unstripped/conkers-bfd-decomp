// func_151555AC (src/game/game_182140.c): stage 5: full=29 text=26 reloc=3 shape=17; natural loops + s32 groups/Game1555Pair copy, size read as ((Vec3f *)size)->x fixes add.s order (Q1037/Q1051); left: struct copy dst uses uopt lda candidate t4 (target ugen temp t6, t4 defined after copy), as1 hoists j++/andi/slti from the j-loop bottom into head load stalls (target keeps them; as1probe scan: return block li/b order, bnext before $39), final bne vs bnel; D_800A6030 = {0x5D,0x57} looks like an aggregate initializer (.data, lead lever); tried initializer form, s32[2]+cast, pointer local, block-scoped loop locals
typedef struct D7BRegion {
    u8 pad0[0x8];
    struct D7BRegion *next;
    u8 padC[0x10 - 0xC];
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 pad20[0x2A - 0x20];
    u8 id;
} D7BRegion;

s32 func_151555AC(f32 *pos, f32 *size, s32 *ids, s32 count) {
    s32 i;
    Game1555Pair pair;
    u8 j;
    D7BRegion *region;
    D7BRegion *next;
    s32 found;
    s32 n;
    f32 xr;
    f32 yr;

    pair = D_800A6030;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            region = ((D7BRegion **)(effectListHeads + i * 0x1A0))[pair.entries[j]];
            while (region != NULL) {
                next = region->next;
                n = count;
                found = FALSE;
                while (n > 0 && !found) {
                    if (region->id == ids[n - 1]) {
                        found = TRUE;
                    } else {
                        n--;
                    }
                }
                if (found) {
                    xr = region->halfWidth + ((Vec3f *)size)->x;
                    yr = region->halfHeight + ((Vec3f *)size)->y;
                    if (pos[0] - xr <= region->x && region->x <= pos[0] + xr && pos[1] - yr <= region->y &&
                        region->y <= pos[1] + yr) {
                        return TRUE;
                    }
                }
                region = next;
            }
        }
    }
    return FALSE;
}
