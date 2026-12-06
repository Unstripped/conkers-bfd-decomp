// func_150E1D14 (src/game/game_10EF60.c): stage 4: full=496 text=470 reloc=0 shape=84; D10V lever pass (rules derived, no match): (1) target's second-rotation dir.x/dir.z loads are uopt-coloured f12/f2 with real multiplies by the reloaded zero: only a vreg Vec3f whose .z def is an expression uopt folds after copy propagation (dir.z = cosine * z, as1probe-free test y6: struct 116->81, 755 insns) reproduces it; f32 dir[3] gives memory-var loads in ring temps; dir.z = z (0.0f, 0, chained, z = y, at function top) is constant-propagated and the products fold (753 insns); natural form not found. (2) target uop temps start at -140: one fewer declared/cfe word than this draft (its cfe temp for fieldFD-- == 0 is at -140), so drop one unreferenced trailing local (dist/x/y/z) once the Vec3f items add their temp words. (3) fieldD6 > 0 join: target's compare-block reload lh v0 (after sh) is the same PRE candidate as the join load; here it is a ring temp (t4), so the join reloads; spellings -= vs = x - , swapped compare, nested (x -= f) < tested in .scratch/D10V z1-z3. Notes: .scratch/D10V/notes.txt
typedef struct D10VPlayerSlot {
    /* 0x00 */ s16 angle;
    /* 0x02 */ s8 pitch;
    /* 0x03 */ u8 chance;
    /* 0x04 */ Vec3f position;
    /* 0x10 */ Vec3f normal;
} D10VPlayerSlot;

typedef struct D10VPlayerData {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 angle;
} D10VPlayerData;

extern s32 frameTicks;
extern u8 multiplayerActive;
extern u8 D_800D9960[];
extern u8 actors[];
extern s32 collisionTriangles;
extern s32 lastSlotTriangleCount;
extern s32 triangleAttributes;
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
f32 func_150AD900(f32 *, f32 *);
s32 func_151EF610(void);
s32 func_1510F8CC(s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_150E1570(u8 *, f32, f32, f32, f32, f32, f32, s32, s32);
void computeDirectionOffset(u16, f32, f32, f32 *, f32 *, f32 *);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void surfaceEffectSpawn(f32, f32, f32, s32, s32, s32, s32);
void vec3Scale(void *, f32, void *);
void vec3Subtract(void *, void *, void *);

void func_150E1D14(Game10EF60Effect *effect) {
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    f32 dir[3];
    f32 sine;
    f32 cosine;
    f32 speed;
    f32 maxDist;
    f32 width;
    void *matrix;
    s32 player;
    s32 material;
    s32 emit;
    s32 surface;
    struct127 *owner;
    Vec3f delta;
    Vec3f bounce;
    s32 angle;
    f32 scale;
    f32 dX;
    f32 dY;
    f32 dZ;
    s32 index;
    u32 hit;
    f32 dist;
    f32 x;
    f32 y;
    f32 z;

    material = 0x23;
    maxDist = 0.0f;
    effect->lifetime -= frameTicks;
    if (effect->lifetime < 0 ||
        (effect->owner != 0 && effect->timeout != -1 &&
         ((struct127 *)effect->owner)->animationIndex.uh != effect->timeout)) {
        effectNodeDestroy(effect);
        return;
    }
    if (effect->mode != 0) {
        if (effect->fieldE3 == 0) {
            if (effect->owner != 0 && ((struct127 *)effect->owner)->matrices != NULL &&
                ((struct127 *)effect->owner)->unique_id == effect->fieldDA &&
                ((struct127 *)effect->owner)->playerIndex != 0xFF) {
                matrix = (u8 *)((struct127 *)effect->owner)->matrices + (effect->fieldE2 << 6);
                matrixTransformPoint(matrix, effect->fieldE4, effect->fieldE8, effect->fieldEC, &effect->x,
                                     &effect->y, &effect->z);
                matrixTransformPoint(matrix, effect->fieldF0, effect->fieldF4, effect->fieldF8, &effect->target_x,
                                     &effect->target_y, &effect->target_z);
                effect->fieldE3 = 3;
            }
        } else {
            effect->fieldE3--;
        }
        effect->fieldD6 -= frameTicks;
        if (effect->fieldD6 < -effect->fieldD4) {
            effect->fieldD6 = effect->fieldD2;
            if (effect->owner != 0 && ((struct127 *)effect->owner)->matrices != NULL &&
                ((struct127 *)effect->owner)->unique_id == effect->fieldDA) {
            matrix = (u8 *)((struct127 *)effect->owner)->matrices + (effect->fieldE2 << 6);
            matrixTransformPoint(matrix, effect->fieldE4, effect->fieldE8, effect->fieldEC, &effect->x, &effect->y,
                                 &effect->z);
            player = ((struct127 *)effect->owner)->playerIndex;
            matrixTransformPoint(matrix, effect->fieldF0, effect->fieldF4, effect->fieldF8, &effect->target_x,
                                 &effect->target_y, &effect->target_z);
            speed = 0.0f;
            if (effect->fieldFD-- == 0) {
                effect->fieldFD = 2;
                emit = 1;
            } else {
                emit = 0;
            }
            if (effect->scale == 0.0f) {
                width = (func_151EF610() % 70) + 40.0f;
            } else {
                width = effect->scale;
            }
            surface = 0;
            if (player != 0xFF) {
                owner = (struct127 *)effect->owner;
                angle = owner->movingAngle - ((D10VPlayerData *)owner->playerData)->angle;
                if (angle == ((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->angle &&
                    owner->unk1D1 == ((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->pitch) {
                    effect->target_x = ((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->position.x;
                    effect->target_y = ((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->position.y;
                    effect->target_z = ((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->position.z;
                    if (!multiplayerActive &&
                        func_151EF610() % 100 < ((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->chance) {
                        delta.x = effect->target_x - effect->x;
                        delta.y = effect->target_y - effect->y;
                        delta.z = effect->target_z - effect->z;
                        vec3Scale(&((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->normal,
                                  func_150AD900(&((D10VPlayerSlot *)&D_800D9960[player * 0x1C])->normal.x, &delta.x) *
                                      2.0f,
                                  &bounce);
                        vec3Subtract(&delta, &bounce, &bounce);
                        bounce.x += effect->target_x;
                        bounce.y += effect->target_y;
                        bounce.z += effect->target_z;
                        ribbonEffectCreate(0, effect->target_x, effect->target_y, effect->target_z, bounce.x, bounce.y,
                                           bounce.z, (func_151EF610() % 35) + 20.0f, 0, 8.0f, 320.0f, 30, 35, 0, 0,
                                           0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                        func_10010F88((func_151EF610() % 6) + 43, 10000, 0, 0, player, effect->target_x,
                                      effect->target_y, effect->target_z, 500, 2000);
                    }
                    speed = 1.0f;
                } else {
                    computeDirectionOffset(angle, 2000.0f, (s16)(owner->unk1D1 * 200) * 0.0054931640625f, &effect->target_x,
                                           &effect->target_z, &effect->target_y);
                    effect->target_x += effect->x;
                    effect->target_y += effect->y;
                    effect->target_z += effect->z;
                }
                effect->rate = (func_151EF610() % 3) * 80.0f + 80.0f;
            } else {
                if (emit) {
                    dX = effect->target_x - effect->x;
                    dY = effect->target_y - effect->y;
                    dZ = effect->target_z - effect->z;
                    scale = (75.0f * width) / sqrtf(dX * dX + dY * dY + dZ * dZ);
                    if (func_150AC9C0(effect->x, effect->y, effect->z, dX * scale, dY * scale, dZ * scale, &hit, NULL,
                                      &dX, &dY, &dZ, NULL, NULL, NULL, 0) != 0) {
                        effect->target_x = dX;
                        effect->target_y = dY;
                        effect->target_z = dZ;
                        speed = 1.0f;
                        index = (hit - collisionTriangles) / 12;
                        if (index >= 0 && index < lastSlotTriangleCount && triangleAttributes != 0) {
                            surface = func_1510F8CC(((s32 *)triangleAttributes)[index]);
                        }
                    }
                }
                material = 0x43;
            }
            effect->yaw = func_150484A0(-(effect->target_x - effect->x), -(effect->target_z - effect->z));
            effect->pitch = func_150484A0(effect->target_y - effect->y,
                                          sqrtf((effect->target_x - effect->x) * (effect->target_x - effect->x) +
                                                (effect->target_z - effect->z) * (effect->target_z - effect->z)));
            effect->dx = 0.0f;
            effect->dy = 0.0f;
            effect->dz = 0.0f;
            if (emit) {
                ribbonEffectCreate(0, effect->x, effect->y, effect->z, effect->target_x, effect->target_y,
                                   effect->target_z, width, speed, 15.0f, 820.0f, 75, material, 0, 0, 0,
                                   effect->owner, 0, 0, 0, surface, effect->fieldFE, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            } else {
                effectNodeDestroy(effect);
                return;
            }
        }
    }
    if (effect->fieldD6 > 0) {
        x = -1.0f;
        y = 0.0f;
        z = 0.0f;
        sine = func_150AD78C(effect->pitch);
        cosine = func_150AD780(effect->pitch);
        dir[2] = z;
        dir[1] = cosine * y - sine * x;
        dir[0] = sine * y + cosine * x;
        sine = func_150AD78C(effect->yaw);
        cosine = func_150AD780(effect->yaw);
        stepY = dir[1];
        stepX = sine * dir[0] + cosine * dir[2];
        stepZ = cosine * dir[0] + -sine * dir[2];
        if (effect->speed != 0.0f) {
            maxDist = sqrtf((effect->target_x - effect->x) * (effect->target_x - effect->x) +
                            (effect->target_y - effect->y) * (effect->target_y - effect->y) +
                            (effect->target_z - effect->z) * (effect->target_z - effect->z));
        }
        if (effect->fieldDB == 0) {
            stepX *= 0.5f;
            stepY *= 0.5f;
            stepZ *= 0.5f;
        }
        effect->dx = stepX;
        effect->dz = stepZ;
        effect->dy = stepY;
        if (maxDist < effect->scale * frameTicks && effect->speed != 0.0f) {
            stepX *= maxDist;
            effect->rate = maxDist;
            stepY *= maxDist;
            stepZ *= maxDist;
        } else {
            stepX *= effect->scale * frameTicks;
            stepY *= effect->scale * frameTicks;
            stepZ *= effect->scale * frameTicks;
        }
        if (effect->fieldFE == 1) {
            index = 0;
            if (effect->owner != 0) {
                index = ((u8 *)effect->owner - actors) / 0x32C;
            }
            func_150E1570((u8 *)effect->owner, effect->x, effect->y, effect->z, effect->x + stepX, effect->y + stepY,
                          effect->z + stepZ, index, 0);
        }
        effect->x += stepX;
        effect->y += stepY;
        effect->z += stepZ;
        if (effect->speed != 0.0f) {
            dist = sqrtf((effect->target_x - effect->x) * (effect->target_x - effect->x) +
                         (effect->target_y - effect->y) * (effect->target_y - effect->y) +
                         (effect->target_z - effect->z) * (effect->target_z - effect->z));
            if (dist < effect->speed || maxDist < dist) {
                if (effect->fieldFC != 0) {
                    surfaceEffectSpawn(effect->target_x, effect->target_y, effect->target_z, 1, effect->fieldFC, 0,
                                       0xFF);
                }
                effectNodeDestroy(effect);
                return;
            }
            if (dist < effect->rate) {
                effect->rate = dist;
            }
        }
    }
}
