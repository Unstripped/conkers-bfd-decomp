// func_1511D9E4 (src/game/game_1483E0.c): stage 6: full=6 text=6 reloc=0 shape=0; target flags load in t1 and sound>>24 in v1, ours load v1 / sound t1. D4B diagnosis (uopt_trace -l 5): ours colours the arg0->flags load CSE v1 (adjsave 3.0), sound var v0 (5.0), mid t0 (2.0); as1 then drops the sound copy. In the TARGET t1 is a ring temp (loop 1 uses t1 as scratch, t0 is excluded from the ring = mid coloured), so the flags load is NOT a coloured CSE: sound>>24 is coloured v1 and the old flags value got renamed by as1 to the sra's ring temp. Tried (6..65): separate flags var (t0 drops out of colouring, 64), single read with delta from (s16)sound (64), reuse mid/i for flags (8/44), inline call args (64), >>16/&0xFF split, u8 cast, 7 statement orders incl. phase store between reads (16-18), permuter 600s -j2 (nothing below base 35). Next: find C where the flags ilod is not a colour candidate yet read twice (store kill between reads, Q1835) while sound (v1) and mid (t0) stay coloured.
void func_1511D9E4(Game1483E0Mesh *arg0) {
    Game1483E0Texcoord *coords;
    s32 i;
    s32 sound;
    s32 mid;
    f32 delta;
    Game1483E0Texcoord *existing;
    Game1483E0Texcoord *allocated;

    existing = arg0->coords;
    if (existing == NULL) {
        allocated = func_10003C40(arg0->count * 4, 1, 0, 0);
        arg0->coords = allocated;
        coords = allocated;
        for (i = 0; i < arg0->count; i++) {
            coords[i].s = arg0->source[i].s - 0x2000;
            coords[i].t = arg0->source[i].t - 0x2000;
        }
        for (i = 0; i < arg0->count; i++) {
            arg0->buffers[0][i].x = arg0->buffers[1][i].x = arg0->source[i].x + arg0->x;
            arg0->buffers[0][i].y = arg0->buffers[1][i].y = arg0->source[i].y + arg0->y;
            arg0->buffers[0][i].z = arg0->buffers[1][i].z = arg0->source[i].z + arg0->z;
        }
    } else {
        coords = existing;
    }
    sound = arg0->flags;
    mid = (sound >> 16) & 0xFF;
    sound >>= 24;
    delta = (f32)(s16)arg0->flags * D_800A3208;
    arg0->phase += delta * frameTicks;
    func_15094AB8((s32)arg0->buffers[drawBufferIndex], (s32)coords, arg0->count, arg0->phase, sound, mid);
}
