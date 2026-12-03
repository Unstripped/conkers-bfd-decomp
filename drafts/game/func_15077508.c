// func_15077508 (src/game/game_A28B0.c): stage 3: full=109 text=108 reloc=0 shape=38 (273 vs 271 lines; was 186). D8AV: (1) target (sp+0x84) behaves exactly like an address-taken local (Q1835): the diagnostic targetRef = &target (FAKE, in the old pad64 word) alone gives full 186->158 with every 0x84 store/reload in place; the real escape is unknown (no call takes &target). (2) The target keeps pad1E5[0x2A] in a0 across both arms (move a0,v1; beql s1,a0; func_15086364 a0) = a named local: u8 current = currentActor->pad1E5[0x2A]; in the old pad68 word (with (1): 109; s32/u32 current: 186/187 alone). Remaining: current spilled to temp 0x34 instead of coloured a0; scriptOperand0 address a3/constant 1 a2 coloured a2/a0; the target keeps a real beq s1,a0 for if (pad1E5[0x2B] != 0xFF) (body non-empty at uopt, gone later) where the empty if folds away; 273 vs 271 lines.
void func_15077508(void) {
    s32 target;
    f32 x;
    f32 y;
    f32 z;
    s8 first_flag;
    s8 second_flag;
    s32 index;
    s32 choice;
    u8 current;
    s32 *targetRef; // FAKE: takes &target so uopt keeps target in its home (sp+0x84) like the target; stands in for the unknown escape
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
    targetRef = &target; // FAKE: see targetRef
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
        current = currentActor->pad1E5[0x2A];
        if (current == 0xFF) {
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
        } else if (current != 0xFF) {
            if (scriptOperand0 == 1) {
                choice = 0xFF;
                if (currentActor->pad1E5[0x2B] != 0xFF) {
                }
                best = 10.0f;
                node = pathNodes + current * 16;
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
                target = func_15086364(current, first_flag, second_flag,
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
                pathPointTables[currentActor->pad10F[0x30]][1].x = (s32)x;
                pathPointTables[currentActor->pad10F[0x30]][1].y = (s32)y;
                pathPointTables[currentActor->pad10F[0x30]][1].z = (s32)z;
            }
        }
    }
}
