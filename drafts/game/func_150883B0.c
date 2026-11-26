// func_150883B0 (src/game/game_B4080.c): stage 3: full=67 text=65 reloc=0 shape=10; old m2c candidate unchanged (not retried); frame 0x10 vs target 0x20: target keeps best and 0.0f in callee-saved f20/f22 while dx/dz/baseline take f14/f16/f18
void *func_150883B0(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3) {
    GameB4080SearchEntry *entry;
    GameB4080SearchEntry *other;
    GameB4080SearchActor *actor;
    GameB4080SearchActor *otherActor;
    GameB4080SearchActor *winner;
    f32 best;
    f32 baseline;
    f32 dz;
    f32 dx;
    f32 sign;
    f32 distance;
    s32 index;
    s32 byteOffset;
    s8 group;
    s8 actorIndex;

    if (D_800872A0 == 0) {
        return 0;
    }
    entry = (GameB4080SearchEntry *)(D_800872A0 + arg0 * 0x84);
    if (arg1 >= 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    dx = entry->directionC * sign;
    dz = entry->direction10 * sign;
    group = entry->group2F;
    actor = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + entry->actor31 * 0x32C);
    actorIndex = (s8)(actor->field124 - 1);
    baseline = -((dx * actor->field14) + (dz * actor->field1C));
    winner = 0;
    best = D_8009DA00;
    index = 0;
    if (D_800D2398 > 0) {
        byteOffset = 0;
        do {
            other = (GameB4080SearchEntry *)(byteOffset + D_800872A0);
            index++;
            if (actorIndex != other->actor31 &&
                (group == 0 || group == other->group2F)) {
                otherActor = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + other->actor31 * 0x32C);
                distance = (dx * otherActor->field14) + (dz * otherActor->field1C) + baseline;
                if (distance > 0.0f && distance < best) {
                    best = distance;
                    *arg2 = other->value0;
                    *arg3 = other->group2F;
                    winner = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + other->actor31 * 0x32C);
                }
            }
            byteOffset += 0x84;
        } while (index < D_800D2398);
    }
    return winner;
}
