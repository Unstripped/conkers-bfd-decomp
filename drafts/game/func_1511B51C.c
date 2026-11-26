// func_1511B51C (src/game/game_1483E0.c): stage 3: full=95 text=131 reloc=0 shape=47; frame 0x60 vs 0x50: angle gets callee-saved f20 (target f12 caller-saved, spilled around func_15048A70). Locals declared in target home order (velocity 0x4C, desired, angle, difference 0x40, restitution, acceleration, mode, sound, target 0x2C, fraction 0x28, flags, original 0x20, index 0x1C); 'arg0->mode &= 0xFFFC; arg0->mode |= mode;' fixes mode v0/target v1. Remaining: FP priorities (accel f2 vs target f18, restitution f18 vs f2, cfe call-result temp -56 coloured f12 forbidding angle).
void func_1511B51C(Game1483E0Rotation *arg0) {
    f32 velocity;
    f32 desired;
    f32 angle;
    f32 difference;
    f32 restitution;
    f32 acceleration;
    s32 mode;
    s32 sound;
    s32 target;
    f32 fraction;
    u32 flags;
    f32 original;
    s32 index;

    target = ((s16 *)&arg0->flags)[1];
    mode = arg0->mode & 3;
    original = (f32)target;
    desired = original;
    angle = arg0->angle;
    velocity = arg0->velocity;
    if ((mode == 0) || (mode == 1)) {
        desired = 0.0f;
    }
    if ((mode == 0) || (mode == 3)) {
        angle = desired;
        velocity = 0.0f;
    }
    if ((angle != desired) || (velocity != 0.0f)) {
        restitution = arg0->restitution;
        if (restitution == 0.0f) {
            restitution = D_800A31BC;
        }
        acceleration = arg0->acceleration;
        if (acceleration == 0.0f) {
            acceleration = 0.5f;
        }
        angle += velocity;
        difference = func_15048A70(angle, desired);
        if (fabsf(difference) < fabsf(velocity)) {
            velocity = -velocity * restitution;
            if (fabsf(velocity) < acceleration * D_800A31C0) {
                velocity = 0.0f;
                angle = desired;
                if (desired == 0.0f) {
                    mode = 0;
                } else {
                    mode = 3;
                }
            }
        } else if (difference > 0.0f) {
            velocity += (acceleration - velocity) * D_800A31C4;
        } else {
            velocity -= (acceleration + velocity) * D_800A31C8;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        arg0->mode &= 0xFFFC;
        arg0->mode |= mode;
    }
    arg0->velocity = velocity;
    if ((D_800BE9B4 != 0) || (angle != arg0->angle)) {
        arg0->angle = angle;
        sound = (arg0->flags >> 24) & 0xFF;
        if ((sound != 0) && (target != 0)) {
            index = sound - 1;
            fraction = fabsf((angle - original) / original);
            func_1518804C(index, fraction);
            func_15173C60((s32)((1.0f - fraction) * 255.0f), index);
        }
    }
}
