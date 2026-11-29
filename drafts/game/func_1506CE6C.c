// func_1506CE6C (src/game/game_981E0.c): stage 6: full=83 text=63 reloc=20 shape=20; reloc = own literal .rodata vs D_ labels (object .rodata[0:0x6C] = ROM 0x80099CD8..0x80099D44 incl. jtbl_80099CE8_game 18x4); frame, insn count, case layout, all FP regs match. Left: integer regalloc index/flag/cmd/base v1/t0/t1/v0 vs target t0/t1/t2/v1. HINT: deadsweep (extern-float form) found FAKE 'if (D_800CC5EC && D_800CC5EC) {}' right after 'base = ...0x1D4' -> full 16: the v0 D_800CC5EC load web spanning the then-branch is what forbids v0 for base/index; find the natural read of D_800CC5EC there (.scratch/D3W/ds_ce6c/best.c). Tried base expr, point var, index switch/ternary/if-else, s32 return on func_150A7960, permuter 600s.
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 func_150484A0(f32, f32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_15145974(void *, f32 *, f32 *);
void func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern void *D_800CC5EC;

void func_1506CE6C(void) {
    s32 index;
    s32 cmd;
    f32 pitch;
    f32 yaw;
    f32 distance;
    f32 speed;
    f32 outX;
    f32 outY;
    f32 scale;
    f32 outZ;
    f32 horizontal;
    f32 x;
    f32 y;
    f32 z;
    f32 angleY;
    f32 angleX;
    u8 *base;
    s32 flag;
    s32 extra;
    f32 *vector;
    f32 target[3];
    u8 *point;

    extra = 0;
    speed = 0.0f;
    pitch = 45.0f;
    distance = 323.0f;
    scale = 0.5f;
    yaw = (f32)(*(u16 *)(currentActor + 0x7A) + 0x4000) * 0.0054931640625f;
    cmd = commandArg;
    index = -1;
    flag = 0;
    vector = NULL;
    if (cmd == 5 || cmd == 9 || cmd == 10) {
        index = 3;
    }
    if (index != -1) {
        base = *(u8 **)(currentActor + 0x1D4);
        if (base != NULL) {
            point = base;
            point += index << 6;
            func_150A7960(point, 0.0f, 0.0f, 1.0f, &x, &y, &z);
            x -= *(f32 *)(point + 0x30);
            y -= *(f32 *)(point + 0x34);
            z -= *(f32 *)(point + 0x38);
            angleY = func_150484A0(x, z);
            horizontal = sqrtf(x * x + z * z);
            angleX = func_150484A0(y, horizontal);
            angleY *= 57.295776f;
            angleX *= 57.295776f;
            horizontal = angleX;
            if (angleY > 180.0f) {
                angleY -= 360.0f;
            }
            if (angleX > 180.0f) {
                horizontal = angleX - 360.0f;
            }
            yaw = angleY;
            pitch = horizontal;
        }
    } else {
        if (*(u8 **)(currentActor + 0x318) != NULL && *(s32 *)(*(u8 **)(currentActor + 0x318) + 0x2C) == 0x100) {
            pitch = *(f32 *)(*(u8 **)(currentActor + 0x318) + 0x780);
            if (pitch < 0.0f) {
                pitch = pitch * -0.5f + pitch * -0.2333f + 7.0f;
            } else {
                pitch = pitch * -0.5f + (60.0f - pitch) * 0.133f;
            }
            pitch *= 1.40625f;
        } else {
            pitch = -*(s8 *)(currentActor + 0x1D1);
        }
    }
    switch (cmd) {
    case 2:
    case 11:
    case 12:
    case 18:
        flag = 1;
        break;
    case 15:
        pitch *= 2.2f;
        pitch += 7.0f;
        speed = 3.3f;
        break;
    case 1:
        speed = 2.4f;
        break;
    case 3:
        distance = 500.0f;
        func_15145974((u8 *)D_800CC5EC + 0xE8, &yaw, &pitch);
        target[0] = *(f32 *)((u8 *)D_800CC5EC + 0xDC);
        target[1] = *(f32 *)((u8 *)D_800CC5EC + 0xE0);
        target[2] = *(f32 *)((u8 *)D_800CC5EC + 0xE4);
        flag = 1;
        vector = target;
        pitch = -pitch;
        break;
    case 6:
        flag = 1;
        pitch = 0.0f;
        distance = 500.0f;
        break;
    case 17:
        extra = 0x30;
        pitch = 0.0f;
        distance = 150.0f;
        break;
    case 4:
        distance = 250.0f;
        break;
    case 5:
    case 9:
    case 10:
        flag = 1;
        speed = 5.0f;
        distance = 593.0f;
        scale = 1.5f;
        break;
    }
    func_1505A184((s32)(pitch * 182.04445f) & 0xFFFF, distance, 0.0f, &outX, &outY, &outZ);
    outY = -outY;
    func_1506C460(yaw, outX, outY, speed, 100, cmd, 0.0f, scale, (s32)vector, extra, flag);
}
