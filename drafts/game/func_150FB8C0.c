// func_150FB8C0 (src/game/game_128D70.c): stage 6: full=377 text=339 reloc=0 shape=0 (deadsweep); whole-file fdiff: same 683 insns, frame 0x1C8, every instruction identical except $t register names (and 2 as1 tie swaps they cause): ugen's initial int scratch queue is [t9,t3,t7,t8,t5,t4,t6] where the target's is [t4,t6,t9,t7,t8,t5,t3]. Levers that fixed shape: dx/dy/dz/t named f32 locals (frame 0x134-0x143), plane assigned before the edge subtractions, block-local vec3Cross prototype in the attached arm (Q1836 scope, puts the a3 reload after .endb), sign ternary written right of the product. Prototype in file changed to (void *, u8, f32, u8, u8, s32). Ring start moved with param types (arg1/arg2/arg4 s32 variants), not with brace style, early-return shape, a preceding function or end-of-function dead reads.
typedef struct D10MPlayer {
    u8 pad0[0x23D];
    u8 index;
} D10MPlayer;

typedef struct D10MState {
    u8 pad0[0x130];
    Vec3f normal;
    Vec3f point;
    u8 pad148[0x4F];
    u8 attached;
} D10MState;

typedef struct D10MActor {
    s32 field0;
    u8 type;
    u8 pad5[0x6F];
    u8 flags74;
    u8 pad75[0x15F];
    s32 matrix;
    u8 pad1D8[0x140];
    D10MPlayer *player;
    D10MState *state;
} D10MActor;

typedef struct D10MRect {
    f32 x, y;
    f32 width, height;
    u8 kind, pad11;
    s16 lifetime;
    u16 flags;
    s16 field16, field18;
    u8 field1A, field1B, field1C, field1D, field1E;
    u8 field1F, field20, field21, field22, field23;
    s32 field24, field28, field2C, field30;
    s32 field34, field38, field3C;
    u8 field40, field41, pad42[2], field44, pad45[3];
    f32 scaleX, scaleY, offsetX, offsetY;
} D10MRect;

typedef struct D10MMessage {
    u8 index;
    u8 pad1[3];
    D10MPlayer *player;
} D10MMessage;

s32 *findFirstActiveOwnedActor(s32);
void matrixTransformOffsets(f32 **, f32 **, s32, s32);
f32 randomUnitFloat(void);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
s32 lightEffectCreate(GameLightDescriptor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void func_1515572C(D10MMessage *, u8);
extern u8 D_800A1DD0[];
extern Vec3f D_800A1DD4[];
extern Vec3f D_800A1DEC[];
extern Vec3f D_800A1E04[];
extern Vec3f D_800A1E1C[];
extern u8 D_800A1E34[];
extern Vec3f D_800A1E38[];
extern Vec3f D_800A1E50[];
extern Vec3f D_800A1E68[];
extern Vec3f D_800A1E80[];
extern f32 D_800A1E98, D_800A1E9C, D_800A1EA0, D_800A1EA4, D_800A1EA8, D_800A1EAC;
extern s32 currentLevel;
extern u8 multiplayerActive;

void func_150FB8C0(void *arg0, u8 arg1, f32 arg2, u8 arg3, u8 arg4, s32 arg5) {
    D10MActor *actor;
    u8 attached;
    Vec3f position;
    Vec3f offset;
    Vec3f hit;
    Vec3f normal;
    Vec3f edgeA;
    Vec3f edgeB;
    f32 *sources[3];
    f32 *targets[3];
    s32 matrix;
    Vec3f local;
    Vec3f cross;
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3f *plane;
    u8 mask;
    s8 kind;
    GameLightDescriptor light;
    s32 lightPos[3];
    f32 values[2];
    u8 mask2;
    D10MRect rect;
    D10MMessage message;

    if (arg0 == NULL || arg1 < 0 || arg1 >= 2) {
        return;
    }
    if (arg3 != 0) {
        actor = NULL;
        attached = 0;
    } else {
        actor = (D10MActor *)findFirstActiveOwnedActor((s32)arg0);
        if (actor == NULL) {
            return;
        }
        if (actor->state == NULL) {
            return;
        }
        if (actor->state->attached != 0) {
            attached = 1;
        } else {
            attached = 0;
        }
    }
    if (((D10MActor *)arg0)->matrix == 0) {
        return;
    }
    if (((D10MActor *)arg0)->type == 0x23) {
        sources[0] = &D_800A1E38[arg1].x;
        sources[1] = attached ? &D_800A1E68[arg1].x : &D_800A1E50[arg1].x;
        sources[2] = &D_800A1E80[arg1].x;
        matrix = (D_800A1E34[arg1] << 6) + ((D10MActor *)arg0)->matrix;
    } else {
        local.x = (13.0f - (1.0f + randomUnitFloat() * 6.0f)) * (arg1 ? -1 : 1);
        local.y = D_800A1DEC[arg1].y;
        local.z = D_800A1DEC[arg1].z;
        sources[0] = &D_800A1DD4[arg1].x;
        sources[1] = attached ? &D_800A1E04[arg1].x : &local.x;
        sources[2] = &D_800A1E1C[arg1].x;
        matrix = (D_800A1DD0[arg1] << 6) + ((D10MActor *)arg0)->matrix;
    }
    targets[0] = &position.x;
    targets[1] = attached ? &edgeA.x : &offset.x;
    targets[2] = &edgeB.x;
    matrixTransformOffsets(sources, targets, matrix, attached ? 3 : 2);
    if (attached) {
        void vec3Cross(void *, void *, void *);

        plane = &actor->state->point;
        edgeA.x -= position.x;
        edgeA.y -= position.y;
        edgeA.z -= position.z;
        edgeB.x -= position.x;
        edgeB.y -= position.y;
        edgeB.z -= position.z;
        vec3Cross(&edgeA, &edgeB, &cross);
        dx = position.x - plane->x;
        dy = position.y - plane->y;
        dz = position.z - plane->z;
        t = (cross.x * dx + cross.y * dy + cross.z * dz) /
            (cross.x * actor->state->normal.x + cross.y * actor->state->normal.y +
             cross.z * actor->state->normal.z);
        hit.x = plane->x + t * actor->state->normal.x;
        hit.y = plane->y + t * actor->state->normal.y;
        hit.z = plane->z + t * actor->state->normal.z;
        normal.x = actor->state->normal.x;
        normal.y = actor->state->normal.y;
        normal.z = actor->state->normal.z;
    } else {
        offset.x -= position.x;
        offset.y -= position.y;
        offset.z -= position.z;
    }
    if (!attached || actor->player == NULL) {
        mask = 0xFF;
    } else {
        mask = ~(1 << actor->player->index);
    }
    if (currentLevel == 0x34 || currentLevel == 0x26) {
        kind = 5;
    } else {
        kind = 4;
    }
    func_151C229C(&position, attached ? NULL : &offset, attached ? (s32)&hit : 0,
                  attached ? &normal : NULL, attached ? 1 : 0, 0, 252.0f, D_800A1E98,
                  randomUnitFloat() * 20.0f + 75.0f, randomUnitFloat() * 250.0f + 502.0f, 50.0f,
                  randomU32() % 31 + 0xE1, actor ? (void *)actor : arg0, 1, 1,
                  multiplayerActive ? 0 : 1, 0x32, 0, 1, kind, 0x2C, arg2, mask, 0, 0, arg4, arg5);
    if ((((D10MActor *)arg0)->flags74 & 0xF) != 0xF) {
        if ((randomU32() & 7) == 0) {
            light.flags = 3;
            light.updateIndex = -1;
            light.lifetime = randomU32() % 5 + 4;
            light.typeIndex = 0;
            lightPos[0] = position.x;
            lightPos[1] = position.y;
            lightPos[2] = position.z;
            lightEffectCreate(&light, lightPos, randomU32() % 31 + 0x46, 0xFF, 0xFF, 0xFF, 0xFF,
                              0, 0, arg4, arg5);
        }
        if ((randomU32() & 1) == 0) {
            values[1] = randomUnitFloat() * D_800A1E9C + D_800A1EA0;
            values[0] = randomUnitFloat() * D_800A1EA4 + D_800A1EA8;
            if (!attached || actor->player == NULL) {
                mask2 = 0xFF;
            } else {
                mask2 = ~(1 << actor->player->index);
            }
            func_15102B38(arg0,
                          ((D10MActor *)arg0)->type == 0x23 ? D_800A1E34[arg1] : D_800A1DD0[arg1],
                          ((D10MActor *)arg0)->type == 0x23 ? &D_800A1E38[arg1] : &D_800A1DD4[arg1],
                          ((D10MActor *)arg0)->type == 0x23 ? &D_800A1E50[arg1] : &D_800A1DEC[arg1],
                          values, randomU32() % 3 + 4, randomU32() % 101 + 0x9B,
                          randomUnitFloat() * 1012.0f + D_800A1EAC, (s32)&position, mask2, 0, -1,
                          arg4, arg5);
        }
    }
    if (attached && actor->player != NULL) {
        rect.x = arg1 ? -59.0f : 59.0f;
        rect.y = 68.0f;
        rect.width = randomUnitFloat() * 20.0f + 40.0f;
        rect.height = randomUnitFloat() * 20.0f + 80.0f;
        rect.kind = 0x80;
        rect.lifetime = (randomU32() & 3) + 5;
        rect.flags = (arg1 ? 2 : 0) | 0x39;
        rect.field16 = 3;
        rect.field18 = 0x55;
        rect.field1A = 0;
        rect.field1B = 0xFF;
        rect.field1C = 0xFF;
        rect.field1D = 0xFF;
        rect.field1E = randomU32() % 56 + 0xC8;
        rect.field1F = 0xFF;
        rect.field20 = 0xFF;
        rect.field21 = 0xFF;
        rect.field22 = 0xFF;
        rect.field23 = 0xFF;
        rect.field24 = 0;
        rect.field28 = 0x200004;
        rect.field2C = 0x1F0601;
        rect.field30 = 3;
        rect.field34 = 0x22;
        rect.field38 = 0x80;
        rect.field3C = 0x20;
        rect.field40 = 0;
        rect.field41 = 7;
        rect.field44 = actor->player->index;
        func_1515548C(&rect, 0, 0, 0, 0, 0, arg5);
        message.index = arg1;
        message.player = actor->player;
        func_1515572C(&message, 0x37);
    }
}
