// func_15101378 (src/game/game_12E540.c): stage 6 (parked NON_MATCHING in D9B copy): full=63 text=63 reloc=0 shape=11; frame 0xF0, s0, CFG and instruction count match. Remaining: mode colours a0 where the target has a1, which shifts the sub-pointer (a0 vs v1), quad/node4 copies (a0 vs v1), effects[1]/[4] loads (v1 vs v0), -2 constant (a2 vs a1), and leaves the hit->mode copy as reload-into-mode plus a delay-slot move instead of the target's 'move a1,v1; b; nop' join; the owned spill temp is 0x58 vs 0x5C. Fixed: hit as a separate u8 (spilled across vec3Length), block-scoped inv/node3 (Q1650 b-delay fill), unk58 before flags in effects[3], data/link pointer locals (addiu per arm). Tried without effect: mode u8/u16/s16/u32/param, decl-order permutations, hit=0 hoists, shared node var, nested-if src pointer, permuter 600s.
/* D9B view of Game12E540Owned / Game12E540Owner with the fields func_15101378 reads. */
typedef struct D9BOwned {
    /* 0x00 */ struct D9BActor *actor;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 pad05[3];
    /* 0x08 */ Vec3f unk08;
    /* 0x14 */ Vec3f unk14;
    /* 0x20 */ u8 matrixIndex;
    /* 0x21 */ u8 pad21[2];
    /* 0x23 */ u8 unk23;
    /* 0x24 */ void *effects[5];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ u8 pad3C[8];
    /* 0x44 */ f32 unk44;
    /* 0x48 */ u8 pad48[0x48];
    /* 0x90 */ u16 soundHandle;
} D9BOwned;

typedef struct D9BOwner {
    /* 0x000 */ u8 pad00[0x34];
    /* 0x034 */ Vec3f unk34;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0xC4];
    /* 0x110 */ D9BOwned owned;
} D9BOwner;

/* 18 bytes copied whole (2-byte aligned). */
typedef struct D9BSurface {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u8 unk02[0x10];
} D9BSurface;

typedef struct D9BActorSub {
    /* 0x000 */ u8 pad00[0xB4];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ Vec3f unkB8;
    /* 0x0C4 */ u8 padC4[0x24];
    /* 0x0E8 */ Vec3f unkE8;
    /* 0x0F4 */ D9BSurface unkF4;
    /* 0x106 */ u8 pad106[3];
    /* 0x109 */ u8 unk109;
} D9BActorSub;

typedef struct D9BActor {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ u8 pad04[0x37];
    /* 0x03B */ u8 unk3B;
    /* 0x03C */ u8 pad3C[0x38];
    /* 0x074 */ u8 unk74;
    /* 0x075 */ u8 pad75[0x15F];
    /* 0x1D4 */ u8 *matrices;
    /* 0x1D8 */ u8 pad1D8[0x144];
    /* 0x31C */ D9BActorSub *unk31C;
} D9BActor;

typedef struct D9BOwnerLink {
    /* 0x00 */ D9BOwner *owner;
    /* 0x04 */ u8 flags;
} D9BOwnerLink;

/* owner->owned.effects[1] */
typedef struct D9BQuadData {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad01;
    /* 0x02 */ D9BSurface surface;
} D9BQuadData;

typedef struct D9BQuadNode {
    /* 0x000 */ u8 pad00[0x34];
    /* 0x034 */ Vec3f unk34;
    /* 0x040 */ u8 pad40[0xD0];
    /* 0x110 */ D9BQuadData data;
} D9BQuadNode;

/* owner->owned.effects[2] */
typedef struct D9BLightData {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 pad0A[4];
    /* 0x0E */ s16 x;
    /* 0x10 */ s16 y;
    /* 0x12 */ s16 z;
} D9BLightData;

typedef struct D9BLightNode {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ D9BLightData *data;
} D9BLightNode;

/* owner->owned.effects[0] */
typedef struct D9BNode0 {
    /* 0x000 */ u8 pad00[0x38];
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0x5C];
    /* 0x0A8 */ f32 unkA8;
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ u8 padB0[0x20];
    /* 0x0D0 */ D9BOwnerLink link;
} D9BNode0;

/* owner->owned.effects[3] */
typedef struct D9BNode3 {
    /* 0x000 */ u8 pad00[0x34];
    /* 0x034 */ Vec3f unk34;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0xC];
    /* 0x058 */ s32 unk58;
    /* 0x05C */ u8 pad5C[0x114];
    /* 0x170 */ D9BOwnerLink link;
} D9BNode3;

/* owner->owned.effects[4] */
typedef struct D9BNode4 {
    /* 0x000 */ u8 pad00[0x40];
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0x5C];
    /* 0x0A8 */ D9BOwnerLink link;
} D9BNode4;

extern u8 D_800C35EA;
void matrixTransformOffset(f32 *, f32 *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 func_15101378(D9BOwner *owner) {
    s8 result;
    s32 pad1;
    D9BActor *actor;
    u8 hit;
    D9BSurface surface;
    Vec3f delta;
    u8 active;
    s32 matrix;
    Vec3f offset;
    u8 surfaceKind[4];
    D9BOwned *owned;
    D9BQuadNode *quad;
    D9BNode4 *node4;
    D9BLightNode *light;
    D9BNode0 *node0;
    D9BQuadData *data;
    D9BOwnerLink *link;
    s32 mode;
    s32 pad2[10];

    result = 1;
    owned = &owner->owned;
    actor = owned->actor;
    if (actor->unk00 == 0 || actor->unk3B != owned->unk04) {
        result = 0;
    } else {
        active = 1;
        if (actor->matrices != NULL && (D_800C35EA != 1 || (actor->unk74 & 0xF) != 0xF)) {
            matrix = (s32)(actor->matrices + (owned->matrixIndex << 6));
            matrixTransformOffset(&owned->unk08.x, &owner->unk34.x, matrix);
            if (owned->unk23 & 2) {
                mode = actor->unk31C->unk109;
                if (mode != 0) {
                    owner->unk40 = actor->unk31C->unkB8;
                    owned->unk44 = actor->unk31C->unkB4;
                    surface = actor->unk31C->unkF4;
                    delta.x = owner->unk40.x - owner->unk34.x;
                    delta.y = owner->unk40.y - owner->unk34.y;
                    delta.z = owner->unk40.z - owner->unk34.z;
                } else {
                    active = 0;
                    mode = 2;
                    owned->unk44 = 2000.0f;
                    delta.x = actor->unk31C->unkE8.x * 2000.0f;
                    delta.y = actor->unk31C->unkE8.y * 2000.0f;
                    delta.z = actor->unk31C->unkE8.z * 2000.0f;
                    owner->unk40.x = owner->unk34.x + delta.x;
                    owner->unk40.y = owner->unk34.y + delta.y;
                    owner->unk40.z = owner->unk34.z + delta.z;
                }
            } else {
                matrixTransformOffset(&owned->unk14.x, &offset.x, matrix);
                offset.x -= owner->unk34.x;
                offset.y -= owner->unk34.y;
                offset.z -= owner->unk34.z;
                if (func_150AC9C0(owner->unk34.x, owner->unk34.y, owner->unk34.z, offset.x, offset.y, offset.z,
                                  surfaceKind, &surface.unk00, &owner->unk40.x, &owner->unk40.y, &owner->unk40.z,
                                  NULL, NULL, NULL, 0.0f) != 0) {
                    delta.x = owner->unk40.x - owner->unk34.x;
                    delta.y = owner->unk40.y - owner->unk34.y;
                    delta.z = owner->unk40.z - owner->unk34.z;
                    hit = 1;
                    owned->unk44 = vec3Length(&delta);
                } else {
                    hit = 0;
                }
                mode = hit;
            }
        } else {
            mode = 0;
        }
        if (mode != 0) {
            owned->unk23 |= 1;
            if (owned->effects[1] != NULL) {
                quad = owned->effects[1];
                data = &quad->data;
                if (mode == 1 && active) {
                    if (owned->unk44 > 40.0f) {
                        f32 inv = 1.0f / owned->unk44;

                        quad->unk34.x = owner->unk40.x - delta.x * inv * 20.0f;
                        quad->unk34.y = owner->unk40.y - delta.y * inv * 20.0f;
                        quad->unk34.z = owner->unk40.z - delta.z * inv * 20.0f;
                    } else {
                        quad->unk34 = owner->unk40;
                    }
                    data->surface = surface;
                    data->flags |= 1;
                } else {
                    data->flags &= ~1;
                }
            }
            if (owned->effects[4] != NULL) {
                node4 = owned->effects[4];
                link = &node4->link;
                if ((mode == 2 || mode == 3) && active) {
                    node4->unk40 = owner->unk40;
                    link->flags |= 1;
                } else {
                    link->flags &= ~1;
                }
            }
            if (owned->effects[2] != NULL) {
                light = owned->effects[2];
                light->data->x = owner->unk40.x;
                light->data->y = owner->unk40.y;
                light->data->z = owner->unk40.z;
                if (active) {
                    light->data->unk09 = 0;
                } else {
                    light->data->unk09 = 1;
                }
            }
            if (owned->effects[0] != NULL) {
                node0 = owned->effects[0];
                node0->unk40 = owner->unk34;
                node0->unk38 = node0->unkA8 * owned->unk38;
                node0->unk3C = node0->unkAC * owned->unk38;
                node0->link.flags |= 1;
            }
            if (owned->effects[3] != NULL) {
                D9BNode3 *node3 = owned->effects[3];

                node3->unk34 = owner->unk34;
                node3->unk40 = owner->unk40;
                node3->unk58 &= ~4;
                node3->link.flags |= 1;
            }
        } else {
            owned->unk23 &= ~1;
            if (owned->effects[1] != NULL) {
                ((D9BQuadNode *)owned->effects[1])->data.flags &= ~1;
            }
            if (owned->effects[2] != NULL) {
                ((D9BLightNode *)owned->effects[2])->data->unk09 = 1;
            }
            if (owned->effects[0] != NULL) {
                ((D9BNode0 *)owned->effects[0])->link.flags &= ~1;
            }
            if (owned->effects[3] != NULL) {
                ((D9BNode3 *)owned->effects[3])->link.flags &= ~1;
            }
            if (owned->effects[4] != NULL) {
                ((D9BNode4 *)owned->effects[4])->link.flags &= ~1;
            }
        }
    }
    return result;
}
