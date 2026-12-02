// func_151094FC (src/game/game_1368C0.c): stage 4: full=40 text=36 reloc=2 shape=29; frame 0xC8 and callee-saved set exact, same insn count. Separate f32 *weight walker (no reuse of source) puts the walker/index like the target; remaining: uopt colours the D_800A2504 address constant (adjsave 4.0, cand 191) into s6 ahead of &second (sp+0x9C, also 4.0, cand 197; ties go to the lower number), so second loses its fp register and the table is not rebuilt per iteration (target: lui v1/addiu v1 for total+weights[0], lui t2/addiu v0 for the walker); saved source lands at 0xC4 instead of 0xC0. Tried: f32* casts / &weights[0] / (u32) casts of the table (no change or frame grows). Next: Q1962 (extra CFG nodes to price a new s-register out), declaring D_800A2504 as one object with D_800A24B0 (it follows it at +0x54), deadsweep.
void func_151094FC(void *arg0) {
    void *source;
    f32 *weight;
    Vec3f position;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f direction;
    Vec3f local;
    register Vec3f *segment;
    f32 remaining;
    s32 transform;
    s32 offset;
    register s32 index;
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
