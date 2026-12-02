// func_15152520 (src/game/game_17CAF0.c): stage 3: full=46 text=46 reloc=0 shape=46; ANSI u8 arg1 gives target's sw a1 home + andi s7 (no priority local, separate randomYaw); frame 0x108+ vs 0x100: target has 1 word above packet and 4 below (yaw, pitch, 2 nested-call temps), draft has extra words below packet. Block-scoping yaw/pitch did not change the frame.
void func_15152520(Game152520Config *arg0, u8 arg1, s32 arg2) {
    /* The 0x38-byte motion copy includes the descriptor's first four bytes. */
    struct {
        Game152520Motion motion;
        Game152520Descriptor descriptor;
    } packet;
    s32 count;
    u32 randomYaw;
    u32 randomPitch;

    packet.descriptor.field38 = 0;
    packet.descriptor.flags = arg0->flags | 2;
    packet.descriptor.field01 = 0;
    packet.descriptor.field02 = 1;
    packet.descriptor.field03 = -1;
    packet.descriptor.field04 = -1;
    packet.descriptor.field08 = arg0->field34;
    packet.descriptor.field0C = arg0->field38;
    packet.descriptor.field24 = 0x80;
    packet.descriptor.field28 = 0x20;
    packet.descriptor.field10 = 0;
    packet.descriptor.field14 = 0x220405;
    packet.descriptor.field18 = 0x40200;
    packet.descriptor.field2C = 0;
    packet.descriptor.field2D = 8;
    packet.descriptor.field1C = 1;
    packet.descriptor.field20 = 0x38;
    packet.descriptor.field3C = 0;
    packet.descriptor.field40 = 0;
    packet.descriptor.field41 = 2;
    packet.descriptor.position = arg0->position;
    packet.motion.jitter = arg0->jitter;
    packet.descriptor.firstColor = arg0->firstColor;
    packet.descriptor.secondColor = arg0->secondColor;
    packet.descriptor.field54 = arg0->field72;
    packet.descriptor.field56 = arg0->field74;
    packet.motion.mode = arg0->mode;
    count = randomU32() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            packet.descriptor.life = randomU32() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            packet.motion.angles.x = randomUnitFloat() * 360.0f;
            packet.motion.angles.y = randomUnitFloat() * 360.0f;
            packet.motion.angles.z = randomUnitFloat() * 360.0f;
            packet.motion.scale = randomUnitFloat() * arg0->scaleRange + arg0->scaleBase;
            randomYaw = randomU32();
            randomPitch = randomU32();
            yawPitchRadiusToVector(
                (s16)(randomYaw % (u32)(arg0->yawRange + 1) + arg0->yawBase),
                (s16)(randomPitch % (u32)(arg0->pitchRange + 1) + arg0->pitchBase),
                randomUnitFloat() * arg0->speedRange + arg0->speedBase,
                &packet.motion.direction);
            packet.motion.velocity.x = randomUnitFloat() * arg0->velocityRange.x + arg0->velocityBase.x;
            packet.motion.velocity.y = randomUnitFloat() * arg0->velocityRange.y + arg0->velocityBase.y;
            packet.motion.velocity.z = randomUnitFloat() * arg0->velocityRange.z + arg0->velocityBase.z;
            packet.motion.size = randomUnitFloat() * arg0->sizeRange + arg0->sizeBase;
            func_15157898((s32)&packet.descriptor, (s32)&packet, arg0->field3C,
                randomUnitFloat() * arg0->field44 + arg0->field40,
                0, 0, 0, arg1, arg2);
            count--;
        } while (count != 0);
    }
}
