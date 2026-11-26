// func_1513F114 (src/game/game_169510.c): stage 4: full=259 text=259 reloc=0 shape=129; frame 0x98 vs 0x90: only an extra saved $f22. Locals/temps layout now match (inline owner->buffers/templateData instead of slot/template locals; separate sign local instead of width reuse; 9 named words between sine and angle). Remaining: dirZ (adjsave 2.0) and dirX (2.0) both colour callee-saved (f20/f22); target gives dirX f20 and splits dirZ (ft5 before the calls, spilled to its home 0x84, reloaded once). Needs dirZ adjsave < firstUseCost (one more live unit -> bucket 4 -> 1.5, or one fewer ref); uopt -l5 shows post-call code as 3 varreflimit blocks 13-15. Permuter 900s from this base: 8640 -> 7332 (not reviewed).
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A51BC, D_800A51C0;
extern f32 D_800BE9A8;
extern f32 D_800DD1D8[], D_800DD1E8[];
void func_151D5D60(void *, s16, s32, void **, u8 *);

void *func_1513F114(Game169510ScaledOwner *owner, s16 arg1) {
    Game169510ScaledVertex *vertices;
    void *result;
    f32 directionZ, directionX;
    f32 lower, upper;
    f32 sine, cosine;
    f32 sign, widthCosine, widthSine;
    f32 lowerSine, lowerCosine, offset;
    f32 upperSine, upperCosine, angle;
    u8 fresh;

    func_151D5D60(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[arg1], owner->templateData, 0x40);
            func_10022EC0(owner->buffers[arg1] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    directionZ = D_800DD1D8[arg1];
    directionX = D_800DD1E8[arg1];
    lower = -(owner->sy * owner->height);
    upper = owner->height + lower;
    sign = -1.0f;
    angle = ((owner->rx - owner->x) * directionX -
             directionZ * (owner->rz - owner->z)) * D_800BE9A8;
    if (angle < 0.0f) {
        sign = 1.0f;
        angle = -angle;
    }
    angle = sqrtf(angle) * owner->sx;
    if (D_800A51BC < angle) {
        angle = D_800A51C0;
    }
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCosine = owner->width * cosine;
    widthSine = owner->width * sine;
    lowerSine = lower * sine;
    offset = widthCosine - lowerSine;
    vertices[0].x = (s32)(owner->x + offset * directionX);
    lowerCosine = lower * cosine;
    vertices[0].y = (s32)(owner->y + lowerCosine + widthSine);
    vertices[0].z = (s32)(owner->z - offset * directionZ);
    vertices[0].flag = 0;
    offset = -(widthCosine + lowerSine);
    vertices[1].x = (s32)(owner->x + offset * directionX);
    vertices[1].y = (s32)((owner->y + lowerCosine) - widthSine);
    vertices[1].z = (s32)(owner->z - offset * directionZ);
    vertices[1].flag = 0;
    upperSine = upper * sine;
    offset = -(widthCosine + upperSine);
    vertices[2].x = (s32)(owner->x + offset * directionX);
    upperCosine = upper * cosine;
    vertices[2].y = (s32)((owner->y + upperCosine) - widthSine);
    vertices[2].z = (s32)(owner->z - offset * directionZ);
    vertices[2].flag = 0;
    offset = widthCosine - upperSine;
    vertices[3].x = (s32)(owner->x + offset * directionX);
    vertices[3].y = (s32)(owner->y + upperCosine + widthSine);
    vertices[3].z = (s32)(owner->z - offset * directionZ);
    vertices[3].flag = 0;
    return result;
}
