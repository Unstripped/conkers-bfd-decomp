// func_150511E8 (src/game/game_79F10.c): stage 6: full=106 text=113 reloc=0 shape=74; frame/homes/instr count match; x/z/1.0-literal literal types fixed (x=+-1.0 double literal), remaining FP colouring: target colours x f18/z f12 with z split (uncoloured in tail), damping f16/scale f2/rise f12; flags reload order. Permuter 600s found only semantic-breaking hints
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
            if (absoluteX > 1.0f) {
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
