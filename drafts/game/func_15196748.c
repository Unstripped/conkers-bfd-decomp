// func_15196748 (src/game/effects/characterflamethrower.c): stage 6: full=2 text=2 reloc=0 shape=2 (C unchanged, 3 FAKEs, needs file-scope extern f32 frameDelta above it). D8AN: the loop-3 schedule needs an as1 barrier between the step3 addu and its andi/move (as1probe: label OR .bgnb/.endb at t.G 275/276 = full 0); with u8 step3 they are one ucode statement (uopt: cvt/add/cvtl/str), so no C barrier fits. Separating the truncation (u32/s32 accumulator, 'x += k; { scope } x &= 0xFF;') gives the exact schedule: reusing s32 step for loop 3 = full=5 shape=0, only accumulator v1 vs target a1 (cfv/t1_step.c). Colour rule (uopt_trace): with u8 step3 the CSE'd cvt(step3) temp (cand 149) takes v1 first and pushes step3 to a1; separated forms have no cvt temp, so step3 takes free v1; a separate s32 step3 also costs a frame word (0x40; narrow step3 packs with s16 count). Rejected: count-- placement (c1-c5), wrap-if first, index-- after add, u32/s32/s16 split forms (f1-f7, t3), temp sum (s3-s6), u8 step + s32 step3 (v1). Next: a no-code v1 holder interfering with loop 3, or a u8 form whose truncation is a separate ucode statement.
typedef struct D3YMidPoint {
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
} D3YMidPoint;

typedef struct D3YMidJet {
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
} D3YMidJet;

extern void (*jetUpdateHooks[])(void *);
extern void (*jetUpdateHooks2[])(void *);
extern s32 (*jetKeepAliveHooks[])(void *);
void characterFlamethrowerJetSpawnFlameSprites(CharacterFlamethrowerActor *arg0, s32 arg1);

s32 func_15196748(CharacterFlamethrowerActor *arg0) {
    D3YMidJet *jet;
    D3YMidPoint *points;
    s32 index;
    s16 count;
    u8 step3;
    s32 step;

    jet = (D3YMidJet *)arg0->state;
    points = (D3YMidPoint *)arg0->points;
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
                characterFlamethrowerJetSpawnFlameSprites(arg0, index);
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
            { typedef int D3YT; } // FAKE: as1 block boundary after index++ (loop-2 sll/addiu order)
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
            do {} while (0); // FAKE: whole-file ugen side effect (Q1661): keeps characterFlamethrowerJetDraw's vtx reloads with the scope above
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
        } while (--count != 0 && index != arg0->point_end);
    }
    if (jet->update64 != -1) {
        jetUpdateHooks[jet->update64](arg0);
    }
    if (jet->update68 != -1) {
        jetUpdateHooks2[jet->update68](arg0);
    }
    if (jet->keepAliveHookIndex != -1) {
        if (jetKeepAliveHooks[jet->keepAliveHookIndex](arg0) == 0) {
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
