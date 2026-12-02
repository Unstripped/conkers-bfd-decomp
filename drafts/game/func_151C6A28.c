// func_151C6A28 (src/game/game_1F3780.c): stage 2: full=197 text=185 reloc=2 shape=105; frame 0x140 vs 0x130, draft keeps arg0 in s0 where target keeps every param in its home (no callee-saved regs at all, like sibling func_151C62D0) and recomputes arg1*12 per table; not -O1 (tested), not K&R (tested), address-taken arg0 gives 2 home stores. Rest of body structurally matches.
void func_151C6A28(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Vec3f first;
    Vec3f second;
    Vec3f third;
    s32 transform;
    s32 inputs[3];
    f32 *outputs[3];
    s32 matrix;
    Vec3f position;
    void *entry;
    u8 *object;
    u8 *state;
    Game1F3780EffectPacket *original;
    s32 mode;
    Game1F3780EffectPacket packet;
    f32 deltaX, deltaY, deltaZ;

    if (arg0 != NULL && arg1 < 2 && func_15142A5C(arg0) == 0) {
        func_151D5148(arg0);
        matrix = *(s32 *)((u8 *)arg0 + 0x1D4);
        if (matrix != 0) {
            transform = D_800AAB00[arg1] + matrix;
            inputs[0] = (s32)((Vec3f *)D_800AAB08 + arg1);
            inputs[1] = (s32)((Vec3f *)D_800AAB38 + arg1);
            inputs[2] = (s32)((Vec3f *)D_800AAB50 + arg1);
            outputs[0] = &first.x;
            outputs[1] = &second.x;
            outputs[2] = &third.x;
            matrixTransformOffsets(inputs, (s32 *)outputs, transform, 3);
            third.x -= second.x;
            third.y -= second.y;
            third.z -= second.z;
            func_151D3F14(&first, arg2, arg3);
            func_151D4408(&second, &third, transform, arg0, 1.0f, arg2, arg3);
            func_151C6D70((s32)arg0, arg1, (s32)&first, -1, arg2, arg3);
            if (effectListFindByKind(*(void **)((u8 *)arg0 + 0x2F4), 0x1B, &entry) != 0) {
                object = *(u8 **)((u8 *)entry + 0x10);
                state = object + 0x28;
                if (object[0x9C] & 1) {
                    original = (Game1F3780EffectPacket *)(state + 0x10);
                    if (state[0x69] != 0) {
                        if (original->count >= 2) {
                            deltaX = original->position.x - first.x;
                            deltaY = original->position.y - first.y;
                            deltaZ = original->position.z - first.z;
                            position.x = deltaX * D_800AAC04 + first.x;
                            position.y = deltaY * D_800AAC04 + first.y;
                            position.z = deltaZ * D_800AAC04 + first.z;
                        } else {
                            position = original->position;
                        }
                        packet = *original;
                        packet.end = position;
                        if (original->count >= 2) {
                            mode = 0;
                        } else {
                            mode = 1;
                        }
                        func_150F7470(&first, NULL, 0, NULL, 0, (s32)&packet,
                                      D_800AAC08, D_800AAC0C, 500.0f, arg0,
                                      0, mode, 1, 0, 0x1A, -1, 0, 1, arg2, arg3);
                    }
                }
            }
        }
    }
}
