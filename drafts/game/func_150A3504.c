// func_150A3504 (src/game/game_D0960.c): stage 3: full=314 text=312 reloc=0 shape=212 (352 vs 354 insns, frame 0xC0 vs 0xB0); D8AA clean rewrite replacing the m2c candidate (345): segment-vs-cylinder test with D8AACylinder (s16 x/y/z/radius/height, f32 yaw 0xC/pitch 0x10, sin/cos pitch 0x24/0x28, sin/cos yaw 0x2C/0x30), points[2][3] at 0x88, locals in target slot order (yMin 0xA4, yMax 0xA0, sinA 0x84, cosA 0x80, angle 0x7C, dx/dy/dz, dir 0x64, origin 0x58, disc 0x54, ..., hit 0x28, c, b 0x20, t1 0x1C, t2 0x18 = 36 words like the target). The rotation loop now matches once cos/sin are read into cosA/sinA per rotation (the p[] stores through the walking pointer otherwise kill the arg0 field loads). Remaining: loop pointer setup (target addiu v0/v1/a1 = sp+0x88/0x88/0xA0, the bound its own colored address; ours derives the bound from v1), and the post-loop block: ours colours the 0.0 constant (f16) and stores dir.y/dir.z twice (home + temps 0x24/0x2C), so the temp area adds 16 bytes; target stores origin/dir once each, keeps origin.y in fa1 (mov.s fa1,ft3), 0.0 in fa0. Next: bound variable (end = points[2]), then uopt_trace -l 5 on the post-loop FP candidates.
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern f32 D_8009F674;
extern f32 D_8009F678;

typedef struct D8AAVec3 {
    f32 x, y, z;
} D8AAVec3;

typedef struct D8AACylinder {
    s16 x;
    s16 y;
    s16 z;
    s16 radius;
    s16 height;
    u8 pad0A[2];
    f32 yaw;
    f32 pitch;
    u8 pad14[0x10];
    f32 sinPitch;
    f32 cosPitch;
    f32 sinYaw;
    f32 cosYaw;
} D8AACylinder;

s32 func_150A3504(D8AACylinder *arg0, D8AAVec3 *arg1, D8AAVec3 *arg2, D8AAVec3 *arg3) {
    f32 yMin;
    f32 yMax;
    f32 points[2][3];
    f32 sinA;
    f32 cosA;
    f32 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    D8AAVec3 dir;
    D8AAVec3 origin;
    f32 disc;
    f32 *p;
    f32 inv;
    f32 a;
    f32 sq;
    f32 k;
    f32 tNear;
    f32 tFar;
    f32 t;
    D8AAVec3 hit;
    f32 c;
    f32 b;
    f32 t1;
    f32 t2;

    dx = arg1->x - arg0->x;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    for (p = points[0]; p != points[2]; p += 3) {
        cosA = arg0->cosYaw;
        sinA = arg0->sinYaw;
        p[0] = dx * cosA - dz * sinA;
        dz = dz * cosA + dx * sinA;
        cosA = arg0->cosPitch;
        sinA = arg0->sinPitch;
        p[2] = dz * cosA - dy * sinA;
        p[1] = dy * cosA + dz * sinA;
        if (p == points[0]) {
            dx = arg2->x - arg0->x;
            dy = arg2->y - arg0->y;
            dz = arg2->z - arg0->z;
        }
    }
    origin.x = points[0][0];
    dir.x = points[1][0] - points[0][0];
    origin.y = points[0][1];
    dir.y = points[1][1] - points[0][1];
    origin.z = points[0][2];
    dir.z = points[1][2] - points[0][2];
    if (dir.y != 0.0f) {
        inv = 1.0f / dir.y;
        yMin = -points[0][1] * inv;
        yMax = (arg0->height - points[0][1]) * inv;
        if (yMax < yMin) {
            t = yMin;
            yMin = yMax;
            yMax = t;
        }
        if (yMax < 0.0f || yMin > 1.0f) {
            return 0;
        }
        if (yMin < 0.0f) {
            yMin = 0.0f;
        }
        if (yMax > 1.0f) {
            yMax = 1.0f;
        }
    } else {
        if (origin.y < 0.0f || arg0->height < points[0][1]) {
            return 0;
        }
        yMax = 1.0f;
        yMin = 0.0f;
    }
    a = dir.z * dir.z + dir.x * dir.x;
    if (a == 0.0f) {
        return 0;
    }
    b = 2.0f * (points[0][2] * dir.z + dir.x * points[0][0]);
    c = points[0][2] * points[0][2] + points[0][0] * points[0][0] - arg0->radius * arg0->radius;
    disc = b * b - c * (4.0f * a);
    if (disc < 0.0f) {
        return 0;
    }
    sq = sqrtf(disc);
    k = 0.5f / a;
    t1 = (-b + sq) * k;
    t2 = (-b - sq) * k;
    tNear = t1;
    tFar = t2;
    if (t2 < t1) {
        tNear = t2;
        tFar = t1;
    }
    if (tFar < 0.0f || tNear > 1.0f) {
        return 0;
    }
    if (tNear < 0.0f) {
        tNear = 0.0f;
    }
    if (tFar > 1.0f) {
        tFar = 1.0f;
    }
    if (tFar < yMin || yMax < tNear) {
        return 0;
    }
    t = (tNear < yMin) ? yMin : tNear;
    hit.x = dir.x * t + origin.x;
    hit.y = dir.y * t + origin.y;
    hit.z = dir.z * t + origin.z;
    angle = -(arg0->yaw * D_8009F674);
    sinA = func_150AD78C(angle);
    cosA = func_150AD780(angle);
    arg3->z = hit.z * cosA - hit.y * sinA;
    arg3->y = hit.y * cosA + hit.z * sinA;
    angle = -(arg0->pitch * D_8009F678);
    sinA = func_150AD78C(angle);
    cosA = func_150AD780(angle);
    arg3->x = hit.x * cosA - arg3->z * sinA;
    arg3->z = arg3->z * cosA + hit.x * sinA;
    arg3->x += arg0->x;
    arg3->y += arg0->y;
    arg3->z += arg0->z;
    return 1;
}
