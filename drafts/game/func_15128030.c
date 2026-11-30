// func_15128030 (src/game/camera/camera_camera.c): stage 5: full=7 text=7 reloc=0 shape=7; frame/regs match; only diff: target emits 'move a0,s0' (arg for func_15123568) at the case-2 head block (after the 0.0 fs0 reglod, so the beql delay slot is mtc1 zero,fs0) where ours emits it at the call after the snap if/else. Fixed: lerps as (end-start)*t+start, 0x820 store first in both reset blocks, 390 store after 2AC, dx declared before done (spill 0x28), fall-off returns on default/done paths. Tried: self/arg0 copies, transition-0x7F4 arg, arg-embedded ternary, deadsweep (3320 variants), permuter 600s: no hit
s32 func_15128030(u8 *camera) {
    f32 dx;
    s32 done;
    f32 dz;
    f32 angle;
    s16 timer;
    u8 *target;
    u8 *transition;

    transition = camera + 0x7F4;
    if (camera[0x23C] != 0) {
        *(f32 *)(camera + 0x820) = D_800A35A0;
        *(s16 *)(camera + 0x834) = 0;
        *(u16 *)(camera + 0x7F4) = 0;
        return 0;
    }
    switch (*(u16 *)transition) {
        case 0:
            return 0;
        case 1:
            target = *(u8 **)(camera + 0x3D0);
            dx = *(f32 *)(camera + 0x2F8) - *(f32 *)(target + 0x14);
            dz = *(f32 *)(camera + 0x300) - *(f32 *)(target + 0x1C);
            *(f32 *)(transition + 0x1C) = sqrtf(dx * dx + dz * dz);
            *(f32 *)(camera + 0x5E8) = 0.0f;
            *(f32 *)(camera + 0x660) = 0.0f;
            *(f32 *)(camera + 0x3A8) = 0.0f;
            *(f32 *)(camera + 0x65C) = 0.0f;
            *(f32 *)(camera + 0x83C) = *(f32 *)(camera + 0x2FC) - *(f32 *)(camera + 0x35C);
            func_15125594(camera);
            *(f32 *)(transition + 0x20) = *(f32 *)(camera + 0x37C);
            func_151287E0(camera, transition + 0x34, transition + 0x38);
            *(s16 *)(camera + 0x840) = *(u16 *)(transition + 0x40);
            *(f32 *)(transition + 0x3C) = 0.0f;
            *(u16 *)transition = 2;
            /* fallthrough */
        case 2:
            timer = *(s16 *)(camera + 0x840);
            done = timer == 0;
            if (camera[0x23C] != 0) {
                done = 1;
                *(f32 *)(transition + 0x3C) = 1.0f;
                *(s16 *)(camera + 0x840) = 0;
            } else {
                *(f32 *)(transition + 0x3C) = 1.0f - (f32)timer / (f32)(u32)*(u16 *)(transition + 0x40);
            }
            func_15123568(camera);
            *(f32 *)(transition + 0x28) = *(f32 *)(camera + 0x374);
            *(f32 *)(camera + 0x838) = *(f32 *)(camera + 0x348);
            *(f32 *)(transition + 0x10) = *(f32 *)(*(u8 **)(camera + 0x3D0) + 0x14);
            func_15124C38((struct108 *)camera, (f32 *)(transition + 0x14));
            angle = *(f32 *)(transition + 0x2C);
            *(f32 *)(transition + 0x18) = *(f32 *)(*(u8 **)(camera + 0x3D0) + 0x1C);
            if (angle < 0.0f) {
                do {
                    angle += 360.0f;
                } while (angle < 0.0f);
            }
            target = *(u8 **)(camera + 0x3D0);
            *(f32 *)(camera + 0x2A4) = *(f32 *)(target + 0x14);
            *(f32 *)(camera + 0x2A8) = *(f32 *)(target + 0x18);
            *(f32 *)(camera + 0x2AC) = *(f32 *)(target + 0x1C);
            *(f32 *)(camera + 0x390) = angle;
            if (angle < -360.0f) {
                do {
                    *(f32 *)(camera + 0x390) += 360.0f;
                } while (*(f32 *)(camera + 0x390) < -360.0f);
            }
            *(f32 *)(camera + 0x2BC) = (*(f32 *)(transition + 0x10) - *(f32 *)(transition + 0x4)) * *(f32 *)(transition + 0x3C) + *(f32 *)(transition + 0x4);
            *(f32 *)(camera + 0x2C0) = (*(f32 *)(transition + 0x14) - *(f32 *)(transition + 0x8)) * *(f32 *)(transition + 0x3C) + *(f32 *)(transition + 0x8);
            *(f32 *)(camera + 0x2C4) = (*(f32 *)(transition + 0x18) - *(f32 *)(transition + 0xC)) * *(f32 *)(transition + 0x3C) + *(f32 *)(transition + 0xC);
            if (*(s32 *)(camera + 0x2C) != 0x40) {
                angle = func_15048720(*(f32 *)(transition + 0x3C), *(f32 *)(transition + 0x20),
                                      *(f32 *)(transition + 0x2C));
                *(f32 *)(camera + 0x37C) = angle;
                *(f32 *)(camera + 0x39C) = angle * D_800A35A4;
            }
            D_800DC000 = (*(f32 *)(transition + 0x28) - *(f32 *)(transition + 0x1C)) * *(f32 *)(transition + 0x3C) + *(f32 *)(transition + 0x1C);
            D_800DC004 = (*(f32 *)(camera + 0x838) - *(f32 *)(camera + 0x83C)) * *(f32 *)(transition + 0x3C) + *(f32 *)(camera + 0x83C);
            *(f32 *)(camera + 0x5E8) = func_15048720(*(f32 *)(transition + 0x3C), 0.0f, *(f32 *)(transition + 0x34));
            *(f32 *)(camera + 0x3A8) = func_15048720(*(f32 *)(transition + 0x3C), 0.0f, *(f32 *)(transition + 0x38));
            if (done) {
                *(f32 *)(camera + 0x820) = D_800A35A8;
                *(s16 *)(camera + 0x834) = 0;
                *(u16 *)(camera + 0x7F4) = 0;
                *(s32 *)(camera + 0x84) |= 8;
            } else {
                *(s16 *)(camera + 0x840) -= frameTicks;
                if (*(s16 *)(camera + 0x840) < 0) {
                    *(s16 *)(camera + 0x840) = 0;
                }
                return 1;
            }
            break;
    }
}
