// func_151BE850 (src/game/game_1EBD00.c): stage 5: full=114 text=115 reloc=0 shape=47 (D7I, base 0144d7ad). Conker candidate cleaned (&offset.x for the f32 * param) and single-exit: result = effectModelSpawn(...) / else result = func_151BEEE0(...); return result; (target's b with or v0,s0 delay = as1 retarget of the shared return). Frame 0xC8 and instruction count match. Remaining: target loads arg4 into a0 and splits a copy into v1 for the ==2 test (ours v1 only); arg1 (lwc1 f0) and the 39.0f argument (lui a2) are coloured from the flags-test block in the target (ours at L8E0); packet constant ring/schedule follows. Permuter 600s (4075 -> 3255) found only steers: trail.position.y = arg0->y; trail.position.y = (trail.position.y + offset.y) - 40.0f; and packet.flags = bits; packet.flags |= 0xE. Next: uopt_trace arg4's live range split and why the 39.0f constant/arg1 ranges start in the test block (anticipation into both successors).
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
