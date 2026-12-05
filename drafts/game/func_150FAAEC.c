// func_150FAAEC (src/game/game_127060.c): stage 3: full=70 text=58 reloc=12 shape=53; D10I: emission declared first + per-pass locals block-scoped in the do body gives the target's local layout (1 word above first, 7 below second); FP side still needs 'range = 1.0;'. Remaining: &D_80088B2C/&D_80088B30/&D_80088B34 coloured s5-s7 (3 in s8, frame 0xC0 vs 0xB0). Derived rule (uoptreg2.c globalcolor/compute_save/cupcosts): a callee-saved pick is kept only if totalsave = sum(refs x 10^(depth-1)) - reload penalty > firstUseCost (0.25 x curstaticno, clamped 4..60; 13 nodes here -> 4); the reload penalty (-freq) applies only when the range's needreglod block is notloopfirstbb or !canmoverlod. All six loop constants have one ref per pass and the same range (reload at the loopfirstbb head, movable) -> totalsave 10 > 4, so no node count or ordering separates them; block scopes add no CFG node (13 either way), while/do/if shapes give the same loopfirstbb head. Target therefore needs the three addresses penalised (reload at a non-loopfirstbb block, e.g. a loop whose first interval node is not marked) while 3/25.0/30.0 first appear before the loop (reload in the preheader); no natural C found for the unmarked head
typedef struct Game127060Emission {
    s32 first;
    s32 second;
    f32 count;
} Game127060Emission;

void scenePointVolumeRandomPoint(s32, void *);
void func_150F4570(Vec3f *, Vec3f *, u8, f32, f32, f32, u8, s32, u8, s32);
extern u8 D_80088B2C;
extern u8 *D_80088B30;
extern f32 *D_80088B34;
extern f32 D_800A1DB8;
extern f32 D_800A1DBC;
extern f32 frameDelta;

void func_150FAAEC(u8 *arg0) {
    Game127060Emission *emission;
    f32 first[3];
    f32 second[3];
    f32 range;

    emission = (Game127060Emission *)(arg0 + 0x28);
    emission->count += (D_800A1DB8 + randomUnitFloat() * D_800A1DBC) * frameDelta;
    if (emission->count > 1.0f) {
        range = 1.0;
        do {
            f32 duration;
            f32 random;
            s32 index;

            scenePointVolumeRandomPoint(emission->first, first);
            scenePointVolumeRandomPoint(emission->second, second);
            index = (randomU32() % D_80088B2C) & 0xFF;
            duration = randomUnitFloat() * 25.0f + 30.0f;
            random = randomUnitFloat();
            func_150F4570((Vec3f *)first, (Vec3f *)second, D_80088B30[index * 2 + 1], duration,
                1.0f / duration, (random * range + range) * D_80088B34[index],
                1, randomU32() % 3U + 750, arg0[0xC], arg0[1]);
            emission->count -= 1.0f;
        } while (emission->count > 1.0f);
    }
}
