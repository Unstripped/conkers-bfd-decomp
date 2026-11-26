// func_1511D9E4 (src/game/game_1483E0.c): stage 6: full=6 text=6 reloc=0 shape=0; natural for-loops + existing/allocated vars; tail 'sound = arg0->flags; mid = (sound >> 16) & 0xFF; sound >>= 24;' (permuter hint: reuse one var for the flags load). Remaining: target flags load in t1 and sound>>24 in v1, ours swap (flags range v1, sound range t1). Tried flags var, inline call args, statement orders, casts.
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
    arg0->phase += delta * D_800BE9E4;
    func_15094AB8((s32)arg0->buffers[D_800BE9C0], (s32)coords, arg0->count, arg0->phase, sound, mid);
}
