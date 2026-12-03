// func_1513F114 (src/game/game_169510.c): stage 5: full=12 text=12 reloc=0 shape=10 (D8AE C; D8AJ diagnosis, parked in D8AJ copy). Derived rule (uopt spilltemps, guide ido-uopt-temp-slots): -l4 coloreditems [17,18,20,102 ls,111 lc,143 us,146 off2,187 uc], regions 18/20 = fresh block, 102/111 = nodes 13-14, 143/146/187 = nodes 14-15 (20-load cuts after v0 and after v2.y); bit-order emulation reproduces ours exactly (68 {v0,ls}, 64 {a1,lc}, 60 us-hole, 56 off2, 52 uc). Target layout 68 {v0, us coloured}, 64 {a1, uc}, 60 ls, 56 lc, 52 off2 needs bit order us < uc < ls < lc < off2 with all five PRE temps. offset3 f0: -l5 cosine R var (bit 68) is live in node 15 (v3.y's copy-propagated upper*cosine, bit 187) -> offset3 forbidden f0; target needs no counted cosine appearance in v3's node. Tried: E1 upperSine/upperCosine vars before v0 (us early+temp OK, but upper*cosine-of-R var is not copy-propagated -> coloured var, ls lands in 64); E2 dead seeds (bits early, but uc leaves coloreditems and seed loads move the cuts, frame -8); D1 uc var at v2.y (coloured f2, cuts move); permuter 600s on this draft: nothing below 274. Next: a C form whose uc chain is an original early chain without a surviving var (e.g. a second R-based product of cosine created before v0 that dies there).
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A51BC, D_800A51C0;
extern f32 frameDeltaInverse;
extern f32 cameraAngleSine[], cameraAngleCosine[];
void doubleBufferAcquire(void *, s16, s32, void **, u8 *);

void *func_1513F114(Game169510ScaledOwner *owner, s16 arg1) {
    Game169510ScaledVertex *vertices;
    void *result;
    f32 directionZ, directionX;
    f32 lower, upper;
    f32 sine, cosine;
    f32 sign, widthCosine, widthSine;
    f32 lateralSpeed, lowerCosine, offset;
    f32 upperSine, lowerSine, angle;
    u8 fresh;

    doubleBufferAcquire(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[arg1], owner->templateData, 0x40);
            func_10022EC0(owner->buffers[arg1] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    directionZ = cameraAngleSine[arg1];
    directionX = cameraAngleCosine[arg1];
    lower = -(owner->sy * owner->height);
    upper = owner->height + lower;
    lateralSpeed = ((owner->rx - owner->x) * directionX -
                    directionZ * (owner->rz - owner->z)) * frameDeltaInverse;
    sign = -1.0f;
    if (lateralSpeed < 0.0f) {
        sign = 1.0f;
        lateralSpeed = -lateralSpeed;
    }
    angle = sqrtf(lateralSpeed) * owner->sx;
    if (D_800A51BC < angle) {
        angle = D_800A51C0;
    }
    angle *= sign;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    widthCosine = owner->width * cosine;
    widthSine = owner->width * sine;
    offset = widthCosine - lower * sine;
    vertices[0].x = (s32)(owner->x + offset * directionX);
    lowerCosine = lower * cosine;
    vertices[0].y = (s32)(owner->y + lowerCosine + widthSine);
    vertices[0].z = (s32)(owner->z - offset * directionZ);
    vertices[0].flag = 0;
    lowerSine = lower * sine;
    offset = -(widthCosine + lowerSine);
    vertices[1].x = (s32)(owner->x + offset * directionX);
    vertices[1].y = (s32)((owner->y + lowerCosine) - widthSine);
    vertices[1].z = (s32)(owner->z - offset * directionZ);
    vertices[1].flag = 0;
    upperSine = upper * sine;
    offset = -(widthCosine + upperSine);
    vertices[2].x = (s32)(owner->x + offset * directionX);
    vertices[2].y = (s32)((owner->y + upper * cosine) - widthSine);
    vertices[2].z = (s32)(owner->z - offset * directionZ);
    vertices[2].flag = 0;
    offset = widthCosine - upperSine;
    vertices[3].x = (s32)(owner->x + offset * directionX);
    vertices[3].y = (s32)(owner->y + upper * cosine + widthSine);
    vertices[3].z = (s32)(owner->z - offset * directionZ);
    vertices[3].flag = 0;
    return result;
}
