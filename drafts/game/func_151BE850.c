// func_151BE850 (src/game/game_1EBD00.c): stage 5: full=110 text=111 reloc=0 shape=46 (D7N, base db0ba63f; was 114). LEVER (prototype of callees defined elsewhere; the lead applies it in game_1EBD00.c's top block): func_151BEEE0 must be declared like its definition in game_1EC390.c, (f32, ptr, s32, u8, u8, s32, s32, u8, s32) (game_1EBD00 says s32 for params 5 and 8), and effectModelSpawn param 7 is u8 (game_1844C0.c:124). DERIVED RULE: with the u8 5th parameter the caller passes arg4's lbu value with no u8->int conversion, so the value feeding the call is the parameter itself; uopt hints it to the first argument register that call leaves free (a0: the f32 first argument goes to f12, Q2039) and the compares get the v1 copy (move v1,a0 in the bnez slot) - the target's arg4 a0/v1 pair now matches exactly. Remaining: arg1 (lwc1 f0) and the 39.0f a2 argument are loaded in the flags-test node in the target (node-start loads of ranges that start at the (flags&4)||arg4==2 test, Q1827), ours at the then-arm start (bnezl/lwr); bits in v0 (ours v1, the shades index takes v0); packet constant t-ring order follows from those. Tried: inverted condition (else first, 144).
s32 effectModelSpawn(s32, s32, f32, s32, s32, s32, u8, s32);
s32 func_151BEEE0(f32, f32 *, s32, u8, u8, s32, s32, u8, s32);

s32 func_151BE850(Vec3f *arg0, f32 arg1, u8 arg2, u8 arg3, u8 arg4) {
    s32 result;
    s32 surface;
    s32 bits;
    Game1EBD00Packet packet;
    Game1EBD00Trail trail;
    Game1EBD00Shades shades;
    Vec3f offset;
    f32 scale;
    u8 shade;

    collisionSelectSet(0);
    surface = collisionLeafAt(arg0->x, arg0->z);
    if (arg4 >= 3) {
        return 0;
    }
    if ((gameFlags->flags & 4) || arg4 == 2) {
        shades = D_800AA8B0;
        trail.rate = arg1;
        packet.field3C = 0;
        packet.field40 = 0;
        packet.field41 = 0;
        packet.position = *arg0;
        trail.mode = arg2;
        scale = arg1 * D_800AA8DC;
        func_151436B4(scale, 0.0f, 39.0f, &offset.x);
        trail.position.x = arg0->x + offset.x;
        trail.position.y = arg0->y + offset.y - 40.0f;
        trail.position.z = arg0->z + offset.z;
        shade = shades.value[arg4];
        packet.shade = shade;
        bits = 0;
        if (arg3 != 0) {
            bits = 0x10;
        }
        packet.flags = bits | 0xE;
        packet.field01 = 1;
        if (currentLevel == 7) {
            packet.field02 = 6;
        } else {
            packet.field02 = 2;
        }
        packet.field04 = -1;
        packet.duration = 0x12C;
        packet.field08 = 0xA2;
        packet.field14 = 0x620405;
        packet.field0C = 8;
        packet.field18 = 0x40200;
        packet.field1C = 0x14;
        packet.field20 = 0x37;
        packet.field24 = 0x80;
        packet.field28 = 0x20;
        packet.field2D = 8;
        packet.color[0] = 0xFF;
        packet.color[2] = 0xFF;
        packet.field03 = 0;
        packet.field10 = 0;
        packet.field2C = 0;
        packet.color[1] = 0xFF;
        packet.color[3] = 0xFF;
        packet.color[4] = 0xFF;
        packet.color[5] = 0xFF;
        packet.color[6] = 0xFF;
        packet.color[7] = 0xFF;
        packet.surface = surface;
        result = effectModelSpawn((s32)&packet, 0, 1.0f, 3, 0xFF, 0x18, 0xFF, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x120, &trail, 0x18);
        }
    } else {
        result = func_151BEEE0(arg1, &arg0->x, 3, 0xFF, arg4, arg3, surface, 0xFF, 1);
    }
    return result;
}
