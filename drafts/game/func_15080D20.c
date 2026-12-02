// func_15080D20 (src/game/game_AE1D0.c): stage 4: full=125 text=125 reloc=0 shape=21; frame 0xD0, s0-s7/fs0-fs2 match. Remaining: ugen FP temp order from the first block (target pitch f4, D_8009CBD8 f10 => two temps allocated/freed between them; mine f4/f6), target spills position[0] to ugen slot 0x60 and computes height*heightScale before dx; s-register order of count/transform vs &local/&world. Tried 8 prologue orders, angle=pitch split, dx/dy/dz orders, inline radius; permuter best 1813 only moved 'position[0] += source->x' later.
s32 func_15080D20(s32 arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 radius;
    f32 sourceScale;
    f32 savedX;
    f32 position[3];
    GameAE1D0Actor *source;
    GameAE1D0Actor *target;
    GameAE1D0Bounds *bounds;
    s32 index;
    f32 local[3];
    f32 world[3];
    s32 count;
    s32 transform;
    GameAE1D0Sphere *sphere;
    u32 modelIndex;
    f32 convertedRadius;

    source = (GameAE1D0Actor *)arg0;
    target = arg1;
    sourceScale = source->scale;
    arg3 *= sourceScale;
    arg4 *= sourceScale;
    angle = source->pitch * D_8009CBD8;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    position[0] = 0.0f;
    position[1] = -arg3 * sine;
    position[2] = arg3 * cosine;
    angle = source->yaw * D_8009CBDC;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    savedX = position[0];
    position[0] = position[2] * sine + savedX * cosine;
    position[2] = position[2] * cosine + -savedX * sine;
    position[1] += source->y;
    position[2] += source->z;
    index = 0;
    position[0] += source->x;
    modelIndex = target->model;
    bounds = modelInfoTable[modelIndex];
    convertedRadius = (f32)(u32)bounds->radius;
    angle = convertedRadius * target->scale;
    dx = position[0] - target->x;
    dy = position[1] - (target->y + (f32)bounds->height * target->heightScale);
    dz = position[2] - target->z;
    if (angle * angle < dx * dx + dy * dy + dz * dz) {
        return 0;
    }
    count = D_8009CBCC[arg2];
    sphere = D_80086C60[arg2];
    transform = target->transform;
    if (count > 0) {
        arg2 = (s32)sphere;
        do {
            local[0] = ((GameAE1D0Sphere *)arg2)->x;
            local[1] = ((GameAE1D0Sphere *)arg2)->y;
            local[2] = ((GameAE1D0Sphere *)arg2)->z;
            matrixTransformOffset(local, world, transform + (((GameAE1D0Sphere *)arg2)->joint << 6));
            dx = position[0] - world[0];
            dy = position[1] - world[1];
            dz = position[2] - world[2];
            index++;
            convertedRadius = (f32)(u32)((GameAE1D0Sphere *)arg2)->radius;
            radius = convertedRadius * target->scale + arg4;
            if (!(radius * radius < dx * dx + dy * dy + dz * dz)) {
                if (target->suppressEffect == 0) {
                    func_1505D1C4(target->x, target->y, target->z, arg5,
                        (arg0 - (s32)&actors) / 0x32C, 0, 0, 0);
                }
                return ((GameAE1D0Sphere *)arg2)->joint + 1;
            }
            arg2 += sizeof(GameAE1D0Sphere);
        } while (index != count);
    }
    return 0;
}
