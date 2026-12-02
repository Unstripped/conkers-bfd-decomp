// func_151B3FDC (src/game/effects/holtenrope.c): stage 3: full=73 text=65 reloc=4 shape=50 (D7I, base 0144d7ad). Rewritten from the matched sibling func_151B3CF0 (Vec3f delta/mid/a/b, nx/nz, px/py, distSq/dist/r, ux/uy, h, angle loop; radius check vs doubledRadiusSquared returns func_151B3A7C). Frame 0x118 and every stack home match only with untagged pads (pad1[2] after nz, pad2[6] after py, pad3[2] last): the original declares ~10 more named locals at those positions. Remaining: extra callee-saved s4 because &D_800AA3B4 (adjsave 5.0) ties with the LFTR bound 0xF0 (5.0) and the lower bit takes s3 first; the target colours only 0xF0 (s3) and keeps lui at/lwc1 per iteration. Also D_800AA3B0 threshold f16 vs target f18 (swapped with secondaryState.z) and the target loads it in the prologue; a 'threshold = D_800AA3B0;' local adds a frame word and does not move it. Next: make the angle step's address constant lose the tie (step read in another block / step through a local), then replace pads with the real locals.
s32 func_151B3FDC(HoltenRopeEffect *effect) {
    Vec3f delta;
    Vec3f mid;
    Vec3f a;
    Vec3f b;
    f32 inv;
    f32 nx;
    f32 nz;
    f32 pad1[2];
    f32 px;
    f32 py;
    f32 pad2[6];
    f32 r;
    f32 dist;
    f32 distSq;
    f32 ux;
    f32 uy;
    f32 h;
    f32 angle;
    f32 s;
    f32 c;
    f32 cr;
    f32 sh;
    f32 t;
    s32 i;
    HoltenRopePoint *point;
    s32 pad3[2];

    delta.x = effect->secondaryState.x - effect->primaryState.x;
    delta.y = effect->secondaryState.y - effect->primaryState.y;
    delta.z = effect->secondaryState.z - effect->primaryState.z;
    if ((D_800AA3B0 < fabsf(delta.x)) || (D_800AA3B0 < fabsf(delta.z))) {
        mid.x = effect->primaryState.x + (delta.x * 0.5f);
        mid.y = effect->primaryState.y + (delta.y * 0.5f);
        mid.z = effect->primaryState.z + (delta.z * 0.5f);
        a.x = effect->primaryState.x - mid.x;
        a.y = effect->primaryState.y - mid.y;
        a.z = effect->primaryState.z - mid.z;
        b.x = effect->secondaryState.x - mid.x;
        b.y = effect->secondaryState.y - mid.y;
        b.z = effect->secondaryState.z - mid.z;
        inv = 1.0f / sqrtf((delta.x * delta.x) + (delta.z * delta.z));
        nx = delta.z * inv;
        nz = delta.x * inv;
        px = ((b.z * nx) + (b.x * nz)) - ((a.z * nx) + (a.x * nz));
        py = b.y - a.y;
        distSq = (px * px) + (py * py);
        dist = sqrtf(distSq);
        inv = 1.0f / dist;
        r = dist * 0.5f;
        ux = px * inv;
        uy = py * inv;
        if (effect->doubledRadiusSquared < distSq * 0.25f) {
            return func_151B3A7C(effect);
        }
        h = sqrtf(effect->doubledRadiusSquared - distSq * 0.25f);
        angle = 0.0f;
        for (i = 0; i < 10; i++) {
            point = &effect->points[i];
            s = func_15047D60(angle);
            c = func_15047C00(angle);
            cr = r * c;
            sh = h * s;
            t = (cr * ux) - (sh * uy);
            point->position.x = (t * nz) + mid.x;
            point->position.y = ((cr * uy) - (sh * ux)) + mid.y;
            point->position.z = (t * nx) + mid.z;
            angle += D_800AA3B4;
        }
    }
    return 1;
}
