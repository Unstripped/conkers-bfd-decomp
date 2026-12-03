// func_151AECA0 (src/game/game_1DC150.c): stage 2: full=235 text=227 reloc=8 shape=148 (423 vs 411 lines); Conker candidate kept (frame 0x160 matches). Main gap: ours colours the loop's float/int constants and addresses into s5-s8/f22-f30 (target only s0-s4 + fs0 and re-materialises 59.0/90.0/4.5/15.0/100.0/155.0 and &D_800A9DBC/C0 with lui each iteration). Q1962/Q2122 lever confirmed: ~24 ghost 'if (1) {}' nodes before the loop drop the saved set to the target's s0-s4+fs0, so the original has many more uopt CFG nodes (and ~17 more frame words: target 0x160 with only s0-s4 saved) -- likely nested calls inline in call args (cfe temps: angle spill at 0x6C, randomB at 0x70 match nested randomU32/randomUnitFloat arguments) plus macro-style blocks; all-inline v3 with u8 arg1 (gives sw a1,home + andi s3) frame 0x150, full=402. Untried: do{}while(0)/block-scoped temps per vector copy to add nodes+words naturally.
void func_151AECA0(Game1DC150Actor *arg0, s32 arg1, s32 arg2) {
    Game1DC150Hit hit;
    Game1DC150Params params;
    s16 angles[4];
    Vec3f top;
    Vec3f point;
    Vec3f center;
    Vec3f centerTop;
    f32 randomB;
    u32 angle;
    f32 randomA;
    s32 channel;
    s32 count;
    u32 colorA, colorB;

    channel = arg1 & 0xFF;
    if (arg0 == 0) return;
    collisionHitFromState(&hit, arg0);
    params.position.x = arg0->position.x;
    params.position.y = arg0->position.y;
    params.position.z = arg0->position.z;
    params.values[0] = D_800A9DA8;
    params.ranges[0] = 10;
    angles[1] = 255;
    angles[2] = -63;
    params.ranges[1] = 0;
    angles[0] = 0;
    angles[3] = 45;
    params.ranges[2] = 3;
    params.ranges[3] = 2;
    params.ranges[4] = 40;
    params.ranges[5] = 20;
    params.ranges[6] = 155;
    params.ranges[7] = 100;
    params.mode = 16;
    params.count = 15;
    params.word40 = 0;
    params.flags = 0;
    params.values[1] = D_800A9DAC;
    params.values[2] = D_800A9DB0;
    params.values[3] = D_800A9DB4;
    params.values[4] = 18.0f;
    params.values[5] = D_800A9DB8;
    params.scale = 0.5f;
    particleBurstEmit(angles, &params, &hit, 255, 1);
    count = (randomU32() % 6U) + 7;
    top.y = arg0->position.y + 100.0f;
    if (count != 0) {
        do {
            angle = randomU32();
            yawRadiusToXZOffset((s16) (angle & 255), randomUnitFloat() * 59.0f + 90.0f, &point.x, &point.z);
            point.x += arg0->position.x;
            top.x = point.x;
            point.z += arg0->position.z;
            top.z = point.z;
            if (collisionFindGround(&top, 0, arg0->position.y - 500.0f, &hit) == 0 || hit.kind == 3) return;
            point.y = hit.height + 10.0f;
            if (randomU32() & 1) {
                randomA = randomUnitFloat();
                particleSplatSpawn(0, randomA * 4.5f + 15.0f, (u32) (randomUnitFloat() * 100.0f + 155.0f) & 255, (s32) hit.vertices, &point.x, 100, 0, 1, 0, channel, arg2);
            } else {
                randomA = randomUnitFloat();
                func_151DAB58(0, randomA * D_800A9DBC + D_800A9DC0, (u32) (randomUnitFloat() * 100.0f + 155.0f) & 255, &point.x, 1, (u8) channel, arg2);
            }
            count--;
        } while (count != 0);
    }
    center.x = arg0->position.x;
    center.y = arg0->position.y;
    centerTop.x = center.x;
    center.z = arg0->position.z;
    centerTop.y = center.y + 100.0f;
    centerTop.z = center.z;
    if (collisionFindGround(&centerTop, 0, center.y - 500.0f, &hit) != 0 && hit.kind != 3) {
        center.y = hit.height + 10.0f;
        randomA = randomUnitFloat();
        randomB = randomUnitFloat();
        colorA = randomU32();
        colorB = randomU32();
        func_15136698((randomA * 30.0f + 90.0f) * D_800A9DC4, (randomB * 103.0f + 103.0f) * D_800A9DC8, ((colorA % 101U) + 155) & 255, ((colorB % 101U) + 100) & 255, (randomU32() % 56U) + 70, hit.vertices, &center, 0, 1, channel, arg2);
    }
}
