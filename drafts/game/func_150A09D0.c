// func_150A09D0 (src/game/game_CDE80.c): stage 6: full=8 text=8 reloc=0 shape=0; only s5/s6 swap (index vs const 2: index adjsave 31/12=2.583 beats const2 30/12=2.5; target needs index unk1C 13, i.e. one more block in its range). Needs GameCDE80Zone.state u32, zone->state compared directly, camera byte 0x948 stored as u8 after 0x949, block-scoped camera ptr, remaining u32 reused for 2nd packed load.
/* Requires GameCDE80Zone.state declared u32 (was s32): makes the state constants 1/2 Ldt so the
   switch compare (li at,2) and D_800C35EA == 1 (li at,1) stay separate uncoloured constants. */
void func_150A09D0(s32 arg0) {
    u32 index;
    s32 offset;
    GameCDE80Zone *zone;
    u32 remaining;
    s32 player;
    s32 cameraOffset;

    for (index = 0, offset = 0; index < scenePointCount; index++, offset += 0x34) {
        zone = (GameCDE80Zone *)(scenePointTable + offset);
        switch (zone->flags >> 2) {
        case 2:
            if (zone->state == 1) {
                zone->state ^= 3;
            } else if (zone->state == 2) {
                func_1000FC18((zone->packed >> 16) & 0xFFFF, zone->x, zone->y, zone->z, zone->value);
                ((GameCDE80Zone *)(scenePointTable + offset))->state = 0;
            }
            if (D_800C35EA == 1 && func_150A1DA0((GameCDE80Actor *)&actors, offset + scenePointTable, 0) == 0) {
                func_150A23E4((void *)(offset + scenePointTable));
            }
            break;
        case 7:
            if ((zone->flags & 3) == 3) {
                zone->state = 0;
            } else {
                if (zone->state == 1) {
                    zone->state = 2;
                } else if (zone->state == 2 && func_1000E46C(zone->mode, 0, zone->value, 0) != 0) {
                    zone = (GameCDE80Zone *)(scenePointTable + offset);
                    if (func_1000E46C(zone->mode, 100, zone->packed, 0) != 0) {
                        ((GameCDE80Zone *)(scenePointTable + offset))->state = 0;
                    }
                }
            }
            break;
        case 4:
            if (zone->mode != 9) {
                remaining = zone->packed & 0xFF;
                if (remaining != 0) {
                    if (zone->disabled == 0) {
                        remaining--;
                    } else {
                        remaining = 0;
                    }
                    zone->packed = (zone->packed & ~0xFF) | remaining;
                    if (remaining == 0) {
                        zone = (GameCDE80Zone *)(scenePointTable + offset);
                        remaining = zone->packed;
                        D_800DDF5C[(remaining >> 8) & 0xFF] = 0;
                        zone->packed &= 0xFFFF0000;
                    }
                }
            }
            zone = (GameCDE80Zone *)(scenePointTable + offset);
            /* fallthrough */
        case 0:
            if (zone->mode == 12 && zone->disabled == 0) {
                for (player = 0, cameraOffset = 0; player <= maxPlayerIndex; player++, cameraOffset += 0x9A0) {
                    u8 *camera = (u8 *)(cameraOffset + cameras);

                    *(f32 *)(camera + 0x93C) = ((GameCDE80Zone *)(scenePointTable + offset))->x;
                    *(f32 *)(camera + 0x940) = ((GameCDE80Zone *)(scenePointTable + offset))->y;
                    *(f32 *)(camera + 0x944) = ((GameCDE80Zone *)(scenePointTable + offset))->z;
                    *(f32 *)(camera + 0x938) = ((GameCDE80Zone *)(scenePointTable + offset))->radius;
                    *(s8 *)(camera + 0x949) = ((GameCDE80Zone *)(scenePointTable + offset))->value;
                    *(u8 *)(camera + 0x948) = 1;
                }
            }
            break;
        }
    }
}
