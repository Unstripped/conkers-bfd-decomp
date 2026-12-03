// func_151CFA4C (src/game/game_1FC830.c): stage 5: full=165 text=145 reloc=12 shape=56 (frame 0x248 and fs0-fs5 literal hoist right; insn count equal 414=414). D8AH: callee names updated (collisionHitFromState, effectSpawn returning void *, matrixTransformOffset, yawPitchRadiusToVector, randomU32, randomUnitFloat); own literals D_800AB02C..D_800AB040 = -1.539f 0.518f 16.93f 11.45f -9.876f 19.752f (C literals; the lead places .rodata). Derived rules: (1) the ugen ring of the part constant stores follows source order -> target FIFO gives ..., field74, field72, field70, field50, field63, field68, field61 (192->183); (2) burst: fadeBase before lifeBase and field5C after flags[2]; then fadeBase and field58 share one li 3 like the target (-1 insn, 183->182); (3) as1probe scan: a block boundary right after the func_1503F404 call (before tbl = D_800AAF40) is the biggest schedule lever (label probe 182->169); natural form = a scope { u8 i; tbl = ...; ... do {...} while (i < 7); } closing after the loop (165; closing at the end of the if-body: 169). Remaining: ring is one queue slot early from the tbl copy on (target: tbl copy t4, &part.field10 t5, vecC copy t8, 255 t9, 1 t0, 21 t1, 14825 t4, 7 t5, 2 t6, 13 t7, field3B t3; ours one register earlier each) and the FP literal loads interleave differently (as1). Moving part.field70 first: worse (191). Unexplained: the extra ring slot before the tbl copy (t3 consumed in the target).
typedef struct D8AHFC830Actor {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x1B];
    u8 field3B;
    u8 pad3C[0x110];
    f32 field14C;
    f32 field150;
    u8 pad154[0x80];
    void *target;
} D8AHFC830Actor;

typedef struct D8AHFC830Table {
    s32 value[7];
} D8AHFC830Table;

typedef struct D8AHFC830Particle {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    Vec3f field10;
    f32 field1C;
    f32 field20;
    f32 field24;
    Vec3f field28;
    Vec3f field34;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s32 field50;
    s16 field54;
    s16 field56;
    u8 field58;
    u8 pad59[3];
    s32 field5C;
    u8 field60;
    u8 field61;
    u8 field62;
    u8 field63;
    u8 field64;
    u8 field65;
    u8 field66;
    u8 field67;
    u8 field68;
    u8 pad69;
    u8 field6A;
    u8 pad6B;
    void *field6C;
    u8 field70;
    u8 pad71;
    s16 field72;
    s16 field74;
    u8 pad76[6];
} D8AHFC830Particle;

typedef struct D8AHFC830Burst {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[7];
    u8 field70, field71, pad72[2];
    s16 field80, field82;
    s32 field84;
    s32 field88;
} D8AHFC830Burst;

typedef struct D8AHFC830Spray {
    s32 countBase, countRange;
    Vec3f origin;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 maxDistance;
    f32 sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    u8 kind;
} D8AHFC830Spray;

s32 func_1503F404(s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
void collisionHitFromState(Game71820Hit *, void *);
void *effectSpawn(void *, s32, s32, s32, u8, s32);
void matrixTransformOffset(f32 *, f32 *, s32);
void yawPitchRadiusToVector(s16, s16, f32, void *);
void func_15150D1C(D8AHFC830Spray *, u8, s32);
void func_15151A38(D8AHFC830Burst *, u8, s32);
void func_151A9834(f32 *, f32, f32, Game71820Hit *, s32, u8, s32, u8, s32);
extern D8AHFC830Table D_800AAF40;
extern Vec3f D_800AAEEC[];
extern f32 D_800AB028;
extern f32 D_800AB044;
extern f32 D_800AB048;
extern f32 D_800AB04C;

void func_151CFA4C(D8AHFC830Actor *arg0, u8 arg1, s32 arg2) {
    Vec3f vecC;
    Vec3f pos;
    Vec3f vecA;
    Vec3f vecB;
    D8AHFC830Particle part;
    D8AHFC830Table tbl;
    D8AHFC830Burst burst;
    D8AHFC830Spray spray;
    Game71820Hit hit;
    s8 flag;

    pos.x = arg0->position.x;
    pos.y = arg0->position.y + 200.0f;
    pos.z = arg0->position.z;
    if (arg0->target != 0) {
        func_1503F404((s32)arg0->target, &vecA.x, &vecA.y, &vecA.z, &vecC.x, &vecC.y, &vecC.z, &vecB.x, &vecB.y, &vecB.z);
        {
            u8 i;

            tbl = D_800AAF40;
            part.field0 = 1.0f;
            part.field4 = D_800AB028;
            part.fieldC = part.field8 = (arg0->field14C + arg0->field150) * 0.5f;
            part.field10 = vecC;
            part.field1C = 1.0f;
            part.field20 = 0.0f;
            part.field24 = 1.0f;
            part.field44 = 0.0f;
            part.field58 = 0;
            part.field5C = 0;
            part.field60 = 0xFF;
            part.field62 = 0;
            part.field64 = 0;
            part.field65 = 0;
            part.field66 = 0;
            part.field67 = 0;
            part.field6A = 1;
            part.field6C = arg0;
            part.field74 = 0x15;
            part.field72 = 0xC;
            part.field70 = arg0->field3B;
            part.field50 = 0x39E9;
            part.field63 = 7;
            part.field68 = 2;
            part.field61 = 0xD;
            i = 0;
            do {
                part.field56 = tbl.value[i];
                matrixTransformOffset(&D_800AAEEC[i].x, &part.field28.x, (s32)arg0->target);
                yawPitchRadiusToVector((s16)(randomU32() & 0xFF), (s16)((randomU32() % 25U) - 0x40),
                              (randomUnitFloat() * 11.45f) + 16.93f, &part.field34);
                part.field40 = (randomUnitFloat() * 19.752f) + -9.876f;
                part.field48 = (randomUnitFloat() * 19.752f) + -9.876f;
                part.field4C = (randomUnitFloat() * 0.518f) + -1.539f;
                part.field54 = (randomU32() % 101U) + 0x64;
                effectSpawn(&part, 3, 0xFF, 0, arg1, arg2);
                i++;
            } while (i < 7);
        }
        burst.position = pos;
        burst.countBase = 0xD;
        burst.countRange = 6;
        burst.yawRange = 0xFF;
        burst.pitchBase = -0x40;
        burst.pitchRange = 0x32;
        burst.fadeBase = 3;
        burst.lifeBase = 0x28;
        burst.lifeRange = 0x19;
        burst.fadeRange = 2;
        burst.green = 9;
        burst.enabled = 1;
        burst.red = 0x48;
        burst.callbacks[0] = 1;
        burst.alphaBase = 0x96;
        burst.alphaRange = 0x69;
        burst.field58 = 3;
        burst.yawBase = 0;
        burst.callbacks[1] = 0;
        burst.callbacks[2] = 0;
        burst.callbacks[3] = 0;
        burst.callbacks[4] = 0;
        burst.callbacks[5] = 0;
        burst.blue = 0;
        burst.flags[0] = 0;
        burst.flags[1] = 0x220005;
        burst.flags[2] = 0x1D0600;
        burst.field5C = 0xFF;
        burst.flags[3] = 3;
        burst.flags[4] = 0x3B;
        burst.flags[5] = 0x80;
        burst.flags[6] = 0x20;
        burst.field70 = 0;
        burst.field71 = 7;
        burst.field80 = 0xA;
        burst.field82 = 0x19;
        burst.sizeBase = 8.0f;
        burst.sizeRange = 13.0f;
        burst.growthBase = D_800AB044;
        burst.growthRange = D_800AB048;
        burst.speedBase = 23.0f;
        burst.speedRange = 7.0f;
        func_15151A38(&burst, arg1, arg2);
        spray.countBase = 0xF;
        spray.countRange = 6;
        spray.origin = pos;
        spray.angleBase = 0;
        spray.angleRange = 0xFF;
        spray.pitchBase = -0x1D;
        spray.pitchRange = 0x28;
        spray.lifeBase = 0x78;
        spray.lifeRange = 0x78;
        spray.kind = 2;
        spray.maxDistance = D_800AB04C;
        spray.sizeBase = 20.0f;
        spray.sizeRange = 40.0f;
        func_15150D1C(&spray, arg1, arg2);
        collisionHitFromState(&hit, arg0);
        flag = 2;
        func_151A9834(&pos.x, pos.y - 2000.0f, 200.0f, &hit, (randomU32() & 3) + 7, 0, (s32)&flag, arg1, arg2);
    }
}
