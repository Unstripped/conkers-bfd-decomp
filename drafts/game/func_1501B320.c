// func_1501B320 (src/game/game_487D0.c): stage 6: full=42 text=41 reloc=0 shape=10; frame/slots/branch shape/tail match; remaining: 0.0f const colored f14 across sign ternary..2nd pitch wrap (target re-materialises mtc1 zero per compare) + schedule. Keys: z reuses cosYaw (colored f2), diff reused for the yaw delta (permuter; makes diff f16/360 f18/rate memory). Probe: adding FAKE 'if (D_800DCD30 == 0) {}' after the pitch update gives full=34 (only ugen FP temp ring differs: target yaw delta is a temp while reuse colors it f16); without reuse that FAKE gives 58
extern u8 D_800BEAC0;
extern struct108 *D_800DBFF0;
extern s32 D_800DBFF4;
extern f32 D_80096910;
extern f32 D_80096914;
extern f32 D_80096918;
extern f32 D_8009691C;
extern f32 D_800BE6C0[];
extern f32 D_800BE6D0[];
extern u8 D_800DCD30[4][3];
f32 func_15048A70(f32, f32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_1501B320(s32 arg0) {
    f32 sinPitch;
    f32 angle;
    f32 rad;
    f32 rate;
    f32 diff;
    f32 negSinYaw;
    f32 cosYaw;
    s32 sign;
    f32 target;
    f32 cosPitch;

    if (D_800BEAC0 == 0) {
        if (D_800DBFF0[arg0].unk698 != 0) {
            rate = D_80096910;
        } else if (D_800DBFF4 != 0) {
            rate = 1.0f;
        } else {
            rate = D_80096914;
        }
        angle = D_800DBFF0[arg0].unk388;
        target = D_800DBFF0[arg0].viewYawDegrees;
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        diff = (angle - D_800BE6C0[arg0]) * rate;
        D_800BE6C0[arg0] += diff;
        D_800BE6D0[arg0] = D_800BE6D0[arg0] + rate * func_15048A70(D_800BE6D0[arg0], target);
        if (D_800BE6D0[arg0] < 0.0f) {
            D_800BE6D0[arg0] += 360.0f;
        } else if (D_800BE6D0[arg0] >= 360.0f) {
            D_800BE6D0[arg0] -= 360.0f;
        }
        diff = func_15048A70(D_800BE6D0[arg0], target);
        if (fabsf(diff) > 90.0f) {
            sign = (diff < 0.0f) ? -1 : 1;
            D_800BE6D0[arg0] = target - sign * 90.0f;
        }
        if (D_800BE6D0[arg0] < 0.0f) {
            D_800BE6D0[arg0] += 360.0f;
        } else if (D_800BE6D0[arg0] >= 360.0f) {
            D_800BE6D0[arg0] -= 360.0f;
        }
        rad = D_800BE6C0[arg0] * D_80096918;
        negSinYaw = -func_15047D60(rad);
        cosYaw = func_15047C00(rad);
        rad = D_800BE6D0[arg0] * D_8009691C;
        sinPitch = func_15047D60(rad) * cosYaw;
        cosYaw = func_15047C00(rad) * cosYaw;
        D_800DCD30[arg0][0] = (s8)(sinPitch * 127.0f);
        D_800DCD30[arg0][1] = (s8)(negSinYaw * 127.0f);
        D_800DCD30[arg0][2] = (s8)(cosYaw * 127.0f);
    }
}
