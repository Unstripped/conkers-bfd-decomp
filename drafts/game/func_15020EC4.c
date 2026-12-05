// func_15020EC4 (src/game/game_49D30.c): stage 6: text-identical in D10P's copy (.scratch/D10P/game_49D30.c) with 2 dead-if FAKEs, the literal pool as a C range at 0x800969F0 and a TU-defined f32 D_800C3620[3]; director ruled the 12-byte sub-object carve (inside the 0x38-byte camera command record D_800C3600) must not land: D10U redoes the carve honestly (whole cutscene block in address order) | stage 6 TEXT-IDENTICAL (D10P): full=14 text=0 reloc=14 shape=14 (reloc = lever symbols only). Levers: TU-defined f32 D_800C3620[3] (.bss carve 0x800C3620 size 0xC; [0]/[1] share one lui) + own literal pool at TU .rodata 0x18 = 0x800969F0 (-9999.0f, 0.01f x3, ROM-verified). Fixes: mode-3 sum anchor->y + target->height (ring order of everything after it); 2 FAKEs if ((u8 *)TARGET != D_800C3958[set]) {} in both zoom arms before CMD.set = set. Rule: uopt PRE (Chow PPIN with partial availability) inserts at block END and only where the expression is partially available; the zoom else-arm clamp stores kill the target address on every path, so only an occurrence before the store gives the target order; a dead branch keeps the occurrence (uopt keeps fjp-to-next, ugen deletes it) but its CFG nodes drop the key-base load priority (275->220 < mode 250, v0/a0 swap) unless the branch also uses D_800C3958[set]. Dead scalar/pointer locals, expression statements and (void) casts vanish before PRE.
typedef struct D10PTrackKey {
    f32 pos[3];
    f32 rot[3];
    f32 scale[3];
    u8 pad24[0x10];
    f32 alpha;
    f32 height;
    f32 roll;
    f32 zoom;
} D10PTrackKey;

typedef struct D10PCameraTarget {
    u16 kind;
    u8 mode;
    s8 index;
    s16 height;
} D10PCameraTarget;

typedef struct D10PCameraCommand {
    s32 mode;
    s32 set;
    f32 fov;
    u8 padC[8];
    f32 position[3];
    f32 lookAt[3];
    f32 field2C;
    f32 field30;
    f32 field34;
} D10PCameraCommand;

typedef struct D10PPlacedObject {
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
} D10PPlacedObject;

typedef struct D10PActor {
    u8 pad0[0x14];
    f32 x, y, z;
} D10PActor;

#define D10P_KEY(set, i) ((D10PTrackKey *)(D_800C3958[set] + (i) * 0x44))
#define D10P_TARGET(set, i) ((D10PCameraTarget *)((u8 *)cutsceneTrackTargets[set] + (i) * 8))
#define D10P_CMD (*(D10PCameraCommand *)&D_800C3600)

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
    D10PActor *actor;
    D10PPlacedObject *object;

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
                if (D10P_TARGET(set, i)->kind == 1) {
                    continue;
                }
            } else {
                if (D10P_TARGET(set, i)->kind != 1) {
                    continue;
                }
            }
            if (D10P_TARGET(set, i)->kind == 1) {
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
                if (D10P_KEY(set, i)->alpha == -9999.0f) {
                    D10P_CMD.fov = 0.0f;
                } else {
                    D10P_KEY(set, i)->alpha = (D10P_KEY(set, i)->alpha < -20.0f) ? -20.0f
                                            : ((D10P_KEY(set, i)->alpha > 40.0f) ? 40.0f : D10P_KEY(set, i)->alpha);
                    D10P_CMD.fov = D10P_KEY(set, i)->alpha;
                }
                if (D10P_KEY(set, i)->roll == -9999.0f) {
                    roll = 0.0f;
                } else {
                    D10P_KEY(set, i)->roll = (D10P_KEY(set, i)->roll < -20.0f) ? -20.0f
                                            : ((D10P_KEY(set, i)->roll > 40.0f) ? 40.0f : D10P_KEY(set, i)->roll);
                    roll = D10P_KEY(set, i)->roll;
                }
                if (D10P_KEY(set, i)->zoom == -9999.0f) {
                    zoom = 0.0f;
                    if ((u8 *)D10P_TARGET(set, i) != D_800C3958[set]) {} // FAKE: target-address occurrence before the set store (uopt PRE order); key-base use keeps its priority over the mode load
                    D10P_CMD.set = set;
                } else {
                    D10P_KEY(set, i)->zoom = (D10P_KEY(set, i)->zoom < -20.0f) ? -20.0f
                                            : ((D10P_KEY(set, i)->zoom > 40.0f) ? 40.0f : D10P_KEY(set, i)->zoom);
                    zoom = D10P_KEY(set, i)->zoom;
                    if ((u8 *)D10P_TARGET(set, i) != D_800C3958[set]) {} // FAKE: as above (the clamp stores kill the address on every path into this arm)
                    D10P_CMD.set = set;
                }
                D10P_CMD.position[0] = D10P_KEY(set, i)->pos[0];
                D10P_CMD.position[1] = D10P_KEY(set, i)->pos[1];
                D10P_CMD.position[2] = D10P_KEY(set, i)->pos[2];
                if (D10P_TARGET(set, i)->mode == 1) {
                    D10P_CMD.mode = 0;
                    D10P_CMD.lookAt[0] = ((D10PTrackKey *)D_800C3958[set])[D10P_TARGET(set, i)->index].pos[0];
                    D10P_CMD.lookAt[1] = (((D10PTrackKey *)D_800C3958[set])[D10P_TARGET(set, i)->index].pos[1] + D10P_TARGET(set, i)->height) + D10P_KEY(set, i)->height;
                    D10P_CMD.lookAt[2] = ((D10PTrackKey *)D_800C3958[set])[D10P_TARGET(set, i)->index].pos[2];
                    D10P_CMD.field2C = -D10P_KEY(set, i)->rot[2];
                    D10P_CMD.field30 = roll;
                    D10P_CMD.field34 = zoom;
                } else if (D10P_TARGET(set, i)->mode == 2) {
                    D10PActor *focus;

                    focus = findActorByUniqueId(D10P_TARGET(set, i)->index);
                    if (focus == NULL) {
                        continue;
                    }
                    D10P_CMD.mode = 0;
                    D_800C3620[0] = focus->x;
                    D_800C3620[1] = (focus->y + D10P_TARGET(set, i)->height) + D10P_KEY(set, i)->height;
                    D_800C3620[2] = focus->z;
                    D10P_CMD.field2C = -D10P_KEY(set, i)->rot[2];
                    D10P_CMD.field30 = roll;
                    D10P_CMD.field34 = zoom;
                } else if (D10P_TARGET(set, i)->mode == 3) {
                    D10PPlacedObject *anchor;

                    anchor = placedObjectFindById(D10P_TARGET(set, i)->index);
                    if (anchor == NULL) {
                        continue;
                    }
                    D10P_CMD.mode = 0;
                    D_800C3620[0] = anchor->x;
                    D_800C3620[1] = (anchor->y + D10P_TARGET(set, i)->height) + D10P_KEY(set, i)->height;
                    D_800C3620[2] = anchor->z;
                    D10P_CMD.field2C = -D10P_KEY(set, i)->rot[2];
                    D10P_CMD.field30 = roll;
                    D10P_CMD.field34 = zoom;
                } else if (D10P_TARGET(set, i)->mode == 0) {
                    D10P_CMD.mode = 1;
                    D10P_CMD.lookAt[0] = -D10P_KEY(set, i)->rot[2];
                    D10P_CMD.lookAt[1] = D10P_KEY(set, i)->rot[0];
                    D10P_CMD.lookAt[2] = D10P_KEY(set, i)->rot[1];
                    D10P_CMD.position[1] += D10P_KEY(set, i)->height;
                    D10P_CMD.field2C = roll;
                    D10P_CMD.field30 = zoom;
                }
                if ((u8)D_800C3671 == 0) {
                    cameraQueueCommand(camera, 7, &D_800C3600);
                }
            } else if (D10P_TARGET(set, i)->kind == 3) {
                object = placedObjectFindById(D10P_TARGET(set, i)->mode);
                if (object == NULL) {
                    continue;
                }
                object->field4E = 0;
                object->flags6F &= ~0x80;
                object->flags6F |= 0; // ORIG: second store of the cleared byte (sb t0,0x6F(v0) twice at 0x15021498)
                object->x = D10P_KEY(set, i)->pos[0];
                object->y = D10P_KEY(set, i)->pos[1] + D10P_KEY(set, i)->height;
                object->z = D10P_KEY(set, i)->pos[2];
                object->rotation[0] = D10P_KEY(set, i)->rot[0];
                object->rotation[1] = D10P_KEY(set, i)->rot[1];
                object->rotation[2] = D10P_KEY(set, i)->rot[2];
                if (D10P_KEY(set, i)->scale[0] != -9999.0f) {
                    object->scale[0] = D10P_KEY(set, i)->scale[0] * 0.01f;
                }
                if (D10P_KEY(set, i)->scale[1] != -9999.0f) {
                    object->scale[1] = D10P_KEY(set, i)->scale[1] * 0.01f;
                }
                if (D10P_KEY(set, i)->scale[2] != -9999.0f) {
                    object->scale[2] = D10P_KEY(set, i)->scale[2] * 0.01f;
                }
                alpha = D10P_KEY(set, i)->alpha;
                if (alpha > 0xFF) {
                    object->alpha = 0xFF;
                } else if (alpha < 0) {
                    object->alpha = 0;
                } else {
                    object->alpha = alpha;
                }
            } else if (D10P_TARGET(set, i)->kind == 2) {
                actor = findActorByUniqueId(D10P_TARGET(set, i)->mode);
                cutsceneApplyTrackToActor(actor, set, i);
            } else if (D10P_TARGET(set, i)->kind == 4) {
                s32 color[3];

                color[0] = D10P_TARGET(set, i)->mode;
                color[1] = D10P_TARGET(set, i)->mode;
                color[2] = D10P_TARGET(set, i)->mode;
            } else if (D10P_TARGET(set, i)->kind == 5) {
                if (D10P_KEY(set, i)->alpha >= 1.0f) {
                    billboardQueuePushForCamera(D10P_KEY(set, i)->pos[0], D10P_KEY(set, i)->pos[1],
                                                D10P_KEY(set, i)->pos[2], 0, D10P_KEY(set, i)->scale[0],
                                                D10P_KEY(set, i)->scale[1]);
                }
            }
        }
    }
    cutsceneTrackedActorsOnly = 1;
}
