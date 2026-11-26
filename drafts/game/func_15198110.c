// func_15198110 (src/game/effects/characterflamethrower.c): stage 5: full=54 text=47 reloc=2 shape=41 (was 119); unparked #if0 candidate body with s32 angles/(u8) mask draft; left: motion/packet init schedule (target loads D_800A8AB0 into f2 first, 0.5f in f0, li t6/t7 after the D_800A8AC0 load; ours 0.5f in f12 and li t6 earlier), mul.s f12 vs f0 at D_800A8AD0, mtc1 zero/f6 placement; statement reorderings (swap AB0/AB4, fieldC first, move field8) tried: no gain; reloc = 0.8f literal needs .rodata placement (D_800A8AD8 value 0x3F4CCCCD)
void func_15198110(CharacterFlamethrowerActor *arg0, s32 arg1) {
    u8 *state;
    CharacterFlamethrowerFlamePoint *points;
    CharacterFlamethrowerFlamePoint *current;
    CharacterFlamethrowerFlameStyle *style;
    CharacterFlamethrowerFlamePacket packet;
    CharacterFlamethrowerFlameMotion motion;
    CharacterFlamethrowerFlamePoint *next;
    s32 nextIndex;
    s32 angleA;
    s32 angleB;
    f32 cosA;
    f32 sinA;
    f32 cosB;
    f32 sinB;
    f32 radius;
    void *result;

    state = (u8 *)arg0->state;
    points = arg0->points;
    *(f32 *)(state + 0x70) += *(f32 *)(state + 0x6C);
    current = (CharacterFlamethrowerFlamePoint *)((u8 *)points + arg1 * 0x24);
    style = &D_800A8710[state[0x69]];
    current->emitted = 1;
    nextIndex = arg1 + 1;
    if (arg1 + 1 == arg0->point_capacity) {
        nextIndex = 0;
    }
    if (*(f32 *)(state + 0x70) > 1.0f && nextIndex != arg0->point_end) {
        packet.field8 = 0;
        motion.field20 = D_800A8AB0;
        motion.field24 = D_800A8AB4;
        motion.field2C = 0;
        packet.fieldC = (D_800A8AB0 + D_800A8AB4) * 0.5f;
        motion.field58 = 8;
        motion.field5A = 0x20;
        motion.field4C = D_800A8AB8;
        motion.field50 = D_800A8ABC;
        motion.field54 = D_800A8AC0;
        motion.field48 = *(f32 *)(state + 0x40);
        motion.field0 = style->width * D_800A8AC4;
        motion.field4 = style->width * D_800A8AC8;
        motion.field1C = 0;
        packet.field14 = (motion.field0 + motion.field4) * 0.5f;
        motion.field8 = packet.field14;
        motion.fieldC = style->height * D_800A8ACC;
        motion.field10 = style->height * D_800A8AD0;
        motion.field14 = style->height * D_800A8AD4;
        motion.field1E = 0;
        packet.scale.x = 1.0f;
        packet.scale.z = 1.0f;
        packet.mode = 0x40000001;
        packet.field44 = 0xFF;
        packet.field45 = 0xFF;
        packet.scale.y = 0.0f;
        packet.field18 = (motion.fieldC + motion.field10) * 0.5f;
        motion.field18 = packet.field18;
        if (func_150ADA20() & 1) {
            packet.kind = 0x13;
        } else {
            packet.kind = 0x14;
        }
        packet.color[0] = 0;
        packet.color[1] = 0;
        packet.color[2] = 0;
        packet.color[3] = 0x68;
        packet.flags = 0x301;
        next = (CharacterFlamethrowerFlamePoint *)((u8 *)points + nextIndex * 0x24);
        motion.end = next->origin;
        motion.start = current->origin;
        do {
            angleA = func_150ADA20();
            angleA = (u8)(angleA & 0xFF);
            angleB = func_150ADA20();
            angleB = (u8)(angleB & 0xFF);
            cosA = func_151423D8(angleA - 0x40);
            sinA = func_151423D8(angleA);
            cosB = func_151423D8(angleB - 0x40);
            sinB = func_151423D8(angleB);
            radius = next->radius * 0.8f;
            packet.life = func_150ADA20() % (style->lifeRange + 1) + style->life;
            packet.start.x = next->position.x + radius * sinB * cosA;
            packet.start.y = next->position.y + -radius * cosB;
            packet.start.z = next->position.z + radius * sinB * sinA;
            packet.end.x = current->position.x + radius * sinB * cosA;
            packet.end.y = current->position.y + -radius * cosB;
            packet.end.z = current->position.z + radius * sinB * sinA;
            result = func_1513D524(&packet, 0xA, 0xB, 0, 9, ((func_150ADA20() & 1) ? 1 : 0) | 2, 0x5C, 0xFF, 0);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
            }
            *(f32 *)(state + 0x70) -= 1.0f;
        } while (*(f32 *)(state + 0x70) > 1.0f);
    }
}
