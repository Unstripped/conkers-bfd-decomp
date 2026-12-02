// func_150ED298 (src/game/game_11A680.c): stage 3: full=59 text=57 reloc=2 shape=16 (203 vs 204 insns); D7K first pass. Frame 0xB8, matrix/x/y/z/height/distance/result/speedX/speedY homes match. Proven literal: D_800A1598 = 0.017453292f (arg1*K is CSE'd across the func_15047C00 call, spill temp sp+0x30); all 7 words D_800A1590..A8 (57.295776f, 5000.0f, 0.017453292f, 148.25f x2, 0.0067453627f, 57.295776f) are probably this function's literal pool. Int 2 (Q0270) reproduces mul.s by 2.0 in the discriminant. Remaining: target keeps discriminant (0xAC) and speedY (0x98) in memory and colours time in f2; ours colours speedY (adjsave 2.0) and copy-propagates discriminant, and time (1.33) loses. Also transform takes v1 in the target vs v0 here. Spellings of the then-branch (time/negSpeed/root forms) do not change the score. Next: find the C form where discriminant keeps a home (Q1771 ilod rule), e.g. array or struct members for speed/delta (tried: worse); permuter
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048408(f32);
f32 func_150484A0(f32, f32);
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);
extern f32 D_800A1590, D_800A1594, D_800A1598, D_800A159C;
extern f32 D_800A15A0, D_800A15A4, D_800A15A8;

f32 func_150ED298(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 transform;
    f32 root;
    f32 discriminant;
    f32 x;
    f32 y;
    f32 z;
    f32 negSpeed;
    f32 speedY;
    f32 speedX;
    f32 firstTime;
    f32 height;
    f32 distance;
    f32 secondTime;
    f32 result;
    f32 time;
    f32 matrix[16];
    f32 pitch;

    transform = *(s32 *)((u8 *)arg0 + 0x1D4);
    if (transform != 0) {
        func_151EFEB8(matrix, transform + 0xC0);
        matrixTransformPoint(matrix, 0.0f, 0.0f, 1.0f, &x, &y, &z);
        x -= matrix[12];
        y -= matrix[13];
        z -= matrix[14];
        pitch = func_150484A0(y, sqrtf(x * x + z * z)) * D_800A1590;
        arg1 = pitch;
        if (pitch > 180.0f) {
            arg1 = pitch - 360.0f;
        }
        x = matrix[12];
        y = matrix[13];
        z = matrix[14];
    } else {
        x = *(f32 *)((u8 *)arg0 + 0x14);
        y = *(f32 *)((u8 *)arg0 + 0x18);
        z = *(f32 *)((u8 *)arg0 + 0x1C);
    }
    height = arg3 - y;
    distance = sqrtf((arg2 - x) * (arg2 - x) + (arg4 - z) * (arg4 - z)) - arg5;
    if (distance < 100.0f) {
        distance = 100.0f;
    }
    result = D_800A1594;
    speedX = func_15047C00(arg1 * 0.017453292f) * D_800A159C;
    speedY = func_15047D60(arg1 * 0.017453292f) * D_800A15A0;
    discriminant = speedY * speedY + 2 * (height * -2.5f);
    if (discriminant > 0.0f) {
        root = sqrtf(discriminant);
        negSpeed = -speedY;
        firstTime = (negSpeed - root) / -2.5f;
        time = firstTime;
        if (firstTime > 0.0f) {
            secondTime = (negSpeed + root) / -2.5f;
            if (secondTime > 0.0f && firstTime < secondTime) {
                time = secondTime;
            }
        }
        if (time > 0.0f) {
            result = distance - time * speedX;
        }
    } else {
        result = (func_15048408(sqrtf(-2.0f * height * -2.5f) * D_800A15A4) * D_800A15A8 - arg1) * 1000.0f;
    }
    return result;
}
