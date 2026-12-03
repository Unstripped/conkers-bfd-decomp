// func_15129C30 (src/game/game_1570E0.c): stage 6: full=19 text=17 reloc=2 shape=4 (D8AJ; parked in D8AJ copy; without the one FAKE (dist copy in the buttons&8 branch, permuter hint) full=27). Same size, frame 0x90, s0, branch shape, flags toggle, store order. Layout: u16 buttons + u8 index declared adjacently pack into ONE frame word (hit 10th word, dist 12th). flags toggle needs a named s32 flags local. Only D_800A3620 is a C literal (0.017453292f, ROM 3c8efa35: one rodata word read for yawRadians and pitchRadians, kept in f18 across s0 stores; reloc=2 is that label); D_800A3624/28/2C must stay externs (three 0.2f literals become one uopt constant candidate coloured f16; externs give accel in f12); other D_800A36xx text-identical either way (kept extern). strafe -=/+= turn gives sub.s/add.s with the 0.0 register. Final: lookX=targetX=x+dx; lookY=y+dy; targetZ=lookZ=z+dz; value390=0; targetY=lookY; Vec3 copy target=look. The FAKE raises dist's colouring priority above dz (target dz f18/dist f16). Remaining regalloc: nested-ternary cfe temp shared by the pitch/roll clamps (-l6: coloured first among FP, prio 5/8) takes f2 before the 89.5/45 constants; the target colours it f16 after accel f12 / 0.0 f14 / 89.5 f2 (needs prio below the constants); z+dz sum then f2 vs f16.
typedef struct D8AJVec3 {
    f32 x, y, z;
} D8AJVec3;

void func_15129C30(Game1570E0Camera *arg0) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 forward;
    f32 strafe;
    f32 stickX;
    f32 stickY;
    f32 speed;
    s32 flags;
    f32 hit;
    u16 buttons;
    u8 index;
    f32 dist;

    strafe = 0.0f;
    buttons = arg0->input->buttons;
    index = arg0->index;
    if (arg0->pressed & 0x400) {
        flags = arg0->flags;
        if (flags & 0x80000000) {
            arg0->flags = flags & 0x7FFFFFFF;
        } else {
            arg0->flags = flags | 0x80000000;
        }
    }
    if (!(arg0->flags & 0x80000000)) {
        if (arg0->input->x < -4 || arg0->input->x > 4) {
            stickX = arg0->input->x;
        } else {
            stickX = 0.0f;
        }
        if (arg0->input->y < -4 || arg0->input->y > 4) {
            stickY = arg0->input->y;
        } else {
            stickY = 0.0f;
        }
        speed = stickX / 80.0f;
        if (speed > 0.0f) {
            arg0->yaw -= speed * speed * unscaledFrameTicks;
        } else {
            arg0->yaw += speed * speed * unscaledFrameTicks;
        }
        arg0->yawRadians = arg0->yaw * 0.017453292f;
        speed = stickY / 80.0f * 7.0f;
        if (speed > 0.0f) {
            forward = speed * speed * unscaledFrameTicks;
        } else {
            forward = -speed * speed * unscaledFrameTicks;
        }
        if (buttons & 4) {
            speed = D_800A3624;
            D_80089560[index] += speed;
            arg0->y -= D_80089560[index] * unscaledFrameTicks;
        } else if (buttons & 8) {
            dist = D_800A3628;
            speed = dist; // FAKE: colours dist before dz
            D_80089560[index] += speed;
            arg0->y += D_80089560[index] * unscaledFrameTicks;
        } else {
            D_80089560[index] = 0.0f;
            speed = D_800A362C;
        }
        if (buttons & 0x8000) {
            D_80089580[index] += D_800A3630;
            arg0->pitch -= D_80089580[index] * unscaledFrameTicks;
        } else if (buttons & 0x4000) {
            D_80089580[index] += D_800A3634;
            arg0->pitch += D_80089580[index] * unscaledFrameTicks;
        } else {
            D_80089580[index] = 0.0f;
        }
        arg0->pitch = (arg0->pitch < -89.5f) ? -89.5f : (arg0->pitch > 89.5f) ? 89.5f : arg0->pitch;
        arg0->pitchRadians = arg0->pitch * 0.017453292f;
        if (buttons & 0x2000) {
            if ((buttons & 2) && (buttons & 0x2000)) {
                D_80089570[index] += speed;
                arg0->roll -= D_80089570[index] * D_800A3638;
            } else if ((buttons & 1) && (buttons & 0x2000)) {
                D_80089570[index] += speed;
                arg0->roll += D_80089570[index] * D_800A363C;
            } else {
                D_80089570[index] = 0.0f;
            }
        } else if (buttons & 2) {
            D_80089570[index] += D_800A3640;
            strafe -= D_80089570[index];
        } else if (buttons & 1) {
            D_80089570[index] += D_800A3644;
            strafe += D_80089570[index];
        } else {
            D_80089570[index] = 0.0f;
        }
        D_80089570[index] = (D_80089570[index] > 100.0f) ? 100.0f : D_80089570[index];
        D_80089580[index] = (D_80089580[index] > 8.0f) ? 8.0f : D_80089580[index];
        D_80089560[index] = (D_80089560[index] > 40.0f) ? 40.0f : D_80089560[index];
        arg0->roll = (arg0->roll < -45.0f) ? -45.0f : (arg0->roll > 45.0f) ? 45.0f : arg0->roll;
        dx = -func_15047D60(arg0->yawRadians);
        dz = -func_15047C00(arg0->yawRadians);
        arg0->x += dx * forward;
        arg0->z += dz * forward;
        arg0->x += -dz * strafe;
        arg0->z += dx * strafe;
        arg0->value344 = 0.0f;
        dx *= 600.0f;
        dz *= 600.0f;
        dist = sqrtf(dx * dx + dz * dz);
        dy = func_15047D60(arg0->pitchRadians) * dist;
        dx = func_15047C00(arg0->pitchRadians) * dx;
        dz = func_15047C00(arg0->pitchRadians) * dz;
        arg0->lookX = arg0->targetX = arg0->x + dx;
        arg0->lookY = arg0->y + dy;
        arg0->targetZ = arg0->lookZ = arg0->z + dz;
        arg0->value390 = 0.0f;
        arg0->targetY = arg0->lookY;
        *(D8AJVec3 *)&arg0->targetX = *(D8AJVec3 *)&arg0->lookX;
    } else {
        arg0->savedYaw = arg0->yaw;
    }
    arg0->yawCopy = arg0->yaw;
    arg0->yawRadiansCopy = arg0->yawRadians = arg0->yaw * D_800A3648;
    func_1510E7A4((s32)&arg0->result644, (s32)&arg0->result648, (s32)&hit, (s32)&arg0->ground,
                  (s32)&arg0->result640, 0, arg0->x, arg0->y, arg0->z, arg0->y, 0, 0, D_800A364C, arg0->y);
}
