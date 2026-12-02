// func_15191520 (src/game/game_1BDC20.c): stage 3: full=165 text=165 reloc=0 shape=82; with the retired tool's volatile FAKEs (full=212 without); frame 0x88 vs 0x80. Target keeps oldX/oldZ/oldY/oldVelY/accel/dy/dz in homes 0x60/0x64/0x68/0x44/0x40/0x74/0x78 (store at def, reload later), dx in f18 only, alive s8 in v1 with home 0x6F around calls: looks like uopt live-range splits under FP pressure, not volatile. Not attempted further (budget).
s32 func_15191520(u8 *arg0) {
    f32 dx;
    f32 dz;
    f32 dy;
    s8 alive;
    volatile f32 oldY; // FAKE: volatile keeps the uncoloured home store/reload
    volatile f32 oldZ; // FAKE: volatile keeps the uncoloured home store/reload
    volatile f32 oldX; // FAKE: volatile keeps the uncoloured home store/reload
    f32 position[3];
    f32 *motion;
    f32 damping;
    volatile f32 oldVelocityY; // FAKE: volatile keeps the uncoloured home store/reload
    volatile f32 acceleration; // FAKE: volatile keeps the uncoloured home store/reload

    oldY = *(f32 *)(arg0 + 0x38);
    oldX = *(f32 *)(arg0 + 0x110);
    motion = (f32 *)(arg0 + 0x110);
    oldZ = *(f32 *)(arg0 + 0x118);
    alive = 1;
    damping = *(f32 *)(arg0 + 0x120);
    *(f32 *)(arg0 + 0x110) = oldX * (damping * frameDelta);
    *(f32 *)(arg0 + 0x118) = oldZ * (damping * frameDelta);
    oldVelocityY = *(f32 *)(arg0 + 0x114);
    dx = (*(f32 *)(arg0 + 0x110) + oldX) * 0.5f * frameDelta;
    acceleration = *(f32 *)(arg0 + 0x11C) * frameDelta;
    dy = oldVelocityY * frameDelta + acceleration * frameDelta * 0.5f;
    dz = (*(f32 *)(arg0 + 0x118) + oldZ) * 0.5f * frameDelta;
    *(f32 *)(arg0 + 0x114) = oldVelocityY + acceleration;
    *(f32 *)(arg0 + 0x34) += dx;
    *(f32 *)(arg0 + 0x38) = oldY + dy;
    *(f32 *)(arg0 + 0x3C) += dz;
    *(f32 *)(arg0 + 0x40) += dx;
    *(f32 *)(arg0 + 0x44) += dy;
    *(f32 *)(arg0 + 0x48) += dz;
    *(f32 *)(arg0 + 0x40) = *(f32 *)(arg0 + 0x34) + (*(f32 *)(arg0 + 0x40) - *(f32 *)(arg0 + 0x34)) * motion[6];
    *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x38) + (*(f32 *)(arg0 + 0x44) - *(f32 *)(arg0 + 0x38)) * motion[6];
    *(f32 *)(arg0 + 0x48) = *(f32 *)(arg0 + 0x3C) + (*(f32 *)(arg0 + 0x48) - *(f32 *)(arg0 + 0x3C)) * motion[6];
    position[0] = *(f32 *)(arg0 + 0x34);
    position[1] = oldY - *(f32 *)(arg0 + 0x30);
    position[2] = *(f32 *)(arg0 + 0x3C);
    if (func_1514672C(position) == 0) {
        return 0;
    }
    if (collisionFindGround(position, 0, *(f32 *)(arg0 + 0x38) - *(f32 *)(arg0 + 0x30), (u8 *)motion + 0x38) != 0) {
        position[1] = motion[14];
        if (((u8 *)motion)[0x55] == 3) {
            func_151DBCBC(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * 0.25f,
                         arg0[0x5C], (s32)((u8 *)motion + 0x3C), position, arg0[0xC], arg0[1]);
        } else if (randomU32() & 1) {
            particleSplatSpawn(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * D_800A801C,
                         arg0[0x5C], (s32)((u8 *)motion + 0x3C), position, randomU32() % 41U + 0x50,
                         1, 1, 0, arg0[0xC], arg0[1]);
        } else {
            func_151DAB58(((u8 *)motion)[0x5C], *(f32 *)(arg0 + 0x2C) * *(f32 *)(arg0 + 0x30) * D_800A8020,
                         arg0[0x5C], position, 1, arg0[0xC], arg0[1]);
        }
        alive = 0;
    }
    return alive;
}
