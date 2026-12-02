// func_150FA1B8 (src/game/game_127060.c): stage 1 (not attempted by D8D, budget): retired-tool candidate (Conker CURRENT 2446: frame 0xA8 recovered; buffer homes, pointer folding, FP scheduling and GPR ownership remain), moved out of the file's #if 0 block; score=none (not re-scored)
void func_150FA1B8(Game127060Effect *effect) {
    Vec3f first[2];
    Vec3f second[2];
    Vec3f *inputs[4];
    Vec3f *outputs[4];
    Game127060Group *group;
    Game127060Owner *owner;
    void *object;
    s32 i;
    u32 next;
    Game127060Group *cursor;
    Game127060FirstParams *firstParams;
    Game127060SecondParams *secondParams;
    f32 width, height, size;

    owner = effect->group.owner;
    group = &effect->group;
    if (!owner->active || owner->generation != group->generation) {
        effect->age = -1;
        return;
    }
    if (owner->transform) {
        inputs[0] = &D_800A1CCC;
        inputs[1] = &D_800A1CD8;
        inputs[2] = &D_800A1CE4;
        inputs[3] = &D_800A1CF0;
        outputs[0] = &first[0];
        outputs[1] = &first[1];
        outputs[2] = &second[0];
        outputs[3] = &second[1];
        matrixTransformOffsets((s32 *)inputs, (s32 *)outputs, (s32)(owner->transform + 0x40), 4);
        i = 0;
        do {
            cursor = (Game127060Group *)((u8 *)group + i * 4);
            object = cursor->first[0];
            if (object) {
                ((Game127060First *)object)->params.flags |= 1;
                ((Game127060First *)object)->position = first[i];
                ((Game127060First *)object)->direction = second[i];
            }
            object = cursor->second[0];
            if (object) {
                next = ((Game127060Second *)object)->flags | 2;
                ((Game127060Second *)object)->flags = next;
                ((Game127060Second *)object)->flags = next & ~4;
                ((Game127060Second *)object)->position = first[i];
                ((Game127060Second *)object)->direction = second[i];
            }
            next = (i + 1) & 0xFF;
            i = next;
        } while (i < 2);
    } else {
        i = 0;
        do {
            cursor = (Game127060Group *)((u8 *)group + i * 4);
            object = cursor->first[0];
            if (object) {
                firstParams = &((Game127060First *)object)->params;
                firstParams->flags &= ~1;
            }
            object = cursor->second[0];
            if (object) ((Game127060Second *)object)->flags &= ~2;
            next = (i + 1) & 0xFF;
            i = next;
        } while (i < 2);
    }
    height = 15.0f;
    width = 6.0f;
    size = D_800A1D94;
    i = 0;
    do {
        cursor = (Game127060Group *)((u8 *)group + i * 4);
        object = cursor->first[0];
        if (object) {
            firstParams = &((Game127060First *)object)->params;
            if (effect->age < 10) {
                firstParams->width = 0.0f;
                firstParams->height = 0.0f;
            } else {
                firstParams->width = width;
                firstParams->height = height;
            }
        }
        object = cursor->second[0];
        if (object) {
            secondParams = &((Game127060Second *)object)->params;
            if (effect->age < 10) secondParams->size = 0.0f;
            else secondParams->size = size;
        }
        next = (i + 1) & 0xFF;
        i = next;
    } while (i < 2);
}
