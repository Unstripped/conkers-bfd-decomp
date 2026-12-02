// func_15109FB8 (src/game/game_1368C0.c): stage 3: full=165 text=159 reloc=4 shape=60; retired-tool candidate only (251 vs 252 lines), not worked this unit; sibling of func_151094FC: apply its separate weight-walker variable and the D_800A2504 address-constant finding first.
void func_15109FB8(u8 *arg0) {
    s32 callback;
    f32 matrix[16];
    Vec3f position;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f direction;
    f32 x;
    f32 y;
    f32 z;
    f32 random;
    f32 remaining;
    f32 *weight;
    s32 index;
    s32 offset;
    Vec3f *segment;
    Vec3f *thirdPoint;
    Game1368C0Spawn *state;

    state = (Game1368C0Spawn *)(arg0 + 0x28);
    state->zero += state->value * D_800A251C * frameDelta;
    if (state->field_D != -1) {
        state = (Game1368C0Spawn *)(arg0 + 0x28);
        if (state->zero > 1.0f) {
            do {
                index = 0;
                func_1511490C(matrix, state->source);
                remaining = randomUnitFloat();
                remaining = D_800A2504.total * remaining;
                weight = D_800A2504.weights;
                while (*weight < remaining) {
                    remaining -= *weight;
                    index++;
                    weight++;
                }
                random = randomUnitFloat();
                offset = index * 0xC;
                segment = (Vec3f *)((u8 *)D_800A2568 + offset);
                x = segment->x;
                y = segment->y;
                z = segment->z;
                matrixTransformPoint(matrix, ((segment[1].x - x) * random) + x,
                    ((segment[1].y - y) * random) + y,
                    ((segment[1].z - z) * random) + z,
                    &position.x, &position.y, &position.z);
                matrixTransformPoint(matrix, segment->x, segment->y, segment->z,
                    &first.x, &first.y, &first.z);
                matrixTransformPoint(matrix, segment[1].x, segment[1].y, segment[1].z,
                    &second.x, &second.y, &second.z);
                thirdPoint = (Vec3f *)((u8 *)D_800A25BC + offset);
                matrixTransformPoint(matrix, thirdPoint->x, thirdPoint->y, thirdPoint->z,
                    &third.x, &third.y, &third.z);
                random = randomUnitFloat();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vec3Normalize(&direction, &direction, NULL, NULL);
                D_80088C64[state->field_D](arg0, &position, &first, &second, &third, &direction);
                state->zero -= 1.0f;
            } while (state->zero > 1.0f);
        }
    } else if (state->zero > 1.0f) {
        do {
            state->zero -= 1.0f;
        } while (state->zero > 1.0f);
    }
    callback = state->field_C;
    if (callback != -1) {
        D_80088C60[callback](arg0);
    }
}
