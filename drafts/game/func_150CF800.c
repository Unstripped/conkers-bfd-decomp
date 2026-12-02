// func_150CF800 (src/game/game_FC9E0.c): stage 6: full=10 text=2 reloc=8 shape=8 (reloc = 4 hoisted float literals D_800A0864=1.6999999f 0x3FD99999, D_800A0868=1.79f, D_800A086C=0.404f, D_800A0870=0.333f -> .rodata+0..12 own placement); frame/callee-saved/ring all match except OR1 ori t6 vs t4 in packet.flags; holds 1 FAKE (s16)random cast. Natural form without the cast: full=19 (t5/t6 burned before OR2 in target = sign-narrowing of flags1 between the two ORs, no natural C found). Keys: state=&arg0->state before the if, s8 flags1 (frame word), phase=2.0f reuse for the mul.s fs0, block-scoped result, struct field order = sibling func_150CF680. Permuter 2x580s: only FAKE forms.
typedef struct D8TFC9E0Actor {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    GameFC9E0Position2 position;
    u8 pad18[0x58];
    GameFC9E0State state;
} D8TFC9E0Actor;

s32 func_150CF800(D8TFC9E0Actor *arg0) {
    f32 phase;
    GameFC9E0SpawnPacket packet;
    GameFC9E0Motion motion;
    GameFC9E0State *state;
    s8 flags1;
    s8 count;
    s8 selectedCount;
    s8 copiedCount;
    u32 random;

    state = &arg0->state;
    if (state->flags & 1) {
        state->phase += D_800A0860 * frameDelta;
        phase = state->phase;
        if (phase >= 1.0f) {
            state->phase = 1.0f;
            state->flags &= 0xFFFE;
            selectedCount = (randomU32() & 3) + 2;
            copiedCount = selectedCount;
            motion.height = arg0->position.y + 15.0f;
            count = copiedCount;
            packet.position = arg0->position;
            packet.field16 = 0xC;
            packet.field18 = 0x15;
            packet.color0 = 0;
            packet.color1 = 0xFF;
            packet.color2 = 0xFF;
            packet.color3 = 0xFF;
            packet.color5 = 0xFF;
            packet.color6 = 0xFF;
            packet.color7 = 0xFF;
            packet.color8 = 0xFF;
            packet.color9 = 0xFF;
            packet.field24 = 0;
            packet.field28 = 0x200004;
            packet.field2C = 0x9F0601;
            packet.field40 = 0;
            packet.field41 = 0xA;
            packet.field30 = 0x17;
            packet.field34 = 0x44;
            packet.field38 = 0x80;
            packet.field3C = 0x20;
            packet.field44 = maxPlayerIndex;
            packet.field48 = packet.field4C = 1.0f;
            packet.field50 = packet.field54 = 0.0f;
            if (selectedCount > 0) {
                phase = 2.0f;
                do {
                    void *result;

                    packet.color4 = randomU32() % 101 + 0x9B;
                    packet.selector = D_8008FCD0[2]();
                    random = randomU32();
                    yawRadiusToXZOffset((random % 65) - 0xA0, randomUnitFloat() * phase + 2.5f, &motion.x, &motion.y);
                    motion.z = randomUnitFloat() * 0.3330000042915344f + 0.40400001406669617f;
                    packet.scaleX = packet.scaleY = randomUnitFloat() * 1.7899999618530273f + 1.6999999284744263f;
                    packet.lifetime = randomU32() % 26 + 0x1E;
                    if (randomU32() & 1) {
                        flags1 = 2;
                    } else {
                        flags1 = 0;
                    }
                    if (randomU32() & 1) {
                        random = 4;
                    } else {
                        random = 0;
                    }
                    packet.flags = (s16)random | 1 | flags1 | 0x38; // FAKE: (s16) burns two ugen ring temps (t4/t5) so flags OR chain lands on t9/t7; target burns them after the first OR
                    result = func_1515548C(&packet, 0xD, 0, 0, 0x10, arg0->field0C, arg0->field01);
                    if (result != NULL) {
                        func_10022EC0((u8 *)result + 0x70, &motion, sizeof(motion));
                    }
                    count--;
                } while (count > 0);
            }
            phase = state->phase;
        }
        arg0->position.x = state->originX + phase * state->deltaX;
        arg0->position.y = func_15047D60(state->phase * D_800A0874) * -17.5f + 72.0f;
    }
    return 1;
}
