// func_15196748 (src/game/effects/characterflamethrower.c): stage 6 (parked NON_MATCHING): full=4 text=4 reloc=0 shape=4; regalloc/frame/ring all match; left: as1 order in both fade loops (target sll tN,a0,16 before addiu s1 index step; ours index step first). as1probe: a block boundary (label/.bgnb/.endb) right after index++ in loop 2 and after the step3 addu in loop 3 fixes it; no natural C found. Keys: step doubles as flags temp (PRE'd flags load in v1, FAKE), --count in the while condition (as1 hoists the s16 decrement; ring t6/t8), u8 step3, step += x; step &= 0xFF (operand order), Vec3f position member (base-first addu in last_position copy), s16 count + u8 step3 adjacent (frame 0x38)
typedef struct D3KMidPoint {
    Vec3f position;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 spin;
    s16 life;
    s8 delay;
    u8 alpha;
    u8 unk20;
    u8 emitted;
    u8 pad22[2];
} D3KMidPoint;

typedef struct D3KMidJet {
    char pad0[6];
    u8 flags;
    char pad7[0x39];
    f32 gravity;
    char pad44[0xE];
    u8 lifeDecay;
    char pad53[5];
    f32 spinRate;
    char pad5C[5];
    s8 keepAliveHookIndex;
    char pad62[2];
    s8 update64;
    char pad65[3];
    s8 update68;
    char pad69;
    u8 flameSpawnLife;
    char pad6B[0x21];
    u8 oldestFadeCount;
    u8 oldestFadeStep;
    u8 newestFadeCount;
    u8 newestFadeStep;
} D3KMidJet;

extern f32 frameDelta;
extern void (*D_8008F894[])(void *);
extern void (*D_8008F89C[])(void *);
extern s32 (*D_8008F880[])(void *);
void func_15198110(CharacterFlamethrowerActor *arg0, s32 arg1);

s32 func_15196748(CharacterFlamethrowerActor *arg0) {
    D3KMidJet *jet;
    D3KMidPoint *points;
    s32 index;
    s16 count;
    u8 step3;
    s32 step;

    jet = (D3KMidJet *)arg0->state;
    points = (D3KMidPoint *)arg0->points;
    if (arg0->pointCount < 2 && (jet->flags & 1)) {
        return 0;
    }
    index = arg0->point_end;
    if (index != arg0->point_index) {
        do {
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            points[index].vy += jet->gravity * frameDelta;
            points[index].position.x += points[index].vx * frameDelta;
            points[index].position.y += points[index].vy * frameDelta;
            points[index].position.z += points[index].vz * frameDelta;
            points[index].alpha = 0xFF;
            if (points[index].delay > 0) {
                points[index].delay -= frameTicks;
            } else {
                points[index].life -= jet->lifeDecay * frameTicks;
            }
            if (points[index].life < jet->flameSpawnLife && points[index].emitted == 0) {
                func_15198110(arg0, index);
            }
            points[index].spin += jet->spinRate * frameDelta;
            if (points[index].life < 0) {
                jet->flags &= ~2;
                while (index != arg0->point_index) {
                    arg0->point_index++;
                    if (arg0->point_index == arg0->point_capacity) {
                        arg0->point_index = 0;
                    }
                    arg0->pointCount--;
                }
                points[arg0->point_index].life = 0;
            }
        } while (index != arg0->point_index);
    }
    index = arg0->point_index;
    step = jet->flags; // FAKE: step doubles as the flags temp so the PRE'd flags load shares v1 with the loop-2 step
    if (step & 2) {
        step = 0;
        count = jet->oldestFadeCount;
        do {
            points[index].alpha = step;
            index++;
            step += jet->oldestFadeStep;
            step &= 0xFF;
            if (index == arg0->point_capacity) {
                index = 0;
            }
        } while (--count != 0 && index != arg0->point_end);
        step = jet->flags;
    }
    if (step & 4) {
        step3 = 0;
        count = jet->newestFadeCount;
        index = arg0->point_end - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        do {
            points[index].alpha = (points[index].alpha * step3) >> 8;
            index--;
            step3 += jet->newestFadeStep;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
        } while (--count != 0 && index != arg0->point_end);
    }
    if (jet->update64 != -1) {
        D_8008F894[jet->update64](arg0);
    }
    if (jet->update68 != -1) {
        D_8008F89C[jet->update68](arg0);
    }
    if (jet->keepAliveHookIndex != -1) {
        if (D_8008F880[jet->keepAliveHookIndex](arg0) == 0) {
            return 0;
        }
    }
    if (arg0->pointCount > 0) {
        arg0->last_position = points[arg0->point_index].position;
    } else {
        arg0->last_position.x = 0.0f;
        arg0->last_position.y = 0.0f;
        arg0->last_position.z = 0.0f;
    }
    return 1;
}
