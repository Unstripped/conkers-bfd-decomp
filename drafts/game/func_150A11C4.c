// func_150A11C4 (src/game/game_CDE80.c): stage 3: full=516 text=508 reloc=18 shape=233; D11H first compilable C (structure from D5C3 m2c notes). Control flow + both jtbl switches right (owns jtbl_8009F5B0_game 0x68, jtbl_8009F618_game 0x28 on a match); 3-trip u64 loops written as index for-loops stay rolled like the target (struct copies unroll: wrong). Remaining: frame 0xD8 vs 0xE0 (target homes: minPriority 0xCC, cameraIndex 0xC8, s16 z 0xBE, camera 0xB8, mask 0x98, bits 0x88, prev 0x80, piValue 0x68 -> 4 locals before minPriority, 2 between cameraIndex and z, 8 bytes around mask); callee-saved s0-s7 vs s0-s6: target keeps z in t1 with sh/lh 0xBE spills around calls because off (i*0x34) and i+1 share s0 there; ours coloured the zone pointer (cast of scenePointTable+off) into s0 and off into s2. Last edit (untested before save): dropped the off local, zone = &((GameCDE80Zone *)scenePointTable)[i] (target table-first addu) and int call args i * 0x34 + scenePointTable (target off-first addu). dialogueRequest gets 5 args here (definition has 4); func_1000D96C 3rd param u8.
typedef struct D11HBounds {
    u64 mask[3];
    u8 priority;
    u8 pad19;
    s16 minX;
    s16 maxX;
    s16 minY;
    s16 maxY;
    s16 minZ;
    s16 maxZ;
    u8 pad26[2];
} D11HBounds;

typedef struct D11HRider {
    u8 pad0[0x4C];
    u16 field_4C;
    u8 pad4E[0x47];
    u8 field_95;
    u8 field_96;
    u8 field_97;
    u8 pad98[0x82];
    u8 field_11A;
} D11HRider;

typedef struct D11HActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x8];
    f32 field_28;
    u8 pad2C[0x18];
    f32 field_44;
    u8 pad48[0x41];
    u8 field_89;
    u8 field_8A;
    u8 pad8B[0x69];
    s32 field_F4;
    s32 field_F8;
    u8 padFC[0x8];
    u8 field_104;
    u8 pad105[0x1B];
    s16 field_120;
    u8 pad122[0x3];
    u8 field_125;
    u8 pad126[0x1];
    u8 field_127;
    u8 pad128[0xA2];
    u8 field_1CA;
    u8 pad1CB[0x1];
    f32 field_1CC;
    u8 pad1D0[0x148];
    u8 *camera;
    D11HRider *rider;
    u8 pad320[0xC];
} D11HActor;

extern D11HBounds *scenePointBounds;
extern u16 D_800D30D0[];
extern u64 D_800D30B8[];
extern u64 D_800D30A0[];
extern s32 D_800D3274;
extern u8 D_800D3270[];
extern s32 D_800D3278;
extern u64 scenePointActorInsideMasks[16][3];
extern f32 D_8009F640;
extern u8 D_800DF0E0;
extern u8 D_800DF0E1;
extern s8 D_80041FD8;
extern s32 currentLevel;
extern u8 menuState;
u64 func_100268A4(u64, u64);
u64 func_10026800(u64, u64);
void dialogueClearRequests(s32);
void func_150829D8(void *);
void cameraQueueCommand(void *, s32, s32);
void func_15055C88(void *);
void func_150A24C0(GameCDE80Zone *zone, s32 cameraIndex);
void scenePointApplyMode(GameCDE80Zone *zone, void *actor, s32 cameraIndex, u64 previous);
void func_1000D96C(s32, s32, u8);
void func_10023720(void);
void func_10023764(void);
void func_100267A0(s32, u32 *);
void dialogueRequest(void *, void *, s32, s32, s32);
void func_151AE06C(void *, void *);
void func_1501D348(s32, s32, s32, s32, s32);

void func_150A11C4(D11HActor *actor) {
    u32 minPriority;
    s32 cameraIndex;
    s16 z;
    u8 *camera;
    u64 mask[3];
    u64 bits;
    u64 prev;
    u32 piValue;
    s32 actorIndex;
    s16 x;
    s16 y;
    u32 i;
    u32 base;
    u64 *wordp;
    u64 *prevp;
    u16 *cache;
    D11HBounds *bound;
    s32 found;
    GameCDE80Zone *zone;
    s32 k;
    D11HRider *rider;
    u16 angle;
    s32 flip;

    minPriority = 1000;
    cameraIndex = actor->field_127;
    camera = actor->camera;
    if (camera == NULL) {
        cameraIndex = 0xFF;
    } else if (D_800D3274 != 0) {
        func_150A104C(camera, *(u8 ***)D_800D3270, D_800D3274);
    }
    x = actor->x;
    y = actor->y;
    z = actor->z;
    if (actor->field_127 != 0xFF) {
        dialogueClearRequests(actor->field_127);
    }
    func_150829D8(actor);
    actor->field_120 = -10000;
    D_800D3278 = 0;
    actorIndex = (GameCDE80Actor *)actor - actors;
    found = 0;
    if (actorIndex < 16) {
        cache = &D_800D30D0[actorIndex];
        if (*cache > 0) {
            bound = &scenePointBounds[*cache - 1];
            if (bound->minX < x && x < bound->maxX && bound->minY < y && y < bound->maxY &&
                bound->minZ < z && z < bound->maxZ) {
                for (k = 0; k < 3; k++) {
                    mask[k] = bound->mask[k];
                }
                found = 1;
            }
        }
        *cache = 0;
    }
    wordp = mask;
    if (!found) {
        for (k = 0; k < 3; k++) {
            mask[k] = D_800D30B8[k];
        }
    }
    bits = mask[0];
    base = 0;
    for (i = 0; i < scenePointCount; i++) {
        if (bits == 0) {
            base += 64;
            i = base;
            wordp++;
            bits = *wordp;
            if (base >= scenePointCount) {
                continue;
            }
        }
        if (bits & 1) {
            bound = &scenePointBounds[i];
            if (bound->minX < x && x < bound->maxX && bound->minY < y && y < bound->maxY &&
                bound->minZ < z && z < bound->maxZ) {
                for (k = 0; k < 3; k++) {
                    mask[k] &= bound->mask[k];
                }
                if (actorIndex < 16 && bound->priority < minPriority) {
                    D_800D30D0[actorIndex] = i + 1;
                    minPriority = bound->priority;
                }
            } else {
                *wordp ^= func_100268A4(1, i - base);
            }
        }
        bits = func_10026800(bits, 1);
    }
    wordp = mask;
    base = 0;
    for (k = 0; k < 3; k++) {
        mask[k] |= D_800D30A0[k];
    }
    if (actorIndex < 16) {
        prevp = scenePointActorInsideMasks[actorIndex];
        prev = *prevp;
        *prevp = 0;
    } else {
        prevp = NULL;
    }
    bits = mask[0];
    for (i = 0; i < scenePointCount; i++) {
        if (bits == 0) {
            base += 64;
            i = base;
            if (base >= scenePointCount) {
                continue;
            }
            wordp++;
            bits = *wordp;
            if (prevp != NULL) {
                prevp++;
                prev = *prevp;
                *prevp = 0;
            }
        }
        if (bits & 1) {
            if (func_150A1DA0((GameCDE80Actor *)actor, i * 0x34 + scenePointTable, 0) == 0) {
                zone = &((GameCDE80Zone *)scenePointTable)[i];
                switch (zone->flags >> 2) {
                case 0:
                    if (camera != NULL && zone->mode != 12) {
                        cameraQueueCommand(camera, 1, i * 0x34 + scenePointTable);
                        *(s16 *)(camera + 0x700) = i;
                    }
                    break;
                case 1:
                    switch (zone->mode) {
                    case 0:
                        actor->field_F8 &= ~4;
                        break;
                    case 1:
                        actor->field_F8 &= ~2;
                        break;
                    case 2:
                        actor->field_120 = zone->field8 + zone->y;
                        break;
                    case 3:
                        actor->field_F8 |= 2;
                        break;
                    case 4:
                        func_15055C88(actor);
                        break;
                    case 5:
                        rider = actor->rider;
                        if (rider->field_95 == 0 && actor->field_104 == 0 && actor->field_1CA != 0 &&
                            actor->field_89 == 0 && (rider->field_11A == 0 || currentLevel == 6) &&
                            actor->field_44 > 8.0f) {
                            flip = 0;
                            angle = (u32)(zone->strength * D_8009F640) - rider->field_4C;
                            if ((f32)(zone->field8 + zone->y) < actor->y + 250.0f && actor->field_28 == 0.0f) {
                                angle -= 0x8000;
                                flip = 1;
                            }
                            if (angle > 0x2000 && angle < 0x6000) {
                                rider->field_97 = flip;
                                actor->rider->field_96 = 0;
                                actor->field_8A = 0x12;
                                actor->rider->field_95 = i + 1;
                                if ((&((GameCDE80Zone *)scenePointTable)[i])->value.word != 0) {
                                    actor->rider->field_95 |= 0x80;
                                }
                            }
                        }
                        break;
                    case 6:
                        actor->field_F8 |= 4;
                        break;
                    case 7:
                        actor->field_F4 |= 0x100000;
                        break;
                    case 8:
                        if (zone->value.word != 0) {
                            D_800DF0E1 |= 1 << actorIndex;
                        } else {
                            D_800DF0E0 |= 1 << actorIndex;
                        }
                        break;
                    case 9:
                        actor->field_F8 |= 0x08000000;
                        break;
                    }
                    break;
                case 2:
                    func_150A23E4((void *)(i * 0x34 + scenePointTable));
                    break;
                case 3:
                    if (zone->mode == 5) {
                        func_151AE06C(actor, (void *)(i * 0x34 + scenePointTable));
                    }
                    break;
                case 4:
                    func_150A24C0((GameCDE80Zone *)(i * 0x34 + scenePointTable), cameraIndex);
                    break;
                case 7:
                    if (zone->state == 0) {
                        if (func_1000E46C(zone->mode, 100, zone->value.word, 0) != 0) {
                            zone = &((GameCDE80Zone *)scenePointTable)[i];
                            if (func_1000E46C(zone->mode, 0, zone->packed.word, 0) != 0) {
                                (&((GameCDE80Zone *)scenePointTable)[i])->state = 1;
                            }
                        }
                    } else {
                        zone->state = 1;
                    }
                    break;
                case 8:
                    func_10023720();
                    func_100267A0(func_150A1040(0xB0000054), &piValue);
                    func_10023764();
                    if (func_150A1040(piValue) == 0x01090C2B && D_800C35EA == 0 && actor->field_1CA != 0) {
                        zone = &((GameCDE80Zone *)scenePointTable)[i];
                        warpStart((struct Game1A0100Actor *)actor, zone->mode, zone->value.word);
                        if (currentLevel != (&((GameCDE80Zone *)scenePointTable)[i])->mode) {
                            actor->field_125 = 0xFF;
                            actor->field_1CC = actor->y;
                        }
                    }
                    break;
                case 11:
                    dialogueRequest(actor, (void *)(i * 0x34 + scenePointTable), 1, zone->mode, zone->value.word);
                    break;
                case 12:
                    scenePointApplyMode((GameCDE80Zone *)(i * 0x34 + scenePointTable), actor, cameraIndex, prev);
                    break;
                case 13:
                    if (cameraIndex != 0xFF && !(prev & 1) && menuState == 0 && actor->field_1CA != 0 &&
                        D_800C35EA == 0) {
                        if (zone->mode == 0) {
                            zone->disabled = 1;
                            zone = &((GameCDE80Zone *)scenePointTable)[i];
                        }
                        func_1501D348(currentLevel, zone->value.word, 0, 0, 0);
                        (&((GameCDE80Zone *)scenePointTable)[i])->packed.word++;
                    }
                    break;
                case 14:
                    if (cameraIndex != 0xFF && !(prev & 1)) {
                        func_1000D96C(zone->mode, zone->value.word, zone->packed.word);
                        zone = &((GameCDE80Zone *)scenePointTable)[i];
                        if (zone->mode != 0) {
                            func_1000E46C(zone->mode, 0, zone->state & 0xFFFF, 0);
                        }
                    }
                    break;
                case 25:
                    if (zone->mode == 0) {
                        D_80041FD8 = zone->value.word;
                    }
                    break;
                }
                if (prevp != NULL) {
                    *prevp |= func_100268A4(1, i - base);
                }
            }
        }
        bits = func_10026800(bits, 1);
        prev = func_10026800(prev, 1);
    }
}
