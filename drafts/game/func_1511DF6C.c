// func_1511DF6C (src/game/game_1483E0.c): stage 3: full=593 text=567 reloc=0 shape=43 (deadsweep reduced TU drops same-file callee bodies; real fdiff: same size 14416, 329 diff lines); control flow, size, s0-s3 match, but target keeps the 100.0f literal in fs0 (frame 0x78, sdc1 f20) while ours rematerialises it per pass (uopt splits the constant range at the loop calls: not colored, -ve save) so frame/saved set differ; tried scale*100, a 100.0f local (constant-propagated), multi-def radius, pointer loop (-96 bytes), fewer locals. dist2 must read fields (no dx/dz locals) to stay above the unk84 branch (Q2165). Next: test CFG node count (firstUseCost = curstaticno*0.25) and radius home at 0x6C
/* Relies on the file's func_10003C40, func_15047C00, frameTicks, currentLevel and func_1511DD98 (defined above). */
typedef struct D9AGBobState {
    /* 0x00 */ u16 phaseX;
    /* 0x02 */ u16 phaseY;
    /* 0x04 */ u16 mode;
    /* 0x06 */ u16 wobblePhase;
    /* 0x08 */ f32 wobbleAmp;
    /* 0x0C */ f32 baseScale;
} D9AGBobState;

typedef struct D9AGBobObject {
    /* 0x00 */ f32 bobX;
    /* 0x04 */ f32 spin;
    /* 0x08 */ u8 pad8[0x8];
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 y;
    /* 0x14 */ s16 z;
    /* 0x16 */ u8 pad16[0x2];
    /* 0x18 */ f32 bobY;
    /* 0x1C */ u8 pad1C[0x10];
    /* 0x2C */ f32 scaleX;
    /* 0x30 */ f32 scaleY;
    /* 0x34 */ f32 scaleZ;
    /* 0x38 */ u8 pad38[0x1C];
    /* 0x54 */ u16 type;
    /* 0x56 */ u8 pad56[0x18];
    /* 0x6E */ u8 unk6E;
    /* 0x6F */ u8 pad6F[0xD];
    /* 0x7C */ D9AGBobState *state;
    /* 0x80 */ s32 collectorId;
    /* 0x84 */ s32 teamFilter;
} D9AGBobObject;

typedef struct D9AGActorModel {
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ u8 unk84;
    /* 0x085 */ u8 pad85[0x12A];
    /* 0x1AF */ s8 unk1AF;
} D9AGActorModel;

typedef struct D9AGActor {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad4[0x10];
    /* 0x014 */ f32 x;
    /* 0x018 */ f32 y;
    /* 0x01C */ f32 z;
    /* 0x020 */ u8 pad20[0x1B];
    /* 0x03B */ u8 id;
    /* 0x03C */ u8 pad3C[0xEB];
    /* 0x127 */ u8 unk127;
    /* 0x128 */ u8 unk128;
    /* 0x129 */ u8 pad129[0x53];
    /* 0x17C */ f32 unk17C;
    /* 0x180 */ u8 pad180[0x4A];
    /* 0x1CA */ u8 health;
    /* 0x1CB */ u8 pad1CB[0x135];
    /* 0x300 */ u8 unk300;
    /* 0x301 */ u8 pad301[0x1B];
    /* 0x31C */ D9AGActorModel *model;
    /* 0x320 */ u8 pad320[0xC];
} D9AGActor;

extern u8 actors[];
extern s8 playerActorCount;
extern f32 D_800A32F0;
extern f32 D_800A32F4;
extern f32 D_800A32F8;
extern f32 D_800A32FC;
extern f32 D_800A3300;
extern f32 D_800A3304;
extern f32 D_800A3308;
extern f32 D_800A330C;
extern f32 D_800A3310;
extern f32 D_800A3314;
extern f32 D_800A3318;
void func_100226F0(void *, s32);
void *flagNodeData(s32);
void *coreNodeFind(void *, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_151D6970(s32, s32);

void func_1511DF6C(D9AGBobObject *obj) {
    D9AGBobState *state;
    s32 node;
    f32 radius;
    s32 blocked;
    s16 height;
    s16 unused1;
    s16 unused2;
    s32 i;
    D9AGActor *actor;
    void *flag;
    D9AGActorModel *model;
    f32 dist2;
    f32 scale;
    f32 y;

    if (obj->state == NULL) {
        state = func_10003C40(0x10, 1, 0, 0);
        obj->state = state;
        func_100226F0(state, 0x10);
        state->baseScale = obj->scaleX;
        obj->scaleZ = 0.0f;
        obj->scaleY = 0.0f;
        obj->scaleX = 0.0f;
    } else {
        state = obj->state;
    }
    blocked = 0;
    node = -1;
    switch (obj->type) {
    case 0x54:
        node = 0x17;
        if (currentLevel == 0x2D) {
            flag = flagNodeData(0xBA);
            if (flag != NULL && *(s32 *)((u8 *)flag + 0x1FE4) <= 0) {
                blocked = 1;
            }
        }
        /* fallthrough */
    default:
        obj->spin += frameTicks * D_800A32F0;
        obj->bobX = 8.0f * func_15047C00(state->phaseX * D_800A32F4);
        obj->bobY = 12.0f * func_15047C00(state->phaseY * D_800A32F8);
        state->phaseX += frameTicks * D_800A32FC;
        state->phaseY += frameTicks * D_800A3300;
        break;
    case 0x59:
    case 0x5A:
        break;
    }
    if (state->mode < 3 && !blocked) {
        for (i = 0; i < playerActorCount; i++) {
            actor = &((D9AGActor *)actors)[i];
            if (actor->active == 0 || actor->health <= 0 || actor->unk127 == 0xFF) {
                continue;
            }
            if (actor->unk300 == 0) {
                continue;
            }
            if ((obj->teamFilter == 1 && actor->unk128 != 0) || (obj->teamFilter == 2 && actor->unk128 == 0) ||
                (obj->teamFilter == 3 && (actor->unk128 & 1))) {
                continue;
            }
            if (node != -1 && coreNodeFind(actor, node, 0) != NULL) {
                continue;
            }
            model = actor->model;
            dist2 = (obj->x - actor->x) * (obj->x - actor->x) + (obj->z - actor->z) * (obj->z - actor->z);
            scale = (model->unk1AF & 0xFF) * 0.015625f;
            if (model->unk84 != 0) {
                scale *= D_800A3304;
            }
            radius = 100.0f * scale;
            if (dist2 < radius * radius) {
                func_1507C3E0(actor, &height, &unused1, &unused2);
                y = obj->y;
                if (y < actor->unk17C && actor->y < y + radius && y - radius < actor->y + height) {
                    obj->collectorId = actor->id;
                    state->mode = 3;
                    func_1511DD98((u8 *)obj, (u8 *)actor);
                    func_151D6970((s32)actor, (s32)obj);
                    break;
                }
            }
        }
    }
    if (state->mode == 0) {
        obj->scaleZ += D_800A3308 * state->baseScale;
        if (state->baseScale <= obj->scaleZ) {
            obj->scaleZ = state->baseScale;
            state->wobblePhase = 0;
            state->mode++;
            state->wobbleAmp = D_800A330C;
        }
        obj->scaleY = obj->scaleZ;
        obj->scaleX = obj->scaleZ;
    } else if (state->mode == 1) {
        state->wobbleAmp -= D_800A3310 * state->baseScale;
        if (state->wobbleAmp <= 0.0f) {
            state->mode++;
            state->wobbleAmp = 0.0f;
        }
        obj->scaleZ = func_15047C00(state->wobblePhase * D_800A3314) * state->wobbleAmp + state->baseScale;
        obj->scaleY = obj->scaleZ;
        obj->scaleX = obj->scaleZ;
        state->wobblePhase += frameTicks * 0x1613;
    } else if (state->mode == 2) {
    } else if (state->mode == 3) {
        obj->scaleZ -= D_800A3318 * state->baseScale;
        if (obj->scaleZ <= 0.0f) {
            state->mode = 0;
            obj->unk6E = 1;
            obj->scaleZ = 0.0f;
        }
        obj->scaleY = obj->scaleZ;
        obj->scaleX = obj->scaleZ;
    }
}
