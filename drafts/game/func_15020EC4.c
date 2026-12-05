// func_15020EC4 (src/game/game_49D30.c): stage 5: full=47 text=33 reloc=14 shape=18; CFG, frame 0xC8, saved set, spill slots and instruction count (563) match. Needs two levers: (1) TU-defined f32 D_800C3620[3] (.bss carve: [0]/[1] share one lui, [2] its own, reproduced only with the object defined in the TU), (2) own literal pool at 0x800969F0 = -9999.0f, 0.01f, 0.01f, 0.01f (C literals; -9999 is hoisted into fs2 across calls). Remaining text diff: in both zoom arms the target computes the PRE'd target address (lw 0(s3); addu a1,..,s4) BEFORE the CMD.set=set store; here any store in the arm (CMD.set, even a direct global sb) comes first, so t1/t2 and t3/t4 swap and the ring stays rotated through mode 3, kind 3, kind 5 and the loop tail. Tried without effect: set store at the join (z4: one store), before the if (z5), before zoom= (z3), declared Game49D30Event field store, TU-defined D_800C3600, sized/defined cutsceneTrackTargets, *(u8 *)&D_800C3671. Keys found: raw byte-offset target/key macros, early return, block-scoped color[3]/focus/anchor locals (.endb moves the PRE'd lbu D_800C3671), implicit int->float in height sums, mode-1 subscript key access, kind-2 call via local (no cfe temp), ORIG double sb of flags6F.
typedef struct D10KTrackKey {
    f32 pos[3];
    f32 rot[3];
    f32 scale[3];
    u8 pad24[0x10];
    f32 alpha;
    f32 height;
    f32 roll;
    f32 zoom;
} D10KTrackKey;

typedef struct D10KCameraTarget {
    u16 kind;
    u8 mode;
    s8 index;
    s16 height;
} D10KCameraTarget;

typedef struct D10KCameraCommand {
    s32 mode;
    s32 set;
    f32 fov;
    u8 padC[8];
    f32 position[3];
    f32 lookAt[3];
    f32 field2C;
    f32 field30;
    f32 field34;
} D10KCameraCommand;

typedef struct D10KPlacedObject {
    f32 rotation[3];
    u8 padC[4];
    s16 x, y, z;
    u8 pad16[0x16];
    f32 scale[3];
    u8 pad38[0x16];
    u8 field4E;
    u8 pad4F[0x20];
    u8 flags6F;
    u8 pad70[0x1A];
    u8 alpha;
} D10KPlacedObject;

typedef struct D10KActor {
    u8 pad0[0x14];
    f32 x, y, z;
} D10KActor;

#define D10K_KEY(set, i) ((D10KTrackKey *)(D_800C3958[set] + (i) * 0x44))
#define D10K_TARGET(set, i) ((D10KCameraTarget *)((u8 *)cutsceneTrackTargets[set] + (i) * 8))
#define D10K_CMD (*(D10KCameraCommand *)&D_800C3600)

f32 D_800C3620[3];
s32 func_15023264(s32, s32);
void func_15128CB0(void *);
void billboardQueuePushForCamera(s16, s16, s16, s32, s32, s32);

void func_15020EC4(s32 set) {
    s32 i;
    s32 pass;
    u8 *camera;
    f32 roll;
    f32 zoom;
    s32 alpha;
    D10KActor *actor;
    D10KPlacedObject *object;

    if (D_800C35EA[set] != 1) {
        return;
    }
    cutsceneTrackedActorsOnly = 0;
    if (cutsceneCameraTrack == 0xFF) {
        cutsceneCameraTrack = func_15023264(set, cutsceneTime[set]);
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < cutsceneTrackCount[set]; i++) {
            if (D_800C35D0[set][i] == 0 || cutsceneTrackKeyCounts[set][i] == 0) {
                continue;
            }
            if (pass == 0) {
                if (D10K_TARGET(set, i)->kind == 1) {
                    continue;
                }
            } else {
                if (D10K_TARGET(set, i)->kind != 1) {
                    continue;
                }
            }
            if (D10K_TARGET(set, i)->kind == 1) {
                camera = cameras;
                if (i != cutsceneCameraTrack) {
                    continue;
                }
                if (!(*(s32 *)(camera + 0x2C) & 0x40000)) {
                    if ((u8)D_800C3671 == 0) {
                        cameraQueueCommand(camera, 5, set);
                    }
                    func_15128CB0(camera);
                }
                if (D10K_KEY(set, i)->alpha == -9999.0f) {
                    D10K_CMD.fov = 0.0f;
                } else {
                    D10K_KEY(set, i)->alpha = (D10K_KEY(set, i)->alpha < -20.0f) ? -20.0f
                                            : ((D10K_KEY(set, i)->alpha > 40.0f) ? 40.0f : D10K_KEY(set, i)->alpha);
                    D10K_CMD.fov = D10K_KEY(set, i)->alpha;
                }
                if (D10K_KEY(set, i)->roll == -9999.0f) {
                    roll = 0.0f;
                } else {
                    D10K_KEY(set, i)->roll = (D10K_KEY(set, i)->roll < -20.0f) ? -20.0f
                                            : ((D10K_KEY(set, i)->roll > 40.0f) ? 40.0f : D10K_KEY(set, i)->roll);
                    roll = D10K_KEY(set, i)->roll;
                }
                if (D10K_KEY(set, i)->zoom == -9999.0f) {
                    zoom = 0.0f;
                    D10K_CMD.set = set;
                } else {
                    D10K_KEY(set, i)->zoom = (D10K_KEY(set, i)->zoom < -20.0f) ? -20.0f
                                            : ((D10K_KEY(set, i)->zoom > 40.0f) ? 40.0f : D10K_KEY(set, i)->zoom);
                    zoom = D10K_KEY(set, i)->zoom;
                    D10K_CMD.set = set;
                }
                D10K_CMD.position[0] = D10K_KEY(set, i)->pos[0];
                D10K_CMD.position[1] = D10K_KEY(set, i)->pos[1];
                D10K_CMD.position[2] = D10K_KEY(set, i)->pos[2];
                if (D10K_TARGET(set, i)->mode == 1) {
                    D10K_CMD.mode = 0;
                    D10K_CMD.lookAt[0] = ((D10KTrackKey *)D_800C3958[set])[D10K_TARGET(set, i)->index].pos[0];
                    D10K_CMD.lookAt[1] = (((D10KTrackKey *)D_800C3958[set])[D10K_TARGET(set, i)->index].pos[1] + D10K_TARGET(set, i)->height) + D10K_KEY(set, i)->height;
                    D10K_CMD.lookAt[2] = ((D10KTrackKey *)D_800C3958[set])[D10K_TARGET(set, i)->index].pos[2];
                    D10K_CMD.field2C = -D10K_KEY(set, i)->rot[2];
                    D10K_CMD.field30 = roll;
                    D10K_CMD.field34 = zoom;
                } else if (D10K_TARGET(set, i)->mode == 2) {
                    D10KActor *focus;

                    focus = findActorByUniqueId(D10K_TARGET(set, i)->index);
                    if (focus == NULL) {
                        continue;
                    }
                    D10K_CMD.mode = 0;
                    D_800C3620[0] = focus->x;
                    D_800C3620[1] = (focus->y + D10K_TARGET(set, i)->height) + D10K_KEY(set, i)->height;
                    D_800C3620[2] = focus->z;
                    D10K_CMD.field2C = -D10K_KEY(set, i)->rot[2];
                    D10K_CMD.field30 = roll;
                    D10K_CMD.field34 = zoom;
                } else if (D10K_TARGET(set, i)->mode == 3) {
                    D10KPlacedObject *anchor;

                    anchor = placedObjectFindById(D10K_TARGET(set, i)->index);
                    if (anchor == NULL) {
                        continue;
                    }
                    D10K_CMD.mode = 0;
                    D_800C3620[0] = anchor->x;
                    D_800C3620[1] = (D10K_TARGET(set, i)->height + anchor->y) + D10K_KEY(set, i)->height;
                    D_800C3620[2] = anchor->z;
                    D10K_CMD.field2C = -D10K_KEY(set, i)->rot[2];
                    D10K_CMD.field30 = roll;
                    D10K_CMD.field34 = zoom;
                } else if (D10K_TARGET(set, i)->mode == 0) {
                    D10K_CMD.mode = 1;
                    D10K_CMD.lookAt[0] = -D10K_KEY(set, i)->rot[2];
                    D10K_CMD.lookAt[1] = D10K_KEY(set, i)->rot[0];
                    D10K_CMD.lookAt[2] = D10K_KEY(set, i)->rot[1];
                    D10K_CMD.position[1] += D10K_KEY(set, i)->height;
                    D10K_CMD.field2C = roll;
                    D10K_CMD.field30 = zoom;
                }
                if ((u8)D_800C3671 == 0) {
                    cameraQueueCommand(camera, 7, &D_800C3600);
                }
            } else if (D10K_TARGET(set, i)->kind == 3) {
                object = placedObjectFindById(D10K_TARGET(set, i)->mode);
                if (object == NULL) {
                    continue;
                }
                object->field4E = 0;
                object->flags6F &= ~0x80;
                object->flags6F |= 0; // ORIG: second store of the cleared byte (sb t0,0x6F(v0) twice at 0x15021498)
                object->x = D10K_KEY(set, i)->pos[0];
                object->y = D10K_KEY(set, i)->pos[1] + D10K_KEY(set, i)->height;
                object->z = D10K_KEY(set, i)->pos[2];
                object->rotation[0] = D10K_KEY(set, i)->rot[0];
                object->rotation[1] = D10K_KEY(set, i)->rot[1];
                object->rotation[2] = D10K_KEY(set, i)->rot[2];
                if (D10K_KEY(set, i)->scale[0] != -9999.0f) {
                    object->scale[0] = D10K_KEY(set, i)->scale[0] * 0.01f;
                }
                if (D10K_KEY(set, i)->scale[1] != -9999.0f) {
                    object->scale[1] = D10K_KEY(set, i)->scale[1] * 0.01f;
                }
                if (D10K_KEY(set, i)->scale[2] != -9999.0f) {
                    object->scale[2] = D10K_KEY(set, i)->scale[2] * 0.01f;
                }
                alpha = D10K_KEY(set, i)->alpha;
                if (alpha > 0xFF) {
                    object->alpha = 0xFF;
                } else if (alpha < 0) {
                    object->alpha = 0;
                } else {
                    object->alpha = alpha;
                }
            } else if (D10K_TARGET(set, i)->kind == 2) {
                actor = findActorByUniqueId(D10K_TARGET(set, i)->mode);
                cutsceneApplyTrackToActor(actor, set, i);
            } else if (D10K_TARGET(set, i)->kind == 4) {
                s32 color[3];

                color[0] = D10K_TARGET(set, i)->mode;
                color[1] = D10K_TARGET(set, i)->mode;
                color[2] = D10K_TARGET(set, i)->mode;
            } else if (D10K_TARGET(set, i)->kind == 5) {
                if (D10K_KEY(set, i)->alpha >= 1.0f) {
                    billboardQueuePushForCamera(D10K_KEY(set, i)->pos[0], D10K_KEY(set, i)->pos[1],
                                                D10K_KEY(set, i)->pos[2], 0, D10K_KEY(set, i)->scale[0],
                                                D10K_KEY(set, i)->scale[1]);
                }
            }
        }
    }
    cutsceneTrackedActorsOnly = 1;
}
