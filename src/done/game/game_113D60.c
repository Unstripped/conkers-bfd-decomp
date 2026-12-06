#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_113D60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 */

typedef struct Game113D60Emission {
    f32 x, y, amplitudeX, amplitudeY;
    f32 phaseX, phaseY, speedX, speedY;
    f32 time, rate, remaining;
    Vec3f position;
    f32 scale;
    s16 duration, durationRange;
    u8 color;
} Game113D60Emission;
typedef struct Game113D60Effect {
    u8 pad0, kind;
    u8 pad2[0xA];
    u8 owner;
    u8 padD[0x1B];
    Game113D60Emission emission;
} Game113D60Effect;

typedef struct Game113D60Source {
    f32 chance;
    s8 start;
    s8 end;
    s8 motion;
    u8 pad7;
    s16 duration;
    s16 durationRange;
    u8 color;
    u8 padD[3];
} Game113D60Source;

typedef void (*Game113D60EndCallback)(Vec3f *, s32);
typedef void (*Game113D60StartCallback)(Vec3f *);
typedef void (*Game113D60MotionCallback)(Vec3f *, Vec3f *, Vec3f *, Game113D60Emission *);

void *func_10022EC0(void *, const void *, u32);
extern Game113D60StartCallback D_80088A20[];
extern Game113D60EndCallback D_80088A2C[];
extern Game113D60MotionCallback D_80088A34[];
extern Game113D60Source D_800A1190[];
extern f32 D_800A12F8;
extern f32 D_800A12FC;
extern f32 D_800A1300;
extern u8 cutsceneIndex;
extern u8 cutsceneState;
f32 randomUnitFloat();

void func_150E68B0(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    Game113D60Source *source;
    Vec3f end;
    Vec3f start;
    Vec3f delta;
    Game113D60Emission emission;
    Game113D60Effect *effect;

    if ((arg0 != 0) && ((cutsceneState != 1) || (cutsceneIndex != 9))) {
        source = &D_800A1190[arg3];
        if ((randomUnitFloat() < source->chance) && (source->start != -1)) {
            if (source->end != -1) {
                D_80088A2C[source->end](&end, arg0);
            } else {
                end.x = 0.0f;
                end.y = 0.0f;
                end.z = 0.0f;
            }
            if (source->start != -1) {
                D_80088A20[source->start](&start);
            } else {
                start.x = 0.0f;
                start.y = 0.0f;
                start.z = 0.0f;
            }
            delta.x = end.x - start.x;
            delta.y = end.y - start.y;
            delta.z = end.z - start.z;
            if ((delta.x != 0) || (delta.z != 0)) {
                if (source->motion != -1) {
                    D_80088A34[source->motion](&start, &end, &delta, &emission);
                } else {
                    emission.x = 0.0f;
                    emission.amplitudeX = 0.0f;
                    emission.phaseX = 0.0f;
                    emission.y = 0.0f;
                    emission.amplitudeY = 0.0f;
                    emission.phaseY = 0.0f;
                }
                emission.rate = randomUnitFloat() * D_800A12F8 + D_800A12FC;
                emission.remaining = 0.0f;
                emission.position = start;
                emission.time = 0.0f;
                emission.scale = (randomUnitFloat() * 100.0f + 150.0f) * D_800A1300;
                emission.duration = source->duration;
                emission.durationRange = source->durationRange;
                emission.color = source->color;
                effect = effectTimedCreateNoDraw(randomUnitFloat() * 70.0f + 30.0f, -1, 0xF, 1, 0xB, 0x44, 0xFF, 1);
                if (effect != NULL) {
                    func_10022EC0(&effect->emission, &emission, sizeof(emission));
                }
            }
        }
    }
}

f32 func_15047D60(f32);
f32 wrapFloatRange(f32, f32, f32);
void *func_150E5FD0(Vec3f *, Vec3f *, f32, f32, f32, u8, s32, u8, u8, s16, s8);
extern f32 frameDelta;

void func_150E6B84(Game113D60Effect *arg0) {
    Game113D60Emission *emission;
    f32 inverse;
    f32 time;
    f32 timeStep;
    f32 phaseStepX;
    f32 phaseStepY;
    f32 speedX;
    f32 speedY;
    s32 pad[2];
    Vec3f direction;
    f32 phaseX;
    f32 phaseY;
    f32 sineX;
    f32 sineY;
    f32 randomX;
    f32 randomY;
    u32 randomDuration;
    u32 randomColor;

    emission = &arg0->emission;
    emission->remaining += emission->rate * frameDelta;
    if (emission->remaining > 1.0f) {
        inverse = 1.0f / emission->remaining;
        time = emission->time + frameDelta;
        timeStep = time * inverse;
        speedX = emission->speedX * frameDelta;
        speedY = emission->speedY * frameDelta;
        phaseX = emission->phaseX;
        phaseY = emission->phaseY;
        phaseStepX = speedX * inverse;
        phaseStepY = speedY * inverse;
        do {
            sineX = func_15047D60(phaseX);
            sineY = func_15047D60(phaseY);
            yawPitchRadiusToVectorRadians(emission->x + sineX * emission->amplitudeX,
                emission->y + sineY * emission->amplitudeY, 5.0f, &direction.x);
            randomX = randomUnitFloat();
            randomY = randomUnitFloat();
            randomColor = randomU32();
            randomDuration = randomU32();
            func_150E5FD0(&emission->position, &direction, emission->scale,
                (randomX * 300.0f + 100.0f) * 0.1f,
                (randomY * 700.0f + 300.0f) * 0.1f,
                arg0->owner, arg0->kind, emission->color,
                randomColor % 86 + 0xAA,
                randomDuration % (emission->durationRange + 1) + emission->duration, -1);
            phaseX += phaseStepX;
            phaseY += phaseStepY;
            time -= timeStep;
            emission->remaining -= 1.0f;
        } while (emission->remaining > 1.0f);
        emission->phaseX = wrapFloatRange(phaseX, 6.2831855f, 0.0f);
        emission->phaseY = wrapFloatRange(phaseY, 6.2831855f, 0.0f);
        emission->time = time;
    }
}
f32 randomUnitFloat();                                /* extern */
typedef struct Game113D60Segment {
    Vec3f start;
    Vec3f end;
} Game113D60Segment;
extern Game113D60Segment *D_80088A44[];
extern Game113D60Segment *D_80088A3C;
extern Game113D60Segment *D_80088A40;
extern f32 D_800A130C;

void func_150E6E34(Vec3f *arg0) {
    Game113D60Segment *segment;
    f32 r;

    if (randomUnitFloat() < D_800A130C) {
        segment = D_80088A3C;
    } else {
        segment = D_80088A40;
    }
    r = randomUnitFloat();
    arg0->x = (segment->end.x - segment->start.x) * r + segment->start.x;
    arg0->y = (segment->end.y - segment->start.y) * r + segment->start.y;
    arg0->z = (segment->end.z - segment->start.z) * r + segment->start.z;
}
extern s32 D_800D9A20[];
extern void scenePointVolumeRandomPoint(s32 arg0, s32 arg1);

void func_150E6ED8(s32 arg0) {
    scenePointVolumeRandomPoint(D_800D9A20[randomU32() & 1], arg0);
}
void func_150E6F18(Vec3f *arg0) {
    Game113D60Segment *segment = D_80088A44[randomU32() % 6U];
    f32 t = randomUnitFloat();

    arg0->x = (segment->end.x - segment->start.x) * t + segment->start.x;
    arg0->y = (segment->end.y - segment->start.y) * t + segment->start.y;
    arg0->z = (segment->end.z - segment->start.z) * t + segment->start.z;
}
s32 effectListFindByKind();
typedef struct Game113D60Node {
    u8 pad0[0x38];
    Vec3f direction;
} Game113D60Node;
typedef struct Game113D60Model {
    u8 pad0[0x10];
    Game113D60Node *node;
} Game113D60Model;

void func_150E6FAC(f32 *arg0, u8 *arg1) {
    Game113D60Model *model;

    if (effectListFindByKind(*(s32 *)(arg1 + 0x2F4), 0x16, &model) != 0) {
        Game113D60Node *node;
        f32 radius;
        s16 angle;
        f32 cosine;
        f32 sine;

        radius = randomUnitFloat() * 100.0f + 80.0f;
        angle = randomU32() & 0xFF;
        cosine = byteAngleSin(angle - 0x40);
        sine = byteAngleSin(angle);
        node = model->node;
        arg0[0] = node->direction.x * -80.0f + *(f32 *)(arg1 + 0x14) + cosine * radius;
        arg0[1] = node->direction.y * -80.0f + *(f32 *)(arg1 + 0x18) + 100.0f;
        arg0[2] = node->direction.z * -80.0f + *(f32 *)(arg1 + 0x1C) + sine * radius;
    } else {
        arg0[0] = *(f32 *)(arg1 + 0x14);
        arg0[1] = *(f32 *)(arg1 + 0x18);
        arg0[2] = *(f32 *)(arg1 + 0x1C);
    }
}
void func_150E70CC(f32 *arg0, f32 *arg1) {
    arg0[0] = arg1[5];
    arg0[1] = arg1[6];
    arg0[2] = arg1[7];
}
/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);
extern f32 D_800A1310;
extern f32 D_800A1314;
extern f32 D_800A1318;
extern f32 D_800A131C;
extern f32 D_800A1320;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_150E70EC(s32 arg0, s32 arg1, void *arg2, void *arg3) {
    Vec3f *delta = arg2;
    Game113D60Emission *emission = arg3;
    f32 x;
    f32 z;

    emission->x = func_150484A0(delta->x, delta->z);
    emission->amplitudeX = randomUnitFloat() * D_800A1310;
    emission->phaseX = randomUnitFloat() * D_800A1314;
    emission->speedX = randomUnitFloat() * 0.5f;
    x = delta->x;
    z = delta->z;
    emission->y = func_150484A0(sqrtf(x * x + z * z), delta->y) - D_800A1318;
    emission->amplitudeY = randomUnitFloat() * D_800A131C;
    emission->phaseY = randomUnitFloat() * D_800A1320;
    emission->speedY = randomUnitFloat() * 0.5f;
}
f32 func_150484A0(f32, f32);                        /* extern */
extern f32 D_800A1324;
extern f32 D_800A1328;
extern f32 D_800A132C;
extern f32 D_800A1330;
extern f32 D_800A1334;
extern f32 D_800A1338;
extern f32 D_800A133C;

void func_150E71E4(s32 arg0, s32 arg1, void *arg2, void *arg3) {
    Vec3f *delta = arg2;
    Game113D60Emission *emission = arg3;

    emission->x = func_150484A0(delta->x, delta->z);
    emission->amplitudeX = D_800A1324;
    emission->phaseX = randomUnitFloat() * D_800A1328;
    emission->speedX = randomUnitFloat() * D_800A132C;
    emission->y = D_800A1330;
    emission->amplitudeY = D_800A1334;
    emission->phaseY = randomUnitFloat() * D_800A1338;
    emission->speedY = randomUnitFloat() * D_800A133C;
}
