// func_151094FC (src/game/game_1368C0.c): stage 4: full=38 text=34 reloc=2 shape=16 (D8J, base 23821116; was 40). Frame 0xC8, callee-saved set and insn count exact; 'f32 *weight; void *source;' declaration order puts the saved source at 0xC0 (register keywords irrelevant, dropped). DERIVED: uopt numbers const candidates by first appearance, so the D_800A2504 address (cand 191, adjsave 4.0, live through the whole do-while) beats &position/&first/&second (195-197, also 4.0) for s6 and &second loses fp. LEVER single object D_800A24B0..D_800A2520 FAILS (base D_800A24B0 then coloured s5, 61-67). LEVER that fixes the tie: read the prologue total as D_800A2504.total instead of D_800A251C (same address; reloc symbol name only): the table range then spans the prologue, loses the tie, s6/s7/fp/s5 = position/first/second/direction exact (shape 7) but the weight walker then takes s0 (its def shares the randomUnitFloat call block) and the table base v0: +4 insns (27, stage 3). Index form 'while (D_800A2504.weights[index] < remaining)' also removes the table candidate (s-regs exact, SR walker v0 like the target) but folds total/weights[0] into direct %lo loads and inits the walker base+index*4 (27-29, +4 insns). Target = walker in its own block (v0) + table piece v1 for total and the pre-test + fresh lui/addiu for the walker init. Permuter 600 s: 857 vs 1540 (entry pointer to the table + extra float local, not natural). Scripts/notes: .scratch/D8J/x/, .scratch/D8J/notes.md
void func_151094FC(void *arg0) {
    f32 *weight;
    void *source;
    Vec3f position;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f direction;
    Vec3f local;
    Vec3f *segment;
    f32 remaining;
    s32 transform;
    s32 offset;
    s32 index;
    Game1368C0Spawn9410 *state;

    source = *(void **)((u8 *)arg0 + 0x28);
    state = (Game1368C0Spawn9410 *)((u8 *)arg0 + 0x28);
    if ((*(s32 *)source == 0) || (state->type != *(u8 *)((u8 *)source + 0x3B))) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    state->zero += state->value * D_800A251C * frameDelta;
    if ((state->field_11 != -1) && (*(s32 *)((u8 *)source + 0x1D4) != 0)) {
        if (state->zero > 1.0f) {
            do {
                index = 0;
                remaining = randomUnitFloat();
                remaining = D_800A2504.total * remaining;
                weight = D_800A2504.weights;
                while (*weight < remaining) {
                    remaining -= *weight;
                    index++;
                    weight++;
                }
                remaining = randomUnitFloat();
                offset = index * 0xC;
                segment = (Vec3f *)((u8 *)D_800A24B0 + offset);
                local.x = ((segment[1].x - segment->x) * remaining) + segment->x;
                local.y = ((segment[1].y - segment->y) * remaining) + segment->y;
                local.z = ((segment[1].z - segment->z) * remaining) + segment->z;
                transform = *(s32 *)((u8 *)source + 0x1D4) + 0x240;
                matrixTransformOffset(&local.x, &position.x, transform);
                matrixTransformOffset(&segment->x, &first.x, transform);
                matrixTransformOffset(&segment[1].x, &second.x, transform);
                matrixTransformOffset((f32 *)((u8 *)D_800A2520 + offset), &third.x, transform);
                remaining = randomUnitFloat();
                direction.x = (((third.x - second.x) * remaining) + second.x) - first.x;
                direction.y = (((third.y - second.y) * remaining) + second.y) - first.y;
                direction.z = (((third.z - second.z) * remaining) + second.z) - first.z;
                vec3Normalize(&direction, &direction, NULL, NULL);
                D_80088C64[state->field_11](arg0, &position, &first, &second, &third, &direction);
                state->zero -= 1.0f;
            } while (state->zero > 1.0f);
        }
    } else if (state->zero > 1.0f) {
        do {
            state->zero -= 1.0f;
        } while (state->zero > 1.0f);
    }
    if (state->field_10 != -1) {
        D_80088C60[state->field_10](arg0);
    }
}
