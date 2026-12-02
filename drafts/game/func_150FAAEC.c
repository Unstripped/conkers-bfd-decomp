// func_150FAAEC (src/game/game_127060.c): stage 3: full=70 text=58 reloc=12 shape=53 (reduced TU); FP side matches the target only with `range = 1.0;` (double literal = separate constant web, fs3) -- f20..f30 = duration, random, 1.0f, range, 25.0, 30.0. Remaining: uopt hoists &D_80088B2C/&D_80088B30/&D_80088B34 into s5-s7 (3 then lands in s8; frame 0xC0 vs 0xB0; target keeps 3 in s5 and rebuilds each address per iteration). All three addresses and the constants 3/25/30 have the same totalsave 10 (adjsave 3.33, uoptreg2 compute_save), so no node-count lever (ghost if(1){} x14 drops all of them together). Tried: while/early-return/if-else/loop-break shapes, u8 index, struct/array/volatile/pointer-cast access to the three globals, TU-defined globals (ROM: count 0x10, ids 0x800A1A04, scales 0x800A1A24), K s32 three. Target also has 14 local words (one above first, 7 below second).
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
    f32 first[3];
    f32 second[3];
    f32 duration;
    f32 random;
    f32 range;
    s32 index;
    Game127060Emission *emission;

    emission = (Game127060Emission *)(arg0 + 0x28);
    emission->count += (D_800A1DB8 + randomUnitFloat() * D_800A1DBC) * frameDelta;
    if (emission->count > 1.0f) {
        range = 1.0;
        do {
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
