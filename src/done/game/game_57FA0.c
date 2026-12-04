#include "types.h"
#include "../lib/ultralib/include/compiler/ido/stdarg.h"

/*
 * Reviewed source unit: src/game/game_57FA0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void func_1502AAF0(void) {

}
void func_1502AAF8(s32 unused) {

}
typedef struct Game2AB04Pair {
    s32 value0;
    s32 value1;
} Game2AB04Pair;

typedef struct Game2AB04Entry {
    s32 address;
    s32 kind;
    Game2AB04Pair values;
} Game2AB04Entry;

void func_10023A10(void *, void *, s32);
extern Game2AB04Entry romPairCache[];

void func_1502AB04(s32 arg0, s32 *pairs, s32 kind, s32 address) {
    register s32 saved_arg0 = arg0; // FAKE: register copy of arg0 kept; using arg0 directly changes the frame to 0x20 and the saved registers (fdiff 1)
    s32 index;

    if (saved_arg0 != 0) {
        func_10023A10(&romPairCache[saved_arg0], romPairCache, (0x10 - saved_arg0) * sizeof(Game2AB04Entry));
    }
    index = 0x10 - saved_arg0;
    if ((u32)index < 0x10U) {
        do {
            romPairCache[index].values = *(Game2AB04Pair *)pairs;
            romPairCache[index].kind = kind;
            romPairCache[index].address = address;
            pairs += 2;
            address += 8;
            index++;
        } while (index != 0x10);
    }
}
void func_10004514(s32, s32, s32, s32);
extern s32 romPairCacheStamp;
extern Game2AB04Entry D_800C3E58;

s32 func_1502AC88(u8 *arg0, s32 slot, s32 *outSecond) {
    union { u64 alignment; u8 bytes[64]; } transfer;
    s32 *values;
    s32 result;
    s32 aligned;
    u32 index;
    u32 shift;
    Game2AB04Entry saved;

    arg0 = (u8 *)(((u32)arg0 + ((u32)slot << 3)) | 0x80000000U);
    for (index = 0; index != 16; index++) {
        if ((s32)arg0 == romPairCache[index].address) {
            saved = romPairCache[index];
            for (shift = index; shift < 15U; shift++) {
                romPairCache[shift] = romPairCache[shift + 1];
            }
            D_800C3E58 = saved;
            romPairCache[15].kind = romPairCacheStamp;
            *outSecond = romPairCache[15].values.value1;
            return romPairCache[15].values.value0;
        }
    }
    aligned = (s32)&transfer.bytes[8] & ~15;
    romPairCacheStamp++;
    func_10004514((s32)arg0 & 0x7FFFFFF0, aligned,
                   (((s32)arg0 & 14) + 31) & ~15, 1);
    values = (s32 *)(aligned + ((u32)arg0 & 15));
    result = values[0];
    *outSecond = values[1];
    func_1502AB04(2, values, romPairCacheStamp, (s32)arg0);
    return result;
}

void func_10004514(s32, s32, s32, s32);

s32 func_1502AF04(u8 *base, s32 buffer, s32 index, s32 count) {
    typedef struct { u32 address; u32 flags; } Relocation;
    u32 i;
    s32 source;
    s32 aligned;
    Relocation *entries;

    index <<= 3;
    source = (s32)base + index;
    aligned = (buffer + 8) & ~0xF;
    func_10004514(source & ~0xF, aligned, ((source & 0xE) + (count << 3) + 0xF) & ~0xF, 1);
    entries = (Relocation *)(aligned + (source & 0xFU));
    for (i = 0; i < (u32)count; i++) {
        entries[i].address += (u32)base;
    }
    return aligned + (source & 0xFU);
}
s32 func_1502AC88(u8 *, s32, s32 *);
extern u8 D_AB1950[];

u8 *func_1502B020(s32 *statusOut, s32 arg1, ...) {
    va_list cursor;
    s32 component;
    u8 *output;
    s32 state;

    state = 1;
    output = D_AB1950;
    va_start(cursor, arg1);
    for (; arg1 != 0; arg1--) {
        component = va_arg(cursor, s32);
        if (state != 0) {
            output += func_1502AC88(output, component, &state);
        }
        state &= 0x0FFFFFFF;
    }
    va_end(cursor);
    if (statusOut != 0) {
        *statusOut = state & 0x0FFFFFFF;
    }
    if (state == 0) {
        return 0;
    }
    return output;
}

s32 func_1502AF04(u8 *, s32, s32, s32);

s32 func_1502B110(u8 *output, s32 count, s32 buffer, u32 arg3, ...) {
    va_list cursor;
    s32 argument;
    s32 state;
    s32 result;

    state = 1;
    result = 0;
    if (output == 0) {
        output = D_AB1950;
    }
    va_start(cursor, arg3);
    for (; arg3 > 1; arg3--) {
        argument = va_arg(cursor, s32);
        if (state != 0) {
            output += func_1502AC88(output, argument, &state);
        }
        state &= 0x0FFFFFFF;
    }
    argument = va_arg(cursor, s32);
    if (state != 0) {
        result = func_1502AF04(output, buffer, argument, count);
    }
    va_end(cursor);
    return result;
}
void func_10004074(s32);
s32 func_10006240(s32, s32, s32);
void func_150AD770(void);
s32 func_10003C40(s32, s32, s32, s32);
extern s32 scratchBuffer;
extern s32 activityCode;

s32 func_1502B224(u8 *source, s32 destination, s32 header, s32 limit) {
    s32 compression;
    u32 aligned;
    s32 original;
    s32 buffer;
    u32 size;

    size = ((header & 0x0FFFFFFF) + 1) & ~1;
    if ((limit != 0) && ((u32)limit < size)) {
        size = limit;
    }
    compression = header & 0x70000000;
    aligned = (size + 0xF) & ~0xF;
    if (compression == 0x10000000) {
        buffer = func_10003C40(size, 1, 2, 2);
        if (buffer == 0) {
            return 0;
        }
        func_10004514((s32)source, buffer, aligned, 1);
        original = *(s32 *)buffer & 0x7FFFFFFF;
        if ((size = func_10006240(buffer, destination, scratchBuffer)) != original) {
            activityCode = 0x0C000036;
            func_150AD770();
        }
        func_10004074(buffer);
    } else {
        func_10004514((s32)source, destination, aligned, 1);
    }
    return size;
}
s32 func_1502B350(u8 *source, s32 header, u32 *outSize) {
    u32 size;
    s32 input;
    s32 result;

    size = ((header & 0x0FFFFFFF) + 1) & ~1;
    input = func_10003C40(size, 1, 2, 2);
    result = input;
    if (input == 0) {
        return 0;
    }
    func_10004514((s32)source, input, (size + 0xF) & ~0xF, 1);
    if ((header & 0x70000000) == 0x10000000) {
        *outSize = *(s32 *)input & 0x7FFFFFFF;
        if (*outSize != 0) {
            result = 0;
            if (*outSize < 1000000) {
                result = func_10003C40(*outSize, 1, 2, 2);
                if (result != 0) {
                    size = func_10006240(input, result, scratchBuffer);
                } else {
                    size = 0;
                }
            } else {
                size = 0;
            }
        } else {
            result = 0;
            size = 0;
        }
        func_10004074(input);
    }
    *outSize = size;
    return result;
}
typedef struct {
    s32 offset;
    u32 flags;
} Game57FA0Reloc;

s32 func_1502B4A8(Game57FA0Reloc *relocs, s32 count) {
    s32 i;

    if (count == 0) {
        while (!(relocs[count++].flags & 0x80000000)) {
        }
    }
    for (i = 0; i < count; i++) {
        relocs[i].flags &= 0x0FFFFFFF;
        if ((relocs[i].offset == -1) || (relocs[i].flags == 0)) {
            relocs[i].offset = 0;
        } else {
            relocs[i].offset += (u32)relocs;
        }
    }
    return count;
}
s32 func_1502B350(u8 *, s32, u32 *);

s32 func_1502B5C8(u32 *statusOut, s32 arg1, ...) {
    u8 *output;
    va_list cursor;
    u32 *state;
    u32 status;
    s32 argument;
    s32 component;
    s32 result;

    state = &status;
    if (statusOut != 0) {
        state = statusOut;
    }
    *state = 1;
    output = D_AB1950;
    va_start(cursor, arg1);
    if (arg1 != 0) {
        do {
            argument = va_arg(cursor, s32);
            if (*state != 0) {
                output += func_1502AC88(output, argument, &component);
            }
            *state = component & 0x0FFFFFFF;
        } while (--arg1 != 0);
    }
    va_end(cursor);
    if (*state != 0) {
        result = func_1502B350(output, component, state);
    } else {
        result = 0;
    }
    return result;
}
s32 func_1502B4A8(Game57FA0Reloc *, s32);

s32 func_1502B6BC(u32 *statusOut, s32 count, s32 *countOut, s32 arg3, ...) {
    u8 *output;
    va_list cursor;
    u32 status;
    u32 *state;
    s32 argument;
    s32 component;
    s32 result;

    state = &status;
    if (statusOut != 0) {
        state = statusOut;
    }
    *state = 1;
    output = D_AB1950;
    va_start(cursor, arg3);
    if (arg3 != 0) {
        do {
            argument = va_arg(cursor, s32);
            if (*state != 0) {
                output += func_1502AC88(output, argument, &component);
            }
            *state = component & 0x0FFFFFFF;
        } while (--arg3 != 0);
    }
    va_end(cursor);
    if (*state != 0) {
        result = func_1502B350(output, component, state);
        if ((*state != 0) && (result != 0)) {
            count = func_1502B4A8((Game57FA0Reloc *)result, count);
        } else {
            count = 0;
        }
        if (countOut != 0) {
            *countOut = count;
        }
    } else {
        result = 0;
    }
    return result;
}

s32 func_1502B7F0(void **out, s32 arg1, ...) {
    va_list cursor;
    u8 *output;
    s32 value;
    u32 state;
    s32 component;

    state = 1;
    output = D_AB1950;
    va_start(cursor, arg1);
    for (; arg1 != 0; arg1--) {
        value = va_arg(cursor, s32);
        if (state != 0) {
            output += func_1502AC88(output, value, &component);
        }
        state = component & 0x0FFFFFFF;
    }
    va_end(cursor);
    if (state != 0) {
        *out = (void *)func_1502B350(output, component, &state);
    } else {
        *out = 0;
    }
    return state;
}
s32 func_1502AC88(u8 *, s32, s32 *);
s32 func_1502B224(u8 *, s32, s32, s32);
extern u8 D_AB1950[];

s32 func_1502B8E0(s32 destination, s32 limit, s32 arg2, ...) {
    u8 *output;
    va_list cursor;
    s32 result;
    s32 argument;
    s32 state;

    result = 1;
    output = D_AB1950;
    va_start(cursor, arg2);
    for (; arg2 != 0; arg2--) {
        argument = va_arg(cursor, s32);
        if (result != 0) {
            output += func_1502AC88(output, argument, &state);
        }
        result = state & 0x0FFFFFFF;
    }
    va_end(cursor);
    if (result != 0) {
        result = func_1502B224(output, destination, state, limit);
    }
    return result;
}
s32 func_1502B9B4(s32 arg0, ...) {
    u8 *output;
    va_list cursor;
    s32 result;
    s32 argument;
    s32 state;
    union { u64 alignment; s32 words[6]; } buffer;
    s32 *data;

    result = 1;
    output = D_AB1950;
    va_start(cursor, arg0);
    for (; arg0 != 0; arg0--) {
        argument = va_arg(cursor, s32);
        if (result != 0) {
            output += func_1502AC88(output, argument, &state);
        }
        result = state & 0x0FFFFFFF;
    }
    va_end(cursor);
    if (result != 0) {
        result = ((state & 0x0FFFFFFF) + 1) & ~1;
        if ((state & 0x70000000) == 0x10000000) {
            data = &buffer.words[0];
            if ((s32)data & 8) {
                data = &buffer.words[2];
            }
            func_10004514((s32)output, (s32)data, 0x10, 1);
            result = *data;
        }
    }
    return result;
}
