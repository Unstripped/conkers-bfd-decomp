// func_15086098 (src/game/game_B3020.c): stage 5: full=31 text=31 reloc=0 shape=8; contract fix func_15086C70 -> s32 return verified (deadsweep 0). Keys: i reused for the last func_15086364 result keeps the slti loop test (Q0849); no point/other locals (each extra eliminated local costs a -g3 stack slot: frame 0x70 only with cursor + inline base expression); cursor assigned right before the loop; px/pz assigned just before t. Left: target keeps neg.s+add.s for t = x*dx+z*dz + -(px*dx+pz*dz) (every spelling folds to sub.s here) and the px/pz/t FP registers (f18/f20/f24 vs f20/f22/f18), plus D_800D2350+(next<<4) addu order.
/* needs: GameB3020Point { s16 x, y, z; u8 group; u8 pad7; u8 radius; u8 links[5]; u8 room; u8 padF; }
 * (the file's pad7[7] split), and func_15086C70 returning s32 (game_B4080: `return func_150A3194(...)`, verified
 * deadsweep 0 for func_15086C70); until protos are regenerated use #define PROTO_SKIP_func_15086C70. */
s32 func_15086C70(s32);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
extern f32 D_8009D9D0;

s32 func_15086098(f32 x, f32 y, f32 z, s8 room, s8 group, u8 *arg5, u8 *arg6) {
    GameB3020Point *cursor;
    s32 next;
    s32 found;
    s32 result;
    s32 link;
    s32 best;
    s32 i;
    f32 limit;
    f32 radius;
    f32 bestDist;
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;
    f32 inv;
    f32 t;
    f32 ex;
    f32 ez;
    f32 dist;

    result = 0xFF;
    found = func_15085DF8(x, y, z, 0, func_15085DA8(y));
    if (room > 0 && found != 0xFF) {
        link = func_15086C70(found);
        if (link != 0 && func_150A32B4(link, (s32)x, (s32)y, (s32)z) != 0) {
            result = func_15086364(found, room, group, arg5, arg6);
        } else {
            limit = D_8009D9D0;
            best = 0xFF;
            radius = 2.0f * ((GameB3020Point *)(D_800D2350 + (found << 4)))->radius;
            if (limit < radius * radius) {
                result = func_15086364(found, room, group, arg5, arg6);
            } else {
                bestDist = limit;
                i = 0;
                cursor = (GameB3020Point *)(D_800D2350 + (found << 4));
                do {
                    next = cursor->links[0];
                    i++;
                    if (next != 0xFF) {
                        dx = ((GameB3020Point *)(D_800D2350 + (next << 4)))->x - ((GameB3020Point *)(D_800D2350 + (found << 4)))->x;
                        dz = ((GameB3020Point *)(D_800D2350 + (next << 4)))->z - ((GameB3020Point *)(D_800D2350 + (found << 4)))->z;
                        inv = 1.0f / sqrtf(dx * dx + dz * dz);
                        dx *= inv;
                        dz *= inv;
                        px = ((GameB3020Point *)(D_800D2350 + (found << 4)))->x;
                        pz = ((GameB3020Point *)(D_800D2350 + (found << 4)))->z;
                        t = x * dx + z * dz + -(px * dx + pz * dz);
                        if (t > 0.0f) {
                            ex = x - (px + dx * t);
                            ez = z - (pz + dz * t);
                            dist = ex * ex + ez * ez;
                            if (dist < bestDist) {
                                best = next;
                                bestDist = dist;
                            }
                        }
                    }
                    cursor = (GameB3020Point *)((u8 *)cursor + 1);
                } while (i < 5);
                if (best != 0xFF) {
                    i = func_15086364(found, room, group, arg5, arg6);
                    if (i == best) {
                        result = i;
                    }
                }
            }
        }
    }
    if (result != 0xFF) {
        found = result;
    }
    return found;
}
