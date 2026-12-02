// func_1514BE20 (src/game/game_1792D0.c): stage 5: full=12 text=12 reloc=0 shape=12 (was 16: target.y = pos.y + 100.0f, not int 100). DERIVED RULES: (1) 100.0 is ONE constant candidate split at the call: pre-call piece uncoloured (ring temp f6), post-call piece coloured f0 and loaded at the call-result node start (lui/mtc1 before beqz) — fixed by the 100.0f literal; it splits only because f18 is occupied in node 0 (FAKE z here; without an f18 occupant the whole constant takes f18). (2) prologue addiu a0,sp,0x38 = &v.delta lda coloured a0, loaded at the start of the uopt node where it becomes live (Q1827); this form counts 23 variable lods before the call (Q0556/Q1826) so uopt cuts after delta.y. A param copy (void *arg0; Obj *obj = arg0, uncounted lods) removes the cut and gives the exact prologue (.scratch/D7J/t_v7.c) but the frame holds only 15 named words (+1 uopt word at 0x20): v(10)+sp34+sp30+x+factor+one, so obj-copy and the f18 occupant z cannot both fit (0x68). Local arrays for interp/target are uncounted but flip the lerp add.s operands (Q0737). (3) as1 lifts move a1,a0/addiu a2/a3 into early FP stalls once the lda is in the prologue; the target needs a block boundary between delta.x and delta.y (as1probe label there keeps them late, .scratch/D7J/ap_v9). Open: a natural f18 occupant costing no frame word + that barrier.
s32 vec3Normalize(f32 *, f32 *, f32 *, f32 *);

typedef struct Game1792D0Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Game1792D0Vec3;

typedef struct Game1792D0Object {
    u8 pad0[0x34];
    Game1792D0Vec3 pos;
    Game1792D0Vec3 cur;
    u8 pad4C[0x15C - 0x4C];
    f32 factor;
} Game1792D0Object;

void func_1514BE20(Game1792D0Object *obj) {
    struct {
        Game1792D0Vec3 delta;
        f32 pad;
        Game1792D0Vec3 interp;
        Game1792D0Vec3 target;
    } v;
    f32 sp34;
    f32 sp30;
    f32 x;
    f32 factor;
    f32 z;

    x = obj->pos.x;
    v.target.y = obj->pos.y + 100.0f;
    v.target.z = obj->pos.z;
    factor = obj->factor;
    v.interp.x = obj->cur.x + (x - obj->cur.x) * factor;
    v.interp.y = obj->cur.y + (v.target.y - obj->cur.y) * factor;
    v.interp.z = (z = obj->cur.z) + (v.target.z - obj->cur.z) * factor; // FAKE: z coloured f18 keeps f18 out of the FP temp ring
    v.delta.x = v.interp.x - x;
    v.delta.y = v.interp.y - obj->pos.y;
    v.delta.z = v.interp.z - obj->pos.z;
    if (vec3Normalize(&v.delta.x, &v.delta.x, &sp34, &sp30) != 0) {
        obj->cur.x = obj->pos.x + v.delta.x * 100.0f;
        obj->cur.y = obj->pos.y + v.delta.y * 100.0f;
        obj->cur.z = obj->pos.z + v.delta.z * 100.0f;
    } else {
        obj->cur = obj->pos;
    }
}
