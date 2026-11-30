// func_151279A0 (src/game/camera/camera_camera.c): stage 5: full=32 text=32 reloc=0 shape=2; frame 0x78 and GPRs match (target local declared first, fall-off end so mode stays v0, limit local reused for D_800A358C and the clamp, 174 store first, state-2 head order buttons/angle/point.x/point.y/point.z from a 119-order scan). Remaining: destination copy-propagated (target+0x13C spilled to 0x28 instead of destination's home 0x30) and residual FP ring swaps. Tried: &target[0x13C], reload of 0x31C, assignment moved to the copy
s32 func_151279A0(u8 *arg0, u16 *arg1) {
    u8 *target;
    s32 mode;
    Vec3f point;
    Vec3f origin;
    f32 scale;
    Vec3f direction;
    f32 horizontal;
    s32 state;
    s32 buttons;
    f32 angle;
    f32 limit;
    Vec3f *destination;

    target = *(u8 **)(arg0 + 0x31C);
    mode = target[0x78];
    scale = (f32)frameTicks * D_800A3584;
    if (mode == 0xC || mode == 0x1B) {
        *arg1 |= 0x10;
    }
    if ((mode == 0x23 || mode == 0x24 || mode == 0x16 || mode == 0x12 ||
         mode == 0x18 || mode == 0x41 || mode == 0xC || mode == 0x14 ||
         mode == 0x3F || mode == 0x1B || mode == 0x1F || mode == 0x29) &&
        (*arg1 & 0x10) && target[0x197] == 0) {
        target[0x197] = 2;
        *(Vec3f *)(target + 0x13C) = origin;
        *(f32 *)(target + 0x174) = *(f32 *)(arg0 + 0x40) - 90.0f;
        *(f32 *)(target + 0x178) = 0.0f;
        *(f32 *)(target + 0x170) = 0.0f;
        *(f32 *)(target + 0x17C) = 0.0f;
        *(f32 *)(target + 0x180) = 0.0f;
        *(f32 *)(target + 0x16C) = *(f32 *)(target + 0x174);
        func_150627D4(arg0);
    }
    state = target[0x197];
    if (state == 0) {
        return 0;
    }
    if (state == 2) {
        buttons = *arg1;
        angle = (*(f32 *)(arg0 + 0x40) - 90.0f) * D_800A3588;
        point.x = *(f32 *)(arg0 + 0x14);
        point.y = *(f32 *)(arg0 + 0x18) + (f32)*(s16 *)(target + 0x114) * 0.75f;
        point.z = *(f32 *)(arg0 + 0x1C);
        origin = point;
        point.x = func_15047D60(angle) * 100.0f + origin.x;
        point.z = func_15047C00(angle) * 100.0f + origin.z;
        origin.y += *(f32 *)(arg0 + 0x18) - *(f32 *)(arg0 + 0x30);
        if (!(buttons & 0x10) || mode == 0) {
            target[0x197] = 0;
            func_150627D4(arg0);
            return 0;
        }
        limit = D_800A358C;
        *(f32 *)(target + 0x174) -= (f32)((s8 *)arg1)[2] * limit;
        *(f32 *)(target + 0x178) += (f32)((s8 *)arg1)[3] * limit;
        destination = (Vec3f *)(target + 0x13C);
        func_15048758((f32 *)(target + 0x174));
        if (mode == 0x1F || mode == 0x29) {
            limit = *(f32 *)(target + 0x178);
            *(f32 *)(target + 0x178) = limit < -20.0f ? -20.0f : limit > 80.0f ? 80.0f : limit;
        } else {
            limit = *(f32 *)(target + 0x178);
            *(f32 *)(target + 0x178) = limit < -80.0f ? -80.0f : limit > 80.0f ? 80.0f : limit;
        }
        func_15049688(target + 0x16C, *(f32 *)(target + 0x174), target + 0x17C, 6.0f, 8.0f, scale);
        func_15049688(target + 0x170, *(f32 *)(target + 0x178), target + 0x180, 6.0f, 8.0f, scale);
        direction.x = 1.0f;
        horizontal = func_15047C00(*(f32 *)(target + 0x170) * D_800A3590) * direction.x;
        direction.y = func_15047D60(*(f32 *)(target + 0x170) * D_800A3594) * direction.x;
        direction.x = horizontal;
        horizontal = func_15047C00(*(f32 *)(target + 0x16C) * D_800A3598) * direction.x;
        direction.z = func_15047D60(*(f32 *)(target + 0x16C) * D_800A359C) * direction.x;
        direction.x = horizontal;
        point.x = origin.x + horizontal;
        point.y = origin.y + direction.y;
        point.z = origin.z + direction.z;
        *(Vec3f *)(target + 0x148) = point;
        *destination = origin;
        *(Vec3f *)(target + 0x130) = direction;
        return 1;
    }
}
