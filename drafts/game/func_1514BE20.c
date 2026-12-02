// func_1514BE20 (src/game/game_1792D0.c): stage 5: full=16 text=16 reloc=0 shape=16 (D7A form, unchanged; D7J lever pass). DERIVED RULES: (1) prologue addiu a0,sp,0x38 = the &v.delta lda constant coloured a0, loaded at the start of the uopt node where it first becomes live (Q1827); this form counts 23 variable lods before the call (every obj->, x, factor, z and v.member lod; Q0556/Q1826), so uopt cuts after delta.y and the lda lands at node-1 start. Routing obj through a copy (void *arg0; Obj *obj = arg0: copy lods not counted, Q1826) removes the cut and gives the exact prologue (verified, .scratch/D7J/t_v7.c), but the frame holds only 15 named words (+1 uopt temp at 0x20): v(10)+sp34+sp30+x+factor+one more, so obj-copy and the f18 FAKE z cannot both fit (0x68). Local arrays for interp/target are uncounted too (ixa/ilod) but flip the lerp add.s operands (Q0737, even with an inline assignment). (2) as1: with the lda in the prologue, as1 lifts move a1,a0/addiu a2/addiu a3 into the first FP stalls; the target needs a block boundary between delta.x and delta.y (as1probe label there keeps them late, .scratch/D7J/ap_v9). (3) after the call the target loads 100.0f (coloured f0) before beqz = constant live in the call-result node (ours: then-node start). Open: a natural f18 occupant that costs no frame word, plus the delta.x/delta.y barrier.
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
    v.target.y = obj->pos.y + 100;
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
