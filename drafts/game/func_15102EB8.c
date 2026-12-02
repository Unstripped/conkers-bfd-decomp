// func_15102EB8 (src/game/game_130240.c): stage 5: full=10 text=10 reloc=0 shape=10; parked NON_MATCHING in D8Q copy. Frame 0x98, callee-saved set and every register match; only the uopt temp area (templocs 0x38/0x34/0x30/0x2C) sits one word low because the C has one named register-only local too many (24 vs 23). fraction(t) must stay separate from scale (sqrt in else forbids f0) and from x (priority); ribbon set at entry makes uopt rematerialise addiu s0,0x110 at the join; scale reuse of x/y/z/lengthSquared, block scopes, register kw, inline t (operand order flips) all worse; permuter 600s only dropped 'parameter' (invalid).
typedef struct Game130240Vertex {
    s16 x, y, z, flags;
    u8 attributes[8];
} Game130240Vertex;

typedef struct Game130240Ribbon {
    u8 pad0[0x18];
    Vec3f start, end;
} Game130240Ribbon;

void *func_10022EC0(void *, const void *, u32);
s32 cameraGetPosition(s32);
void segmentClosestPoint(void *, void *, void *, void *, f32 *);
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_15102EB8(void *arg0, s16 arg1) {
    s32 camera;
    Vec3f endpoint;
    Vec3f direction;
    f32 fraction;
    Vec3f closest;
    f32 sideX, sideY, sideZ;
    f32 x, y, z;
    Game130240Vertex *output;
    void *result;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;
    Game130240Ribbon *ribbon;
    f32 scale;

    camera = cameraGetPosition(arg1);
    ribbon = (Game130240Ribbon *)((u8 *)arg0 + 0x110);
    if (!(((u8 *)arg0)[0x124] & 1)) {
        return NULL;
    }
    doubleBufferAcquire((u8 *)arg0 + 0x100, arg1, 0x40, (void **)&output, &fresh);
    result = output;
    if (output != NULL) {
        if (fresh != 0) {
            func_10022EC0(((void **)((u8 *)arg0 + 0x100))[arg1], (u8 *)arg0 + 0xC0, 0x40);
            func_10022EC0(((u8 **)((u8 *)arg0 + 0x100))[arg1] + 0x40, (u8 *)arg0 + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    fraction = *(f32 *)((u8 *)arg0 + 0x30);
    endpoint.x = ribbon->start.x + (ribbon->end.x - ribbon->start.x) * fraction;
    endpoint.y = ribbon->start.y + (ribbon->end.y - ribbon->start.y) * fraction;
    endpoint.z = ribbon->start.z + (ribbon->end.z - ribbon->start.z) * fraction;
    direction.x = endpoint.x - ribbon->start.x;
    direction.y = endpoint.y - ribbon->start.y;
    direction.z = endpoint.z - ribbon->start.z;
    segmentClosestPoint(&ribbon->start, &direction, (void *)camera, &closest, &parameter);
    x = closest.x - ((f32 *)camera)[0];
    y = closest.y - ((f32 *)camera)[1];
    z = closest.z - ((f32 *)camera)[2];
    sideX = direction.y * z - y * direction.z;
    sideY = direction.z * x - z * direction.x;
    sideZ = direction.x * y - x * direction.y;
    lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
    if (lengthSquared == 0.0f) {
        sideX = 0.0f;
        sideY = 0.0f;
        sideZ = 0.0f;
    } else {
        scale = *(f32 *)((u8 *)arg0 + 0x2C) / sqrtf(lengthSquared);
        sideX *= scale;
        sideY *= scale;
        sideZ *= scale;
    }
    output->x = (s16)(s32)(ribbon->start.x + sideX);
    output->y = (s16)(s32)(ribbon->start.y + sideY);
    output->z = (s16)(s32)(ribbon->start.z + sideZ);
    output->flags = 0;
    output++;
    output->x = (s16)(s32)(endpoint.x + sideX);
    output->y = (s16)(s32)(endpoint.y + sideY);
    output->z = (s16)(s32)(endpoint.z + sideZ);
    output->flags = 0;
    output++;
    output->x = (s16)(s32)(endpoint.x - sideX);
    output->y = (s16)(s32)(endpoint.y - sideY);
    output->z = (s16)(s32)(endpoint.z - sideZ);
    output->flags = 0;
    output++;
    output->x = (s16)(s32)(ribbon->start.x - sideX);
    output->y = (s16)(s32)(ribbon->start.y - sideY);
    output->z = (s16)(s32)(ribbon->start.z - sideZ);
    output->flags = 0;
    return result;
}
