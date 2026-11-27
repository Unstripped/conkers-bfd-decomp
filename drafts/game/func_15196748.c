// func_15196748 (src/game/effects/characterflamethrower.c): stage 5: full=34 text=34 reloc=0 shape=4 (was 54); frame 0x38 matches. Reusing s16 count as the jet->flags temp (flags=count; count&2 / count&4; FAKE-class steer: unrelated role) gives the PRE'd flags load in v1-ish but loop2 head still lbu a0 vs v1, loop2/3 step/count regs (step a1 vs v1) and sll/sra order differ; separate step2 for loop 3 tried (worse, frame +8); u8/s32 flags locals, declaration permutations, inlined jet/points: no gain
typedef struct FxCfMidPoint {
    f32 x;
    f32 y;
    f32 z;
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
} FxCfMidPoint;

typedef struct FxCfMidJet {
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
} FxCfMidJet;

extern f32 frameDelta;
extern void (*D_8008F894[])(void *);
extern void (*D_8008F89C[])(void *);
extern s32 (*D_8008F880[])(void *);
void func_15198110(CharacterFlamethrowerActor *arg0, s32 arg1);

s32 func_15196748(CharacterFlamethrowerActor *arg0) {
    FxCfMidJet *jet;
    FxCfMidPoint *points;
    s32 index;
    s16 count;
    s32 step;

    jet = (FxCfMidJet *)arg0->state;
    points = (FxCfMidPoint *)arg0->points;
    if (arg0->unk2C < 2 && (jet->flags & 1)) {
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
            points[index].x += points[index].vx * frameDelta;
            points[index].y += points[index].vy * frameDelta;
            points[index].z += points[index].vz * frameDelta;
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
                    arg0->unk2C--;
                }
                points[arg0->point_index].life = 0;
            }
        } while (index != arg0->point_index);
    }
    index = arg0->point_index;
    count = jet->flags;
    if (count & 2) {
        step = 0;
        count = jet->oldestFadeCount;
        do {
            points[index].alpha = step;
            index++; count--; step = (step + jet->oldestFadeStep) & 0xFF; // LAYOUT: one source line keeps as1's loop-2 schedule
            if (index == arg0->point_capacity) {
                index = 0;
            }
        } while (count != 0 && index != arg0->point_end);
    }
    count = jet->flags;
    if (count & 4) {
        step = 0;
        count = jet->newestFadeCount;
        index = arg0->point_end - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        do {
            count--;
            points[index].alpha = (points[index].alpha * step) >> 8;
            index--;
            step = (step + jet->newestFadeStep) & 0xFF;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
        } while (count != 0 && index != arg0->point_end);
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
    if (arg0->unk2C > 0) {
        arg0->last_position = *(Vec3f *)&points[arg0->point_index];
    } else {
        arg0->last_position.x = 0.0f;
        arg0->last_position.y = 0.0f;
        arg0->last_position.z = 0.0f;
    }
    return 1;
}
