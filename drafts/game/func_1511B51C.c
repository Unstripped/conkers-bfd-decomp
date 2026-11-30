// func_1511B51C (src/game/game_1483E0.c): stage 3: full=41 text=41 reloc=0 shape=43 (186 vs 187 insns, frame 0x58 vs 0x50). D4B lever: acceleration's adjsave (2.0 = 6 refs / divisor 3, 8 live blocks) beat the fabsf(difference) cfe temp and velocity (1.78), took f2, pushed the cfe temp to f12 and angle to callee-saved f20 (old frame 0x60). Loading acceleration right after restitution (before restitution's default, this draft) adds 2 blocks (divisor 4): angle f12, desired f14, velocity f16, acceleration f18 now match, no f20. Remaining: the acceleration lwc1 sits before the restitution compare (target: at the join after restitution's default, copied into the bc1fl delay slot), 0.0f constant f2 / restitution f0 swapped vs target, one extra frame word. Alternative 'if (arg0->acceleration == 0.0f)' (savings 5) gives exact FP colours but a field-load CSE word (+8, Q1824) and loses f0 for 0.0f (full=69). Tried: literals for D_800A31BC/C0/C4/C8 (=0.45/0.05/0.01/0.01; text unchanged), ternaries (80), if/else defaults (76), int 0 compares (73/75), compare/operand swaps (95-100). Next: extend acceleration's range by >=2 CFG nodes without moving its load.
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
        acceleration = arg0->acceleration;
        if (restitution == 0.0f) {
            restitution = D_800A31BC;
        }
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
