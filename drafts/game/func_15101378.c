// func_15101378 (src/game/game_12E540.c): stage 3 (D9G): full=41 text=41 reloc=0 shape=3 (408 vs 409 insns; frame 0xF0, s0, every stack home incl. owned spill 0x5C match). Derived rules: (1) the target's 'hit' (u8 home 0xE3) and 'mode' are ONE u8 variable: uopt colours the u8 var v1 and the CSE'd ucvt(mode) conversion (used by every later mode test) a1; the var live in the &2 block forbids v1 for actor->unk31C, giving sub=a0/mode=a1 there, and the ucvt item is a coloured temp that adds the third temp slot (named words = 144 bytes: pad2[9]); D9B's separate s32 mode + u8 hit cannot colour sub/mode. (2) join: ugen emits '$L: .endb; move a1,v1; b' because uopt inserts the PRE'd ucvt at the end of the raycast-join block after the found-scope .endb; target has 'move a1,v1; .endb; b; nop' = the scope must close after the &2 if/else join (scope around the whole &2 if/else), but every such scope tried (found/matrix declared in the outer then-arm) raises the u8 var's adjsave 2.33->3.0 above actor (var v0, actor v1). (3) remaining colour diff: effects[1]/[4] loads take v0 (target v1) so quad/node4 copies get v1 (target a0) and -2 a0 (target a2): needs v0 forbidden in the E1/E4 blocks; deadsweep reaches 19 only with two dead D_800C35EA reads after quad=/node4= (FAKE, early-bit candidate), no natural candidate found (tried: shared effect var (copies vanish), mode==0 path via typed locals, no data/link locals, mode u8/s16/u16/u32 x 3 &2 forms, hit=0 before/after call, inline 1/len).
/* D9G view of Game12E540Owned / Game12E540Owner with the fields func_15101378 reads. */
typedef struct D9GOwned {
    /* 0x00 */ struct D9GActor *actor;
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
} D9GOwned;

typedef struct D9GOwner {
    /* 0x000 */ u8 pad00[0x34];
    /* 0x034 */ Vec3f unk34;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0xC4];
    /* 0x110 */ D9GOwned owned;
} D9GOwner;

/* 18 bytes copied whole (2-byte aligned). */
typedef struct D9GSurface {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ u8 unk02[0x10];
} D9GSurface;

typedef struct D9GActorSub {
    /* 0x000 */ u8 pad00[0xB4];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ Vec3f unkB8;
    /* 0x0C4 */ u8 padC4[0x24];
    /* 0x0E8 */ Vec3f unkE8;
    /* 0x0F4 */ D9GSurface unkF4;
    /* 0x106 */ u8 pad106[3];
    /* 0x109 */ u8 unk109;
} D9GActorSub;

typedef struct D9GActor {
    /* 0x000 */ s32 unk00;
    /* 0x004 */ u8 pad04[0x37];
    /* 0x03B */ u8 unk3B;
    /* 0x03C */ u8 pad3C[0x38];
    /* 0x074 */ u8 unk74;
    /* 0x075 */ u8 pad75[0x15F];
    /* 0x1D4 */ u8 *matrices;
    /* 0x1D8 */ u8 pad1D8[0x144];
    /* 0x31C */ D9GActorSub *unk31C;
} D9GActor;

typedef struct D9GOwnerLink {
    /* 0x00 */ D9GOwner *owner;
    /* 0x04 */ u8 flags;
} D9GOwnerLink;

/* owner->owned.effects[1] */
typedef struct D9GQuadData {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad01;
    /* 0x02 */ D9GSurface surface;
} D9GQuadData;

typedef struct D9GQuadNode {
    /* 0x000 */ u8 pad00[0x34];
    /* 0x034 */ Vec3f unk34;
    /* 0x040 */ u8 pad40[0xD0];
    /* 0x110 */ D9GQuadData data;
} D9GQuadNode;

/* owner->owned.effects[2] */
typedef struct D9GLightData {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 pad0A[4];
    /* 0x0E */ s16 x;
    /* 0x10 */ s16 y;
    /* 0x12 */ s16 z;
} D9GLightData;

typedef struct D9GLightNode {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ D9GLightData *data;
} D9GLightNode;

/* owner->owned.effects[0] */
typedef struct D9GNode0 {
    /* 0x000 */ u8 pad00[0x38];
    /* 0x038 */ f32 unk38;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0x5C];
    /* 0x0A8 */ f32 unkA8;
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ u8 padB0[0x20];
    /* 0x0D0 */ D9GOwnerLink link;
} D9GNode0;

/* owner->owned.effects[3] */
typedef struct D9GNode3 {
    /* 0x000 */ u8 pad00[0x34];
    /* 0x034 */ Vec3f unk34;
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0xC];
    /* 0x058 */ s32 unk58;
    /* 0x05C */ u8 pad5C[0x114];
    /* 0x170 */ D9GOwnerLink link;
} D9GNode3;

/* owner->owned.effects[4] */
typedef struct D9GNode4 {
    /* 0x000 */ u8 pad00[0x40];
    /* 0x040 */ Vec3f unk40;
    /* 0x04C */ u8 pad4C[0x5C];
    /* 0x0A8 */ D9GOwnerLink link;
} D9GNode4;

extern u8 D_800C35EA;
void matrixTransformOffset(f32 *, f32 *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 func_15101378(D9GOwner *owner) {
    s8 result;
    s32 pad1;
    D9GActor *actor;
    u8 mode;
    D9GSurface surface;
    Vec3f delta;
    u8 active;
    s32 matrix;
    Vec3f offset;
    u8 surfaceKind[4];
    D9GOwned *owned;
    D9GQuadNode *quad;
    D9GNode4 *node4;
    D9GLightNode *light;
    D9GNode0 *node0;
    D9GQuadData *data;
    D9GOwnerLink *link;
    s32 pad2[9];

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
                s32 found;

                matrixTransformOffset(&owned->unk14.x, &offset.x, matrix);
                offset.x -= owner->unk34.x;
                offset.y -= owner->unk34.y;
                offset.z -= owner->unk34.z;
                found = func_150AC9C0(owner->unk34.x, owner->unk34.y, owner->unk34.z, offset.x, offset.y, offset.z,
                                      surfaceKind, &surface.unk00, &owner->unk40.x, &owner->unk40.y, &owner->unk40.z,
                                      NULL, NULL, NULL, 0.0f);
                if (found != 0) {
                    delta.x = owner->unk40.x - owner->unk34.x;
                    delta.y = owner->unk40.y - owner->unk34.y;
                    delta.z = owner->unk40.z - owner->unk34.z;
                    mode = 1;
                    owned->unk44 = vec3Length(&delta);
                } else {
                    mode = 0;
                }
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
                D9GNode3 *node3 = owned->effects[3];

                node3->unk34 = owner->unk34;
                node3->unk40 = owner->unk40;
                node3->unk58 &= ~4;
                node3->link.flags |= 1;
            }
        } else {
            owned->unk23 &= ~1;
            if (owned->effects[1] != NULL) {
                ((D9GQuadNode *)owned->effects[1])->data.flags &= ~1;
            }
            if (owned->effects[2] != NULL) {
                ((D9GLightNode *)owned->effects[2])->data->unk09 = 1;
            }
            if (owned->effects[0] != NULL) {
                ((D9GNode0 *)owned->effects[0])->link.flags &= ~1;
            }
            if (owned->effects[3] != NULL) {
                ((D9GNode3 *)owned->effects[3])->link.flags &= ~1;
            }
            if (owned->effects[4] != NULL) {
                ((D9GNode4 *)owned->effects[4])->link.flags &= ~1;
            }
        }
    }
    return result;
}
