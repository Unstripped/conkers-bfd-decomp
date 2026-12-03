// func_150511E8 (src/game/game_79F10.c): stage 3 (D8Y): full=98 text=103 reloc=0 shape=71; frame/homes match but the target has 2 more instructions (z is stored and reloaded at the join: z uncoloured in the tail; target also re-stores damping before the second func_1510F820). Lever found: the x-clamp test written as fabsf(x) > 1.0f (not absoluteX): the second fabsf kills the intrinsic's f0 result var (346), so gain = fabsf(z) is no longer copy-propagated into its compare and gain is coloured f14 as in the target (106 -> 98). Diagnosis (uopt_trace -l 5): damping/scale/rise have equal adjsave 0.5 and colour in bit order (damping f2, scale f12, rise f16); the target's damping f16 needs scale/rise coloured first or x/z (f16/f18 here) not interfering with damping's whole range (target x f18, z f12, the 1.0 constant f16 coloured before x). Untried: making x/z lower priority than the 1.0 constant (block counts), damping's range shape around the 0x100000 block.
typedef struct {
    u8 pad00[4];
    u8 kind;
    u8 pad05[0x23];
    f32 height;
    u8 pad2C[0x10];
    f32 speed;
    u8 pad40[0x49];
    u8 state;
    u8 pad8A[0x2E];
    f32 pitch;
    u8 padBC[8];
    f32 roll;
    u8 padC8[0x30];
    u32 flags;
    u8 padFC[0x68];
    f32 tiltX;
    f32 tiltZ;
    u8 pad16C[0x1C];
    void *surface;
    f32 position[3];
    u8 pad198[0x8E];
    u8 tiltScale;
} Game79F10Actor;

void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_1505210C(void *, f32, f32, f32 *, f32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 fabsf(f32);
f32 sqrtf(f32);
extern f32 D_800992D8, D_800992DC, D_800992E0;
extern f32 D_800992E4, D_800992E8, D_800992EC;
extern f32 D_800992F0, D_800992F4, D_800992F8, D_800992FC, D_80099300;
#pragma intrinsic(fabsf, sqrtf)
void func_150511E8(Game79F10Actor *arg0) {
    f32 x;
    f32 z;
    f32 normalX;
    f32 normalZ;
    f32 length;
    f32 result;
    f32 gain;
    f32 damping;
    f32 scale;
    f32 rise;
    f32 absoluteX;
    f32 pitch;
    u32 flag;

    if (arg0->height <= 0.0f) {
        gain = D_800992D8;
        damping = D_800992DC;
        scale = 35.0f;
        flag = arg0->kind;
        rise = D_800992E0;
        if (flag == 0x28 || flag == 0x77) {
            gain = D_800992E4;
            damping = D_800992E8;
            scale = 7.0f;
            rise = D_800992EC;
        }
        func_1510F820(arg0->surface, arg0->position, &normalX, &normalZ, &length, &x, &z);
        if (arg0->flags & 0x100000) {
            func_1510F820(arg0->surface, arg0->position, &normalX, &normalZ, &length, &x, &z);
            result = func_1505210C(arg0, x, z, &pitch, 50.0f);
            pitch *= gain;
            arg0->pitch = arg0->pitch + (pitch - arg0->pitch) * damping;
            arg0->roll = arg0->roll + (result * gain - arg0->roll) * damping;
        }
        if (!(arg0->flags & 0x80000)) {
            return;
        }
        flag = arg0->tiltScale;
        if (flag != 0) {
            scale = flag;
        }
        absoluteX = fabsf(x);
        if (absoluteX < D_800992F0 && fabsf(z) < D_800992F0) {
            z = x = 0.0f;
            length = D_800992F4;
        } else {
            flag = 0;
            gain = fabsf(z);
            if (fabsf(x) > 1.0f) {
                flag = 1;
                if (x < 0.0f) {
                    x = -1.0;
                } else {
                    x = 1.0;
                }
            }
            if (gain > 1.0f) {
                flag = 1;
                if (z < 0.0f) {
                    z = -1.0;
                } else {
                    z = 1.0;
                }
            }
            if (flag && arg0->kind == 0x77) {
                if (arg0->speed > 15.0f) {
                    arg0->speed *= D_800992F8;
                }
                if (arg0->state < 8) {
                    arg0->state = 6;
                }
            }
            length = sqrtf(x * x + z * z) * rise + D_800992FC;
            x *= scale;
            z *= scale;
        }
    } else {
        z = x = 0.0f;
        length = D_80099300;
    }
    func_1505A250(-x, -z, length, &arg0->tiltX, &arg0->tiltZ);
}
