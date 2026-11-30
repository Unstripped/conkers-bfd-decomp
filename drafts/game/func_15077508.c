// func_15077508 (src/game/game_A28B0.c): stage 3: full=186 text=189 reloc=0 shape=58 (frame 0x88 matches via pad locals 0x68-0x5C/0x54/0x50 between choice and best). Main diffs: (1) target keeps 'target' (sp+0x84) uncolored in memory (init sw 0xFF first, lw at each join) but uopt colours it here (a0, adjsave 1.57); 'volatile s32 target' gives full=158 but reloads it twice after getPathNodePosition where the target loads once into v1 -> not volatile, an uncoloured plain local (find why: more interference/longer range?). (2) target keeps a dead 'if (pad1E5[0x2B] != 0xFF) {}' as 'beq s1,a0,next' (Q1317: needs an arm store only as1 removes); plain empty if and dead-local bodies vanish. (3) constant 1 in a2 / &scriptOperand0 in a3 and 0x20F kept in v1/a0 follow from (1).
void func_15077508(void) {
    s32 target;
    f32 x;
    f32 y;
    f32 z;
    s8 first_flag;
    s8 second_flag;
    s32 index;
    s32 choice;
    s32 pad68;
    s32 pad64;
    s32 pad60;
    s32 pad5C;
    f32 best;
    f32 random;
    s32 pad50;
    f32 width;
    f32 dx;
    f32 dz;
    f32 length;
    u8 *node;

    target = 0xFF;
    if (scriptOperand0 != 1) {
        if (currentActor->pad1E5[0x2C] == currentActor->pad1E5[0x2A]) {
            *(s16 *)((u8 *)currentActor + 0x216) = 0;
            *(s32 *)((u8 *)currentActor + 0x25C) |= 0x800;
            return;
        }
        if (currentActor->pad1E5[0x2C] == 0xFF) {
            *(s16 *)((u8 *)currentActor + 0x216) = 0;
        }
    }
    *(s32 *)((u8 *)currentActor + 0x25C) &= ~0x800;
    if (pathPointCounts[currentActor->pad10F[0x30]] - 1 > 0) {
        second_flag = 0;
        first_flag = 0;
        if (currentActor->pad1E5[0x2C] != 0xFF) {
            first_flag = 1;
        }
        if (currentActor->pad1E5[0x2D] != 0xFF) {
            second_flag = 1;
        }
        if (currentActor->pad1E5[0x2A] == 0xFF) {
            if (scriptOperand0 == 1) {
                second_flag = 0;
                first_flag = 0;
                target = currentActor->pad1E5[0x2B];
            }
            if (target == 0xFF) {
                target = func_15086098(currentActor->position_x, currentActor->position_y, currentActor->position_z,
                                       first_flag, second_flag, &currentActor->pad1E5[0x2C],
                                       &currentActor->pad1E5[0x2D]);
            }
        } else if (currentActor->pad1E5[0x2A] != 0xFF) {
            if (scriptOperand0 == 1) {
                choice = 0xFF;
                if (currentActor->pad1E5[0x2B] != 0xFF) {
                }
                best = 10.0f;
                node = pathNodes + currentActor->pad1E5[0x2A] * 16;
                for (index = 0; index != 5; index++) {
                    if (node[9] != 0xFF && currentActor->pad1E5[0x2B] != node[9]) {
                        random = randomUnitFloat();
                        if (random < best) {
                            best = random;
                            choice = node[9];
                        }
                    }
                    node++;
                }
                target = choice;
                if (choice == 0xFF) {
                    *(s32 *)((u8 *)currentActor + 0x25C) |= 0x800;
                    target = currentActor->pad1E5[0x2B];
                }
            } else {
                target = func_15086364(currentActor->pad1E5[0x2A], first_flag, second_flag,
                                       &currentActor->pad1E5[0x2C], &currentActor->pad1E5[0x2D]);
            }
        }
        if (target != 0xFF) {
            currentActor->pathIndex = 0;
            if (getPathNodePosition(target, &x, &y, &z) != 0) {
                *(s16 *)((u8 *)currentActor + 0x216) = D_800D2354;
                currentActor->pad1E5[0x2B] = currentActor->pad1E5[0x2A];
                currentActor->pad1E5[0x2A] = target;
                width = (f32)(u32)pathNodes[target * 16 + 8];
                dx = x - currentActor->position_x;
                dz = z - currentActor->position_z;
                width = 2.0f * width;
                length = sqrtf(dx * dx + dz * dz);
                if (length > 1.0f) {
                    length = randomUnitFloat() * width / length;
                    x -= dz * length;
                    z += dx * length;
                }
                pathPointTables[currentActor->pad10F[0x30]]->values[0][0] = (s32)x;
                pathPointTables[currentActor->pad10F[0x30]]->values[0][1] = (s32)y;
                pathPointTables[currentActor->pad10F[0x30]]->values[0][2] = (s32)z;
            }
        }
    }
}
