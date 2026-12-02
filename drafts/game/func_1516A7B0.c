// func_1516A7B0 (src/game/game_197C20.c): stage 3: full=98 text=98 reloc=0 shape=51 (D7I, base 0144d7ad). Natural C (no volatile params, separate s32 width/height/baseline locals at 0x40/0x3C/0x38, 5 named words above them, arg5 s32 forwarded to func_15167A68's u8 param with plain lw like the target). Frame 0x68 vs 0x58 and extra s3-s5: uopt colours the three lda's &width/&height/&baseline (adjsave 3.33, range bb19-25) into s3-s5 and arg1-arg3 (adjsave 0.25) then share them; the target recomputes addiu a1/a2/a3,sp each iteration and reloads arg1-3 from their homes. for, do-while (Conker form) and while loops all give the same colouring. Next: find what makes those lda candidates unprofitable in the target (larger loop range, out-params in a struct/array addressed once, a call between, or a different loop frequency), then the 5 named words above width.
Game197C20Object *func_1516A7B0(u32 arg0, s32 arg1, s32 arg2, s32 arg3, Game197C20Descriptor *arg4, s32 arg5) {
    Game197C20Object *object;
    Game197C20Descriptor *descriptor;
    s32 index;
    f32 measured;
    s32 actorIndex;
    s32 width;
    s32 height;
    s32 baseline;

    object = func_15167A68(0x51, 0, 0x74, 0, arg5, 2);
    if (object != NULL) {
        descriptor = arg4;
        if (arg4 == NULL) {
            if (arg0 >= 0x100) {
                descriptor = D_800DD258[arg0 - 0x100].descriptor;
            } else {
                descriptor = D_800DD254[arg0].descriptor;
            }
        }
        if (arg4 != NULL) {
            object->mode = 2;
        } else if (arg0 >= 0x100) {
            object->mode = 1;
        } else {
            object->mode = 0;
        }
        descriptor->actorIndex = arg1;
        descriptor->fieldA = arg2;
        descriptor->field2C = arg3;
        object->kind = descriptor->flags & 0xF;
        object->descriptor = descriptor;
        object->active = 1;
        object->field1F = 0;
        if (arg4 != NULL) {
            object->supplied = 1;
            object->size = arg4->size;
        } else {
            object->supplied = 0;
            object->size = descriptor->size >> 1;
        }
        object->field18 = 0;
        object->field1A = 0;
        object->field28 = 0.0f;
        object->width = 0.0f;
        object->height = 0.0f;
        if (object->mode == 2) {
            descriptor->count = func_1516A770(descriptor->text);
        }
        for (index = 0; index < descriptor->count; index++) {
            func_150428D4(func_1516C878(descriptor, index, object->mode), &width, &height, &baseline);
            measured = width;
            if (object->width < measured) {
                object->width = measured;
            }
            measured = height;
            if (object->height < measured) {
                object->height = measured;
            }
        }
        if (descriptor->flags & 2) {
            measured = 25.0f;
        } else {
            measured = 18.0f;
        }
        object->width = (object->width + measured * 0.5f) * D_800A6CD0;
        object->height = (object->height + measured) * D_800A6CD4;
        object->data = func_1516C878(descriptor, 0, object->mode);
        object->field20 = 0;
        actorIndex = descriptor->actorIndex;
        descriptor->flags &= ~0x7000;
        D_800CC4B3[actorIndex * 0x32C] = 1;
        object->state = 0;
    }
    return object;
}
