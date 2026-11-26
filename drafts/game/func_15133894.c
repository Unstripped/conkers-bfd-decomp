// func_15133894 (src/game/game_15F680.c): stage 6: full=3 text=3 reloc=0 shape=0; only diff: owner pointer *(u8**)(state+0x130) coloured v0 (target a0; var_v1 v1 both match). Tried: hit local, ptr-first decl, u8/s8/u32 types, repeated-expr (swaps ptr/var_v1 to v1/v0), state macro/arg-only, arg0 reuse (frame shrinks), assign-in-cond, ternary, if/else shapes, 0x40==, permuter 500s (no <15). uopt: target needs v0 forbidden for ptr+var_v1 blocks (bb after call).
s32 func_151337C0(void *);
s32 func_15046C80(f32 *, u16, f32, void *);
typedef s32 (*Game15F680MotionCallback)(void *, f32, f32, f32, f32, void *);
extern Game15F680MotionCallback D_80089934[];

s8 func_15133894(void *arg0) {
    s8 result;
    Vec3f prior;
    Vec3f test;
    s32 var_v1;
    u8 *temp_a0;
    u8 *state;

    state = arg0;
    result = 1;
    prior = *(Vec3f *)(state + 0x38);
    func_151337C0(arg0);
    if ((*(s32 *)(state + 0x60) & 1) && state[0x73] &&
        (*(f32 *)(state + 0x3C) < prior.y)) {
        test.x = *(f32 *)(state + 0x38);
        test.y = *(f32 *)(state + 0x10) + prior.y;
        test.z = *(f32 *)(state + 0x40);
        if (func_15046C80(&test.x, 0,
                          *(f32 *)(state + 0x3C) - *(f32 *)(state + 0x10),
                          state + 0x110) != 0) {
            temp_a0 = *(u8 **)(state + 0x130);
            var_v1 = 0;
            if ((temp_a0 != 0) && ((temp_a0[0x4F] & 0x60) == 0x40)) {
                var_v1 = 1;
            }
            if (var_v1 == 0) {
                result = D_80089934[state[0x73]](
                    arg0, prior.x, prior.y, prior.z,
                    *(f32 *)(state + 0x110), state + 0x114);
            }
        }
    }
    return result;
}
