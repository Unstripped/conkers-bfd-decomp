// func_151C6A28 (src/game/game_1F3780.c): stage 5 (D8O): full=6 text=6 reloc=2 shape=6 (vs 197); frame 0x130 OK. Rules: (1) target keeps arg0 in its home because the first use of an s-register costs clamp(0.25*CFG nodes,4,60) >= arg0 savings 8: early returns (29 nodes) + 3 FAKE goto ghost nodes (33) split arg0 (natural extra-node construct still unknown); (2) &D_800AAB38[arg1] on Vec3f arrays (ixa) gives the 3 separate *12; (3) 1.1f literal for D_800AAC04 (const candidate colours after the deltas: f14), block-scoped deltaX/Y/Z (the b;nop delay slot); (4) state from the entry->0x10 ilod is not copy-propagated (no spill word). Left: packet at sp+104 vs 100 = original=state+0x10 still a propagated expression item reserving a word (target has one more declared word above packet, no spill word); swc1/jal delay slot before func_151D4408. D_800AAC04 pool 1.1f (0x3F8CCCCD) owned if literal kept.
extern Vec3f D_800AAB38[], D_800AAB50[]; /* D8O: copy declares u8[]; retype so &D_800AAB38[arg1] is an ixa (no CSE of arg1*12) */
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

    if (arg0 == NULL) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (func_15142A5C(arg0) != 0) {
        return;
    }
    goto g0; // FAKE: ghost CFG node raises s-reg first-use cost (arg0 stays in its home)
g0:
    goto g1; // FAKE: ghost CFG node
g1:
    goto g2; // FAKE: ghost CFG node
g2:
    func_151D5148(arg0);
    matrix = *(s32 *)((u8 *)arg0 + 0x1D4);
    if (matrix == 0) {
        return;
    }
    transform = D_800AAB00[arg1] + matrix;
    inputs[0] = (s32)&((Vec3f *)D_800AAB08)[arg1];
    inputs[1] = (s32)&D_800AAB38[arg1];
    inputs[2] = (s32)&D_800AAB50[arg1];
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
    if (effectListFindByKind(*(void **)((u8 *)arg0 + 0x2F4), 0x1B, &entry) == 0) {
        return;
    }
    object = *(u8 **)((u8 *)entry + 0x10);
    state = *(u8 **)((u8 *)entry + 0x10) + 0x28;
    if (!(object[0x9C] & 1)) {
        return;
    }
    original = (Game1F3780EffectPacket *)(state + 0x10);
    if (state[0x69] == 0) {
        return;
    }
    if (original->count >= 2) {
        f32 deltaX, deltaY, deltaZ;

        deltaX = original->position.x - first.x;
        deltaY = original->position.y - first.y;
        deltaZ = original->position.z - first.z;
        position.x = deltaX * 1.1f + first.x;
        position.y = deltaY * 1.1f + first.y;
        position.z = deltaZ * 1.1f + first.z;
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
