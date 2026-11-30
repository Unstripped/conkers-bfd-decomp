// func_1510CE60 (src/game/game_139FC0.c): stage 3: full=124 text=124 reloc=0 shape=73 (frame 0x438 vs 0x430); FAKE-free rewrite of the old volatile/register candidate: natural uninitialised count/address (target's home reload before the loop and store after are what uopt does with them), index-based command = (u32)arg0 + ((u32)index << 3) (pointer form 'arg0 + index*8' gets strength-reduced: 126), bitmap zero loop unrolls like the target. Remaining: arg0 (adjsave 1.5) and arg4 (1.33) get s1/s2 where the target keeps every parameter in its home (only s0 saved); 14 named scalars vs the target's 13 (homes 0x40C count .. 0x428 index; command's home 0x42C unused, its value spilled to temp 0x2C). Dropping 'total' (count+1 inline) is worse (141).
void *func_10003C40(s32, s32, s32, s32);
s32 func_1510D0EC(s32, s32 *, s32, s32);

s32 func_1510CE60(s8 *arg0, s32 arg1, s32 arg2, s32 arg3, s16 **arg4) {
    s8 *command;
    s32 index;
    s32 size;
    s32 flags;
    s32 resource;
    s32 failure;
    s32 address;
    s32 bit;
    s32 count;
    u8 *byte;
    s16 *list;
    s32 total;
    s32 mask;
    s32 id;
    u8 bitmap[971];

    failure = 0;
    if (arg4 != NULL) {
        for (index = 0; index < 971; index++) {
            bitmap[index] = 0;
        }
        count = 0;
    }
    index = 0;
    command = arg0;
    while (*command != -0x21) {
        if (*command == -3) {
            resource = *(s32 *)(command + 4);
            if ((arg1 == 0 || !(resource & 0xFF000000)) && (u32)(resource & 0xFF000000) < 0x06000000U) {
                flags = resource >> 22;
                bit = resource & 0x0F000000;
                resource &= 0xF03FFFFF;
                if (bit == 0) {
                    address = func_1510D0EC(resource, &size, arg3, arg2);
                    *(s32 *)(command + 4) = address;
                    if (arg4 != NULL) {
                        byte = &bitmap[resource >> 3];
                        bit = 1 << (resource & 7);
                        if (!(*byte & bit)) {
                            *byte |= bit;
                            count++;
                        }
                    }
                } else {
                    flags = 0;
                }
                if (address == 0x80000000) {
                    failure = 1;
                }
                if (flags != 0) {
                    bit = *(s32 *)(command + 4);
                    if (flags & 1) {
                        bit = bit + size - 0x200;
                        *(s32 *)(command + 4) = bit;
                    } else if (flags & 2) {
                        bit = bit + size - 0x20;
                        *(s32 *)(command + 4) = bit;
                    }
                    *(s32 *)(command + 4) = bit | ((flags & 0x3C) << 22);
                }
            }
        }
        index++;
        command = (s8 *)((u32)arg0 + ((u32)index << 3));
    }
    total = count + 1;
    if (arg4 != NULL) {
        list = func_10003C40(total * 2, 1, 0, 2);
        *arg4 = list;
        if (list != NULL) {
            *list = count;
            list++;
            mask = 1;
            index = 0;
            id = 0;
            byte = bitmap;
            while (index + 1 != total) {
                if (*byte & mask) {
                    list[index] = id;
                    index++;
                }
                if (mask != 0x80) {
                    mask *= 2;
                } else {
                    mask = 1;
                    byte++;
                }
                id++;
            }
        }
    }
    return failure == 0;
}
