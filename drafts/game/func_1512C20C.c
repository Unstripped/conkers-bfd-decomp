// func_1512C20C (src/game/game_157840.c): from .scratch/D8K/func_1512C20C_best.c
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 angleDeltaDegrees(f32, f32);

typedef union GameC20CVector {
    f32 value[3];
    u32 bits[3];
} GameC20CVector;

typedef struct GameC20CActor {
    u8 pad0[0x2A4];
    GameC20CVector previous;
    u8 pad2B0[0x48];
    GameC20CVector current;
    u8 pad304[0x78];
    f32 fallback_angle;
    u8 pad380[0x5B0];
    f32 angle;
    u8 pad934[4];
    f32 radius;
    GameC20CVector anchor;
    u8 pending;
} GameC20CActor;

void wrapDegreesInPlace(f32 *);
void vec3Scale(void *, f32, void *);
void vec3UnitDirection(void *, void *, void *);
void func_1508EF80(f32 *, f32 *, f32, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800895B0;

#define D8K_SQ(x) ((x) * (x))
void func_1512C20C(GameC20CActor *arg0) {
    f32 distance;
    f32 point[3];
    GameC20CVector direction;
    GameC20CVector unused;
    f32 delta;

    if (arg0->pending != 0) {
        delta = sqrtf(D8K_SQ(arg0->current.value[2] - arg0->anchor.value[2]) +
                      D8K_SQ(arg0->current.value[0] - arg0->anchor.value[0]));
        *(GameC20CVector *)point = arg0->current;
        if (delta < arg0->radius) {
            GameC20CVector previous;
            f32 opposite;
            f32 angle;

            previous = arg0->previous;
            previous.value[1] = 0.0f;
            point[1] = 0.0f;
            arg0->anchor.value[1] = 0.0f;
            vec3UnitDirection(&arg0->anchor, point, &direction);
            opposite = func_15048FC8(direction.value) - 180.0f;
            wrapDegreesInPlace(&opposite);
            vec3UnitDirection(&previous, point, &unused);
            vec3Scale(&direction, arg0->radius, &direction);
            point[0] = direction.value[0] + arg0->anchor.value[0];
            point[1] = 0.0f;
            point[2] = direction.value[2] + arg0->anchor.value[2];
            distance = sqrtf(D8K_SQ(previous.value[2] - point[2]) + D8K_SQ(previous.value[0] - point[0]));
            vec3Delta(point, &previous, &direction);
            angle = func_15048FC8(direction.value);
            wrapDegreesInPlace(&angle);
            arg0->angle = angle;
            delta = angleDeltaDegrees(opposite, angle);
            if (fabsf(delta) < 35.0f) {
                if (delta <= 0.0f) {
                    delta = 5.0f;
                } else {
                    delta = -5.0f;
                }
                func_1508EF80(point, arg0->anchor.value, delta, point);
            }
            D_800895B0 = distance;
            point[1] = arg0->current.value[1];
            arg0->current = *(GameC20CVector *)point;
        } else {
            D_800895B0 = 0.0f;
            arg0->angle = arg0->fallback_angle;
        }
    } else {
        D_800895B0 = 0.0f;
        arg0->angle = 0.0f;
    }
    arg0->pending = 0;
}
