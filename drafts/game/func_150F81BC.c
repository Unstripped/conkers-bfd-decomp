// func_150F81BC (src/game/game_124920.c): stage 6 (D8W, base 86c885f0): full=41 text=35 reloc=4 shape=39 (unchanged C; lever: func_1513D2F0 void* prototype, literals 6.4814815f/4.712389f = D_800A1BF0/BF4). Derived rules: (1) uopt starts a new block at the vec3Normalize call statement (bb0 copies+delta, bb1 call); a coloured local-address constant is loaded at the START of the first block of its live range, so the target's 'addiu s2,sp,0x140' in the prologue means &delta is live in bb0 (ours: first use bb1 -> load before the call); pointer locals (p=&delta, reused vec pointer, delta[3]) are copy-propagated and do not move it; a call as a plain statement keeps the split. (2) as1: the target has a block barrier between the 6 source copies and the delta computation (as1probe: label before delta.x = 27; label + addu s2 moved to entry = 19); a C label 'next:;' gives the 27 but uopt then loads s2 after the label. (3) 20.0f takes f0 because no FP candidate interfering in bb3 holds f0 (0.0f colours f0 later); the target's f2 needs an f0-holder live in bb3 or a lower 20.0 adjsave than 0.0. Tried: scopes around copies/delta, do{}while(0), ok=call statement, K&R-free variants.
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct D8WGame124920TrailState {
    f32 *source;
    Vec3f emitter;
    f32 age;
} D8WGame124920TrailState;

typedef struct D8WGame124920Trail {
    u8 unknown0;
    u8 field1;
    u8 unknown2[0xA];
    u8 fieldC;
    u8 unknownD[0x13];
    Vec3f direction;
    u8 unknown2C[0xC];
    Vec3f position;
    u8 unknown44[0x12C];
    D8WGame124920TrailState trail;
} D8WGame124920Trail;

s32 func_150F81BC(D8WGame124920Trail *arg0) {
    D8WGame124920TrailState *trail;
    Vec3f delta;
    f32 length;
    f32 inverseLength;
    Vec3f direction;
    f32 stepX;
    f32 stepZ;
    f32 stepY;
    f32 count;
    GameF81BCPacket packet;
    GameF81BCMotion motion;
    f32 interval;

    arg0->position.x = arg0->trail.source[0];
    arg0->position.y = arg0->trail.source[1];
    arg0->position.z = arg0->trail.source[2];
    arg0->direction.x = arg0->trail.source[3];
    arg0->direction.y = arg0->trail.source[4];
    arg0->direction.z = arg0->trail.source[5];
    delta.x = arg0->position.x - arg0->trail.emitter.x;
    delta.y = arg0->position.y - arg0->trail.emitter.y;
    delta.z = arg0->position.z - arg0->trail.emitter.z;
    arg0->trail.age += frameDelta;
    if (vec3Normalize(&delta.x, &direction.x, &length, &inverseLength) != 0) {
        stepX = direction.x * 20.0f;
        stepY = direction.y * 20.0f;
        stepZ = direction.z * 20.0f;
        count = length * D_800A1BE0;
        trail = &arg0->trail;
        if (count > 1.0f) {
            interval = trail->age / count;
            func_15146078(&delta, &motion.first, &motion.second);
            packet.kind = 0x7A;
            packet.field1 = 0;
            packet.mode = 0x4404;
            packet.lifetime = 0xA;
            packet.field8 = 0;
            packet.fieldC = 0;
            packet.r = 0xFF;
            packet.g = 0xFF;
            packet.b = 0xFF;
            packet.a = 0xFF;
            motion.amplitude = D_800A1BE4;
            motion.offset = D_800A1BE8;
            packet.field18 = 0.0f;
            packet.field14 = 0.0f;
            motion.scale = D_800A1BEC;
            packet.velocity = *(Vec3f *)D_800A5480;
            packet.scaleX = 1.0f;
            packet.scaleY = 1.0f;
            packet.scaleZ = 1.0f;
            packet.flags = 0xCC0008;
            packet.field45 = 0xFF;
            packet.field46 = 0;
            packet.field47 = 6;
            packet.field48 = 0;
            packet.field4C = 0xFF;
            packet.field50 = 0;
            do {
                void *spawned;

                motion.rate = 4.712389f;
                motion.phase = 27.0f - trail->age;
                packet.position = trail->emitter;
                packet.alpha = motion.phase * 6.4814815f;
                spawned = func_1513D2F0(&packet, defaultVertexColors, 0x24, 0, 0, 0x21, 0, 0, 0, 0x2C,
                                        arg0->fieldC, arg0->field1);
                if (spawned != NULL) {
                    func_10022EC0((u8 *)spawned + 0x110, &motion, 0x2C);
                }
                trail->emitter.x += stepX;
                trail->emitter.y += stepY;
                trail->emitter.z += stepZ;
                trail->age -= interval;
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
    return 1;
}
