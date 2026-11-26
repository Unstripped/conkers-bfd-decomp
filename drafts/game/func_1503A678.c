// func_1503A678 (src/game/game_64120.c): stage 6 (parked NON_MATCHING in game_64120): full=16 text=16 reloc=0 shape=0; frame 0xD8, blocks, stores, call setup match; only regalloc: target record v1/flag v0 and 1.0f in f12 / inverse in f2 (ours v0/v1, f2/f12). f32 locals with *(u32*)& puns, factor in 3 statements, scaleX = scaleZ = 1.0f/factor, padA/padB[2] f32 (FAKE) for frame. Permuter 600s: no hit; uopt trace: const 1.0 web coloured before the div-result web.
void func_1503A678(void) {
    f32 padA[2]; // FAKE: unused words, target scale-slot offsets
    f32 scaleZ;
    f32 scaleY;
    f32 scaleX;
    f32 padB[2]; // FAKE: unused words, target scale-slot offsets
    u8 transform[0x40];
    u8 transformed[0x40];
    f32 original[3];
    Game64120Record *record;
    Game64120Motion *motion;
    f32 factor;

    record = &D_800CC2D0[D_800C3E78];
    if (record->pad0[4] != 0x22) {
        return;
    }
    factor = (u32)record->pad1D8[0x32];
    factor *= 0.015625f;
    factor += 1.0f;
    if (D_800C3FFA == 0) {
        scaleX = factor;
        scaleY = 1.0f;
        scaleZ = factor;
    } else {
        scaleX = scaleZ = 1.0f / factor;
        scaleY = 1.0f;
    }
    motion = ((Game64120Motion *)record->output) + D_80084404[D_800C3FFA];
    motion->one = 1.0f;
    motion->zero0 = 0.0f;
    motion->zero1 = 0.0f;
    motion->zero2 = 0.0f;
    original[0] = motion->x;
    original[1] = motion->y;
    original[2] = motion->z;
    func_150A7BC0(transform);
    func_150A7CB0(transform, *(u32 *)&scaleX, *(u32 *)&scaleY, *(u32 *)&scaleZ);
    func_150A7A48(motion, transform, transformed);
    func_10023A10(transformed, motion, 0x40);
    motion->x = original[0];
    motion->y = original[1];
    motion->z = original[2];
    D_800C3FFA++;
}
