// func_15020EC4 (src/game/game_49D30.c): stage 6 TEXT-IDENTICAL on the honest carve (D10U, base 3f50b85a; copy .scratch/D10U/game_49D30.c): full=18 text=0 reloc=18 shape=18, reloc = lever names only (D_800C3600+0x20/0x24/0x28 for D_800C3620/24/28, own .rodata for D_800969F0..FC); all 57 functions resolve identical. Levers: the TU defines its whole cutscene .bss 0x800C3510:0x800C3D50 (78 objects, 0x840; .scratch/D10U/c49d30bss_cfg.py, evidence .scratch/D10U/game_49d30_bss.md) with D_800C3600 a 0x38-byte Game49D30CameraCommand; literal pool .rodata.49d30_18 at 0x800969F0 (.scratch/D10U/c49d30rodata_cfg.py = W10P's rodata edits). Plain member stores D_800C3600.orientation[k] reproduce the target's mixed addressing: uopt folds modes 2/3's look-at stores (after findActorByUniqueId/placedObjectFindById) to lui/%lo(D_800C3600+0x20..0x28) while every other store uses $s2, and as1 shares one lui for +0x20/+0x24 because the TU defines the record (the D10P sub-object f32 D_800C3620[3] was a stand-in). The 2 dead-if FAKEs are still needed: without both, t1/t2 swap between the set reload and the targets[set] base load in the zoom arms (D10P's PRE rule); without one, a wider s5/s6 + v0/v1 shift
/* Needs the whole cutscene .bss carve of .scratch/D10U/game_49D30.c (78 definitions in address order at the top
 * of the file, D_800C3600 among them; .game_bss_49d30 0x800C3510 size 0x840) and the literal pool range
 * .rodata.49d30_18 at 0x800969F0 (.scratch/D10U/c49d30bss_cfg.py, c49d30rodata_cfg.py). */
/* The camera command record passed with cameraQueueCommand commands 7, 8 and 0xA. */
typedef struct Game49D30CameraCommand {
    s32 useAngles;      /* 0x00: 1: orientation[0..2] are angles; 0: a look-at point */
    s32 set;            /* 0x04 */
    f32 fov;            /* 0x08 */
    f32 fieldC;         /* 0x0C: commands 8 and 0xA */
    s32 field10;        /* 0x10: command 0xA */
    f32 position[3];    /* 0x14 */
    f32 orientation[6]; /* 0x20: angles or a look-at point, then the roll/zoom parameters */
} Game49D30CameraCommand;

Game49D30CameraCommand D_800C3600;

typedef struct D10UTrackKey {
    f32 pos[3];
    f32 rot[3];
    f32 scale[3];
    u8 pad24[0x10];
    f32 alpha;
    f32 height;
    f32 roll;
    f32 zoom;
} D10UTrackKey;

typedef struct D10UCameraTarget {
    u16 kind;
    u8 mode;
    s8 index;
    s16 height;
} D10UCameraTarget;

typedef struct D10UPlacedObject {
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
} D10UPlacedObject;

typedef struct D10UActor {
    u8 pad0[0x14];
    f32 x, y, z;
} D10UActor;

#define D10U_KEY(set, i) ((D10UTrackKey *)(D_800C3958[set] + (i) * 0x44))
#define D10U_TARGET(set, i) ((D10UCameraTarget *)((u8 *)cutsceneTrackTargets[set] + (i) * 8))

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
    D10UActor *actor;
    D10UPlacedObject *object;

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
                if (D10U_TARGET(set, i)->kind == 1) {
                    continue;
                }
            } else {
                if (D10U_TARGET(set, i)->kind != 1) {
                    continue;
                }
            }
            if (D10U_TARGET(set, i)->kind == 1) {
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
                if (D10U_KEY(set, i)->alpha == -9999.0f) {
                    D_800C3600.fov = 0.0f;
                } else {
                    D10U_KEY(set, i)->alpha = (D10U_KEY(set, i)->alpha < -20.0f) ? -20.0f
                                            : ((D10U_KEY(set, i)->alpha > 40.0f) ? 40.0f : D10U_KEY(set, i)->alpha);
                    D_800C3600.fov = D10U_KEY(set, i)->alpha;
                }
                if (D10U_KEY(set, i)->roll == -9999.0f) {
                    roll = 0.0f;
                } else {
                    D10U_KEY(set, i)->roll = (D10U_KEY(set, i)->roll < -20.0f) ? -20.0f
                                            : ((D10U_KEY(set, i)->roll > 40.0f) ? 40.0f : D10U_KEY(set, i)->roll);
                    roll = D10U_KEY(set, i)->roll;
                }
                if (D10U_KEY(set, i)->zoom == -9999.0f) {
                    zoom = 0.0f;
                    if ((u8 *)D10U_TARGET(set, i) != D_800C3958[set]) {} // FAKE: target-address occurrence before the set store (uopt PRE order); key-base use keeps its priority over the mode load
                    D_800C3600.set = set;
                } else {
                    D10U_KEY(set, i)->zoom = (D10U_KEY(set, i)->zoom < -20.0f) ? -20.0f
                                            : ((D10U_KEY(set, i)->zoom > 40.0f) ? 40.0f : D10U_KEY(set, i)->zoom);
                    zoom = D10U_KEY(set, i)->zoom;
                    if ((u8 *)D10U_TARGET(set, i) != D_800C3958[set]) {} // FAKE: as above (the clamp stores kill the address on every path into this arm)
                    D_800C3600.set = set;
                }
                D_800C3600.position[0] = D10U_KEY(set, i)->pos[0];
                D_800C3600.position[1] = D10U_KEY(set, i)->pos[1];
                D_800C3600.position[2] = D10U_KEY(set, i)->pos[2];
                if (D10U_TARGET(set, i)->mode == 1) {
                    D_800C3600.useAngles = 0;
                    D_800C3600.orientation[0] = ((D10UTrackKey *)D_800C3958[set])[D10U_TARGET(set, i)->index].pos[0];
                    D_800C3600.orientation[1] = (((D10UTrackKey *)D_800C3958[set])[D10U_TARGET(set, i)->index].pos[1] + D10U_TARGET(set, i)->height) + D10U_KEY(set, i)->height;
                    D_800C3600.orientation[2] = ((D10UTrackKey *)D_800C3958[set])[D10U_TARGET(set, i)->index].pos[2];
                    D_800C3600.orientation[3] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[4] = roll;
                    D_800C3600.orientation[5] = zoom;
                } else if (D10U_TARGET(set, i)->mode == 2) {
                    D10UActor *focus;

                    focus = findActorByUniqueId(D10U_TARGET(set, i)->index);
                    if (focus == NULL) {
                        continue;
                    }
                    D_800C3600.useAngles = 0;
                    D_800C3600.orientation[0] = focus->x;
                    D_800C3600.orientation[1] = (focus->y + D10U_TARGET(set, i)->height) + D10U_KEY(set, i)->height;
                    D_800C3600.orientation[2] = focus->z;
                    D_800C3600.orientation[3] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[4] = roll;
                    D_800C3600.orientation[5] = zoom;
                } else if (D10U_TARGET(set, i)->mode == 3) {
                    D10UPlacedObject *anchor;

                    anchor = placedObjectFindById(D10U_TARGET(set, i)->index);
                    if (anchor == NULL) {
                        continue;
                    }
                    D_800C3600.useAngles = 0;
                    D_800C3600.orientation[0] = anchor->x;
                    D_800C3600.orientation[1] = (anchor->y + D10U_TARGET(set, i)->height) + D10U_KEY(set, i)->height;
                    D_800C3600.orientation[2] = anchor->z;
                    D_800C3600.orientation[3] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[4] = roll;
                    D_800C3600.orientation[5] = zoom;
                } else if (D10U_TARGET(set, i)->mode == 0) {
                    D_800C3600.useAngles = 1;
                    D_800C3600.orientation[0] = -D10U_KEY(set, i)->rot[2];
                    D_800C3600.orientation[1] = D10U_KEY(set, i)->rot[0];
                    D_800C3600.orientation[2] = D10U_KEY(set, i)->rot[1];
                    D_800C3600.position[1] += D10U_KEY(set, i)->height;
                    D_800C3600.orientation[3] = roll;
                    D_800C3600.orientation[4] = zoom;
                }
                if ((u8)D_800C3671 == 0) {
                    cameraQueueCommand(camera, 7, &D_800C3600);
                }
            } else if (D10U_TARGET(set, i)->kind == 3) {
                object = placedObjectFindById(D10U_TARGET(set, i)->mode);
                if (object == NULL) {
                    continue;
                }
                object->field4E = 0;
                object->flags6F &= ~0x80;
                object->flags6F |= 0; // ORIG: second store of the cleared byte (sb t0,0x6F(v0) twice at 0x15021498)
                object->x = D10U_KEY(set, i)->pos[0];
                object->y = D10U_KEY(set, i)->pos[1] + D10U_KEY(set, i)->height;
                object->z = D10U_KEY(set, i)->pos[2];
                object->rotation[0] = D10U_KEY(set, i)->rot[0];
                object->rotation[1] = D10U_KEY(set, i)->rot[1];
                object->rotation[2] = D10U_KEY(set, i)->rot[2];
                if (D10U_KEY(set, i)->scale[0] != -9999.0f) {
                    object->scale[0] = D10U_KEY(set, i)->scale[0] * 0.01f;
                }
                if (D10U_KEY(set, i)->scale[1] != -9999.0f) {
                    object->scale[1] = D10U_KEY(set, i)->scale[1] * 0.01f;
                }
                if (D10U_KEY(set, i)->scale[2] != -9999.0f) {
                    object->scale[2] = D10U_KEY(set, i)->scale[2] * 0.01f;
                }
                alpha = D10U_KEY(set, i)->alpha;
                if (alpha > 0xFF) {
                    object->alpha = 0xFF;
                } else if (alpha < 0) {
                    object->alpha = 0;
                } else {
                    object->alpha = alpha;
                }
            } else if (D10U_TARGET(set, i)->kind == 2) {
                actor = findActorByUniqueId(D10U_TARGET(set, i)->mode);
                cutsceneApplyTrackToActor(actor, set, i);
            } else if (D10U_TARGET(set, i)->kind == 4) {
                s32 color[3];

                color[0] = D10U_TARGET(set, i)->mode;
                color[1] = D10U_TARGET(set, i)->mode;
                color[2] = D10U_TARGET(set, i)->mode;
            } else if (D10U_TARGET(set, i)->kind == 5) {
                if (D10U_KEY(set, i)->alpha >= 1.0f) {
                    billboardQueuePushForCamera(D10U_KEY(set, i)->pos[0], D10U_KEY(set, i)->pos[1],
                                                D10U_KEY(set, i)->pos[2], 0, D10U_KEY(set, i)->scale[0],
                                                D10U_KEY(set, i)->scale[1]);
                }
            }
        }
    }
    cutsceneTrackedActorsOnly = 1;
}
