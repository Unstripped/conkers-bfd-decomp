// func_150C2C00 (src/game/game_EF410.c): stage 6 (parked NON_MATCHING in D8L copy): full=49 text=9 reloc=40 shape=42; text diff only arg0<->vector s3/s2 swap (uopt priority tie 3.5/3.5, arg0 cand 2 wins). reloc 40 = 20 rodata literals D_800A02C0..D_800A030C (0x50 bytes, ROM order verified). Tried decl orders, timer spellings, f32* vector.
void func_150C2C00(GameEF410Emitter *arg0) {
    f32 *timer;
    Vec3f *vector;
    u8 *created;
    GameEF410Particle packet;
    f32 firstScale;
    f32 angle;
    f32 secondScale;
    f32 distance;

    timer = &arg0->field28[0];
    *timer += randomUnitFloat() * 20.0f * 1e-9f * frameDelta * 36447764.0f;
    if (*timer > 1.0f) {
        vector = (Vec3f *)cameraGetPosition(renderPlayerIndex);
        distance = vector->x * vector->x + vector->z * vector->z;
        if (2500000.0f < distance) {
            packet.maxC = 0x6231;
            packet.minC = 0x1A4D;
            packet.position[1] = -390.0f;
            packet.color[0] = 0;
            packet.color[1] = 0;
            packet.color[2] = 0;
            packet.color[3] = 255;
            packet.field2D = 255;
            packet.kindArg = 20;
            packet.layerArg = 1;
            packet.size = 4;
            packet.mode = 1;
            packet.effect = 25;
            packet.field3C = 0.0f;
            packet.field40 = 0.045f;
            packet.field44 = 0.7f;
            do {
                angle = randomUnitFloat() * 5.8659425f + 0.957204f;
                if (angleDifference(func_150484A0(vector->x, vector->z), angle) < 0.4f) {
                    sinCosScaled(angle, randomUnitFloat() * 1278.0f + 3900.0f,
                                 &packet.position[0], &packet.position[2]);
                    firstScale = (randomUnitFloat() * 1991.0f + 1985.0f) * 0.001f;
                    secondScale = randomUnitFloat();
                    packet.maxA = 22.6f * firstScale;
                    packet.minA = 13.786f * firstScale;
                    secondScale = (secondScale * 1493.0f + 3000.0f) * 0.001f;
                    packet.maxB = 57.969f * secondScale;
                    packet.minB = 42.714f * secondScale;
                    packet.alternateB = 118.763f * secondScale;
                    packet.life = randomU32() % 151U + 50;
                    packet.scale = randomUnitFloat() * 500.0f * 0.001f;
                    packet.field2C = randomU32() % 156U + 100;
                    created = func_15149550(packet.position, 10, 1, 0, arg0->fieldC, arg0->field1);
                    if (created != 0) {
                        func_10022EC0(created + 0x160, &angle, 4U);
                    }
                }
                *timer -= 1.0f;
            } while (*timer > 1.0f);
            return;
        }
        do {
            *timer -= 1.0f;
        } while (*timer > 1.0f);
    }
}
