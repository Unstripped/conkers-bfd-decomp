// func_15145740 (src/game/game_16EE20.c): stage 4: full=65 text=63 reloc=0 shape=17; frame 0x40 exact, 141 insns. Locals reordered to target slots (yaw 3E, pitch 38, shifted 34, radius 30, pitchUnits, node, yawRadians 24, pitchRadians 20). Remaining: bnel t1,v1 operand order (ours v1,t1); target hoists lui a1,0x44FA (2000.0f arg) into entry block; pitch store+single reload (volatile gives lw a2 second load; target mfc1 a2 from reloaded f2); shiftedPitch/radius should be spilled register vars (target computes fa0 then swc1 in delay slot), plain f32 gives f20 callee-saved. Not tried: 0x96 == kind spelling, deadsweep, permuter.
void func_15145740(Game145740Actor *arg0, Vec3f *arg1,
                   Vec3f *arg2, Vec3f *arg3, f32 arg4) {
    s16 yaw;
    volatile f32 pitch;
    volatile f32 shiftedPitch;
    volatile f32 radius;
    s16 pitchUnits;
    Game145740Node *node;
    f32 yawRadians;
    f32 pitchRadians;

    pitchUnits = arg0->kind;
    if (pitchUnits == 0x96 && (node = arg0->node)->active != 0) {
        yaw = arg0->yaw + node->yaw;
    } else {
        node = arg0->node;
        if (node != 0) {
            yaw = arg0->yaw - node->rotation;
        } else {
            yaw = arg0->yaw;
        }
    }
    if (pitchUnits == 0x96 && node->active != 0) {
        pitchUnits = node->pitch + 0x400;
    } else {
        pitchUnits = arg0->pitch * 200;
    }
    pitch = pitchUnits * 0.0054931640625f;
    pitchRadians = pitch * D_800A56B4;
    func_1505A184(yaw, 2000.0f, pitch, &arg1->x, &arg1->z, &arg1->y);
    if (arg2 != 0) {
        arg2->y = func_15047C00(pitchRadians) * 1000.0f;
        radius = func_15047D60(pitchRadians) * 1000.0f;
        yawRadians = yaw * D_800A56B8;
        arg2->x = func_15047C00(yawRadians) * radius;
        arg2->z = func_15047D60(yawRadians) * -radius;
        if (arg3 != 0) {
            shiftedPitch = pitchRadians + arg4;
            arg3->y = func_15047C00(shiftedPitch) * 1000.0f;
            radius = func_15047D60(shiftedPitch) * 1000.0f;
            arg3->x = func_15047C00(yawRadians) * radius;
            arg3->z = func_15047D60(yawRadians) * -radius;
        }
    }
}
