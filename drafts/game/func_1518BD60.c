// func_1518BD60 (src/game/game_1B9210.c): stage 5: full=57 text=55 reloc=2 shape=38 (without the deadsweep FAKE: full=74 text=72); frame 0x120 and callee-saved set match. Scale is a C literal 0.654f (D_800A7440 ROM 0x3F276C8B, hoisted into fs4: rodata lever). One dead 'if (index == 0) {}' at the spawn-arm start reproduces the target's s4 copy of index (and leaves 0xFF uncoloured); remaining diff is the motion/argument setup schedule after the 2nd randomUnitFloat. Tried: explicit s32/s8/u8/s16 index copies at 10 positions (copy-propagated), alpha constant typing, actor CSE forms; permuter best (2268) used an arg0 pointer copy.
typedef struct D8NBD60Actor {
    s32 first;
    u8 pad4[0x37];
    u8 field3B;
    u8 pad3C[0x148];
    u32 flags184;
    u8 pad188[0x24];
    s16 offsets[2][3];
    u8 pad1B8[0x1C];
    s32 field1D4;
} D8NBD60Actor;

typedef struct D8NBD60Owner {
    u8 field0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[3];
    f32 speedBase;
    f32 speedRange;
    f32 verticalBase;
    f32 verticalRange;
    s16 countRange;
    s16 angleRange;
    D8NBD60Actor *actor;
    u8 field28;
    u8 color;
    u8 flags;
    u8 pad2B;
    s32 timers[2];
    f32 x[2];
    f32 z[2];
} D8NBD60Owner;

typedef struct D8NBD60Link {
    D8NBD60Owner *owner;
    s8 index;
} D8NBD60Link;

// deadsweep round 1: full=57 text=55 inserted `if (index == 0) {}` at line 21
void func_1518BD60(D8NBD60Owner *arg0) {
    u8 index;
    s32 pad;
    Game1B9210Spawn spawn;
    Game1B9210Motion motion;
    D8NBD60Link *link;
    Game1B9210Setup setup;
    f32 speed;
    f32 sine;
    f32 cosine;
    f32 randomFloat;
    u32 angle;
    D8NBD60Actor *actor;

    index = 0;
    do {
        arg0->timers[index] -= frameTicks;
        actor = arg0->actor;
        if (actor != NULL && actor->first != 0 && actor->field1D4 != 0 && actor->field3B == arg0->field28) {
            if (arg0->timers[index] < 0) {
                if (index == 0) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
                angle = randomU32() % (u32)(arg0->angleRange + 1);
                sine = byteAngleSin(angle);
                cosine = byteAngleSin(angle - 0x40);
                speed = randomUnitFloat() * arg0->speedRange + arg0->speedBase;
                arg0->timers[index] = randomU32() % 23 + 5;
                setup.field00 = 0;
                setup.field04 = 1;
                setup.field08 = 0x160600;
                setup.field0C = 3;
                setup.field10 = 0x10;
                setup.field14 = 0x80;
                setup.field18 = 0x20;
                setup.field1C = 0;
                setup.field1D = 9;
                spawn.count = randomU32() % (u32)(arg0->countRange + 1) + 3;
                spawn.kind = 1;
                spawn.flags = 1;
                spawn.lifetime = randomU32() % 21 + 0x50;
                motion.color = arg0->color;
                randomFloat = randomUnitFloat();
                motion.zero = 0.0f;
                motion.scale = 0.654f; // D_800A7440 (ROM 0x3F276C8B), hoisted into fs4
                motion.x = speed * cosine;
                motion.vertical = randomFloat * arg0->verticalRange + arg0->verticalBase;
                motion.z = speed * sine;
                motion.flags = arg0->flags | 8;
                motion.opacity = 0xFF;
                motion.alpha = 0xFF - (s32)((arg0->actor->flags184 >> 5) << 6);
                link = func_15147DA0(&spawn, &motion, spawn.count * 12 + 8, 5, 1, 0, 2, 1, 0, 0, 0, &setup, 0,
                                     arg0->fieldC, arg0->field1);
                if (link != NULL) {
                    link = (D8NBD60Link *)(*(u8 **)((u8 *)link + 0x98) + 0x48);
                    link->owner = arg0;
                    link->index = index;
                }
                actor = arg0->actor;
            }
            arg0->x[index] = actor->offsets[index][0];
            arg0->z[index] = arg0->actor->offsets[index][2];
        }
        index++;
    } while (index < 2);
}
