#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_139FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510CE60
 * - textureResourceLoad
 * - func_1510D404
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game139FC0LevelEntry {
    u8 pad0[0x5F0];
    s32 flags5F0;
    u8 pad5F4[0x3AC];
} Game139FC0LevelEntry;
extern Game139FC0LevelEntry *cameras;
extern s32 frameTicks;
extern u16 viewColorPhase[][3];
extern u8 viewColorPhaseStep[][3], viewColorWaveAmplitude[][3], viewColorLevel[][3], viewColorDefaultTarget[], D_800D9EB8[][3];
extern u8 viewPrimColor[][3], viewEnvColor[][3];

void func_1510CB10(s32 arg0) {
    s32 index;
    s32 step;
    s32 value;
    s32 target;
    s32 enabled;
    s32 magnitude;
    f32 wave;
    s32 adjustment;

    if (cameras[arg0].flags5F0 & 1) {
        enabled = D_800D9EB8[arg0][0];
        step = frameTicks * 2;
        for (index = 0; index < 3; index++) {
            value = viewColorLevel[arg0][index];
            if (enabled != 0) {
                target = D_800D9EB8[arg0][index];
            } else {
                target = viewColorDefaultTarget[index];
            }
            if (target - value != 0) {
                if (target - value < 0) {
                    magnitude = -(target - value);
                } else {
                    magnitude = target - value;
                }
                if (magnitude < step) {
                    value = target;
                } else if (target - value < 0) {
                    value -= step;
                } else {
                    value += step;
                }
                viewColorLevel[arg0][index] = value;
            }
            wave = viewColorWaveAmplitude[arg0][index] * func_150489B0(viewColorPhase[arg0][index] >> 4);
            adjustment = (s32)wave + value - 127;
            if (adjustment >= 0) {
                viewPrimColor[arg0][index] += adjustment;
            } else {
                viewEnvColor[arg0][index] -= adjustment;
            }
            if (viewPrimColor[arg0][index] >= 128) {
                viewPrimColor[arg0][index] = 127;
            }
            if (viewEnvColor[arg0][index] >= 128) {
                viewEnvColor[arg0][index] = 127;
            }
            viewColorPhase[arg0][index] += viewColorPhaseStep[arg0][index];
            viewColorPhase[arg0][index] &= 0xFFF;
        }
        D_800D9EB8[arg0][0] = 0;
    }
}



typedef struct Game139FC0Command {
    u32 w0;
    u32 w1;
} Game139FC0Command;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
Game139FC0Command *func_1510CDB8(Game139FC0Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    { Game139FC0Command *command = arg0++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0xF2, 8, 8) | _SHIFTL(0, 0, 8); command->w1 = _SHIFTL(viewPrimColor[arg3][0], 24, 8) | _SHIFTL(viewPrimColor[arg3][1], 16, 8) | _SHIFTL(viewPrimColor[arg3][2], 8, 8) | _SHIFTL(arg1, 0, 8); }
    { Game139FC0Command *command = arg0++; command->w0 = _SHIFTL(0xFB, 24, 8); command->w1 = _SHIFTL(viewEnvColor[arg3][0], 24, 8) | _SHIFTL(viewEnvColor[arg3][1], 16, 8) | _SHIFTL(viewEnvColor[arg3][2], 8, 8) | _SHIFTL(arg2, 0, 8); }
    return arg0;
}
void *func_10003C40(s32, s32, s32, s32);
s32 textureResourceLoad(s32, s32 *, s32, s32);

s32 func_1510CE60(s8 *arg0, s32 arg1, s32 arg2, s32 arg3, s16 **arg4) {
    s32 resourceId;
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
    u8 bitmap[971];

    failure = 0;
    if (arg4 != NULL) {
        for (index = 0; index < 971; index++) {
            bitmap[index] = 0;
        }
        count = 0;
    }
    index = 0;
    while (arg0[index << 3] != -0x21) {
        switch (arg0[index << 3]) {
        case -3:
            resource = *(s32 *)&arg0[(index << 3) + 4];
            if ((arg1 != 0 && (resource & 0xFF000000)) || (u32)(resource & 0xFF000000) >= 0x06000000U) {
                break;
            }
            flags = resource >> 22;
            bit = resource & 0x0F000000;
            resource &= 0xF03FFFFF;
            if (bit == 0) {
                address = textureResourceLoad(resource, &size, arg3, arg2);
                *(s32 *)&arg0[(index << 3) + 4] = address;
                if (arg4 != NULL) {
                    bit = 1 << (resource & 7);
                    byte = &bitmap[resource >> 3];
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
                if (flags & 1) {
                    *(s32 *)&arg0[(index << 3) + 4] = *(s32 *)&arg0[(index << 3) + 4] + size - 0x200;
                } else if (flags & 2) {
                    *(s32 *)&arg0[(index << 3) + 4] = *(s32 *)&arg0[(index << 3) + 4] + size - 0x20;
                }
                *(s32 *)&arg0[(index << 3) + 4] |= (flags & 0x3C) << 22;
            }
            break;
        }
        index++;
    }
    total = count + 1;
    if (arg4 != NULL) {
        list = func_10003C40(total << 1, 1, 0, 2);
        *arg4 = list;
        if (list != NULL) {
            *list = count;
            list++;
            mask = 1;
            index = 0;
            resourceId = 0;
            if (count != 0) {
                byte = bitmap;
                do {
                    if (*byte & mask) {
                        list[index] = resourceId;
                        index++;
                    }
                    if (mask != 0x80) {
                        mask *= 2;
                    } else {
                        mask = 1;
                        byte++;
                    }
                    resourceId++;
                } while (index != count);
            }
        }
    }
    return failure == 0;
}
void func_10004074(s32);
void func_10004514(s32, s32, s32, s32);
void func_10006240(s32, void *, s32);
u8 *func_1510D374(s32);
u8 *func_10003C6C(s32, s32, s32, s32, s32);
extern u8 textureResourceStoredSizes;
extern u8 D_800D9F68[];
extern s32 textureResourceAddresses[];
extern s8 textureResourceStates[];
extern s32 textureResourceFirstUsed, textureResourceLastUsed, scratchBuffer;
extern u8 D_800DBDBA;

#ifdef NON_MATCHING
extern u16 textureResourceDecompressedSizes[];

s32 textureResourceLoad(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 size;
    s32 romAddress;
    s32 output;
    s32 odd;
    s32 buffer;
    s32 readSize;

    if (arg0 < textureResourceFirstUsed) {
        textureResourceFirstUsed = arg0;
    }
    if (textureResourceLastUsed < arg0) {
        textureResourceLastUsed = arg0;
    }
    if (arg0 >= 0x1E52 || arg0 < 0) {
        return 0x80000000;
    }
    size = ((u16 *)&textureResourceStoredSizes)[arg0];
    readSize = size;
    if (size == 0) {
        textureResourceAddresses[arg0] = 0x80000000;
    } else if (textureResourceAddresses[arg0] == -1) {
        D_800DBDBA = 5;
        if (arg2 == 0x3F) {
            arg2 = 0x3E;
        }
        romAddress = (s32)func_1510D374(arg0);
        if (romAddress & 1) {
            romAddress--;
            odd = 1;
        } else {
            odd = 0;
        }
        readSize += odd;
        if (readSize & 1) {
            readSize++;
        }
        buffer = (s32)func_10003C6C((readSize + 15) & ~15, 1, 2, 1, 2);
        if (buffer == 0) {
            return 0x80000000;
        }
        func_10004514(romAddress, buffer, (readSize + 15) & ~15, 1);
        size = textureResourceDecompressedSizes[arg0];
        output = (s32)func_10003C6C(size, 1, 1, 0, 2);
        if (output == 0) {
            func_10004074(buffer);
            return 0x80000000;
        }
        func_10006240(buffer + odd, (void *)output, scratchBuffer);
        func_10004074(buffer);
        textureResourceAddresses[arg0] = output;
        D_800D9F68[arg0] = 0;
    }
    if (arg1 != 0) {
        size = textureResourceDecompressedSizes[arg0];
        *arg1 = size;
    }
    if (textureResourceStates[arg0] < arg2) {
        textureResourceStates[arg0] = arg2;
    }
    if (arg3 != 0 && D_800D9F68[arg0] < 255) {
        D_800D9F68[arg0]++;
    }
    return textureResourceAddresses[arg0];
}
#else

#pragma GLOBAL_ASM("asm/nonmatchings/game_139FC0/textureResourceLoad.s")
#endif
extern u8 D_1A37E0;

/* Descriptive role: flat_asset_rom_address.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
u8 *func_1510D374(s32 resourceIndex) {
    u8 *romAddress;
    s32 sizeIndex;

    romAddress = &D_1A37E0;
    sizeIndex = 0;
    while (sizeIndex < resourceIndex) {
        romAddress += ((u16 *)&textureResourceStoredSizes)[sizeIndex];
        sizeIndex++;
    }
    return romAddress;
}
void func_10004074(s32);
void func_10006240(s32, void *, s32);
void func_150AD770(void);
extern u8 textureResourceAgeOnlyAfterLoad, D_800DBDBA;

#pragma GLOBAL_ASM("asm/nonmatchings/game_139FC0/func_1510D404.s")

/* Descriptive role: flat_asset_update_nonzero_state.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_1510D608(s32 resourceIndex, s32 stateBits) {
    s8 *resourceState;
    s8 previousState;

    resourceState = &textureResourceStates[resourceIndex];
    previousState = *resourceState;
    if (previousState != 0) {
        *resourceState = (previousState & 0x40) | stateBits;
    }
}
