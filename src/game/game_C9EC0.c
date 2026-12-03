#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_C9EC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_dependency_core.md
 */

/* ROM-verified 0x14-byte records; names identify tasks/scenes when present. */
typedef struct ResourceDescriptor {
    const char *name;
    s32 packedId;
    u16 nextLevel;
    u16 warpEntries; /* only the low 12 bits are used */
    const u16 *dependencies;
    const u16 *relatedDependencies;
} ResourceDescriptor;

/*
 * Single-field views of resourceDescriptors's records: the object file reaches these fields through
 * the splat labels that sit inside the table (D_80087434, D_80087438, ...), so each label gets
 * a 0x14-byte stride type that exposes just that field.
 */
typedef struct DescriptorPackedId {
    s32 packedId;
    u8 pad4[0x10];
} DescriptorPackedId;

typedef struct DescriptorHalfword {
    u16 value;
    u8 pad2[0x12];
} DescriptorHalfword;

typedef struct DescriptorList {
    const u16 *ids;
    u8 pad4[0x10];
} DescriptorList;

#define RESOURCE_DESCRIPTOR_COUNT 204

extern ResourceDescriptor resourceDescriptors[];
extern DescriptorPackedId D_80087434[];
extern DescriptorHalfword D_80087438[];
extern DescriptorHalfword D_8008743A[];
extern DescriptorList D_8008743C[];
extern DescriptorList D_80087440[];
extern u8 D_800D2E70[];
extern u8 *gameFlags;

/* Resource descriptor name accessor; unnamed records return NULL. */
const char *getDescriptorName(s32 descriptorIndex) {
    return resourceDescriptors[descriptorIndex].name;
}

u16 getDescriptorNextLevel(s32 descriptorIndex) {
    return D_80087438[descriptorIndex].value;
}

s32 getDescriptorWarpEntries(s32 descriptorIndex) {
    return D_8008743A[descriptorIndex].value & 0xFFF;
}

s32 getDescriptorPackedId(s32 descriptorIndex) {
    return D_80087434[descriptorIndex].packedId;
}

s32 findDescriptorByResourceId(s32 resourceId) {
    s32 i = 0; // FAKE: declaration init plus while; for (i = 0; ...) moves the counter's move v1,zero by one instruction

    while (i < RESOURCE_DESCRIPTOR_COUNT) {
        if (resourceDescriptors[i].name != NULL && resourceId == (resourceDescriptors[i].packedId & 0x1FFFFFFF) + 1) {
            return i;
        }
        i++;
    }
    return RESOURCE_DESCRIPTOR_COUNT;
}

s32 countNamedDescriptors(void) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < RESOURCE_DESCRIPTOR_COUNT; i++) {
        if (resourceDescriptors[i].name != NULL) {
            count++;
        }
    }
    return count;
}

s32 areDescriptorDependenciesMet(s32 descriptorIndex) {
    const u16 *deps = D_8008743C[descriptorIndex].ids;
    s32 i;
    s32 satisfied;

    for (i = 0; deps[i] != 0xFFFF; i++) {
        satisfied = areDescriptorDependenciesMet(deps[i]);
        if (!(gameFlags[deps[i] >> 3] & (1 << (deps[i] & 7))) || satisfied == 0) {
            return 0;
        }
    }
    return 1;
}

void markDependencyList(); // FAKE: callee prototype steer
void markDescriptorDependencies(s32);

void func_1509CC94(s32 descriptorIndex) {
    markDescriptorDependencies(descriptorIndex);
}

void markDescriptorDependencies(s32 descriptorIndex) {
    markDependencyList(D_8008743C[descriptorIndex].ids, markDescriptorDependencies, descriptorIndex);
}

s32 markRelatedDependencies(s32 descriptorIndex) {
    const u16 *dep = D_80087440[descriptorIndex].ids;
    s32 count = 0;

    for (; *dep != 0xFFFF; dep++) {
        gameFlags[*dep >> 3] |= 1 << (*dep & 7);
        if (D_800D2E70[*dep] != 3) {
            D_800D2E70[*dep] = 3;
            markDescriptorDependencies(*dep);
            count++;
        }
    }
    return count;
}

void propagateDescriptorDependencies(s32 descriptorIndex) {
    s32 i;
    s32 count;

    markRelatedDependencies(descriptorIndex);
    do {
        count = 0;
        for (i = 0; i < RESOURCE_DESCRIPTOR_COUNT; i++) {
            if (D_800D2E70[i] == 3) {
                count += markRelatedDependencies(i);
            }
        }
    } while (count != 0);
}

void markDependencyList(u16 *list, void (*callback)(s32)) {
    s32 i;

    for (i = 0; list[i] != 0xFFFF; i++) {
        callback(list[i]);
        D_800D2E70[list[i]] = 3;
        gameFlags[list[i] >> 3] |= 1 << (list[i] & 7);
    }
}

typedef struct ResourceFixup {
    s32 offset;
    u32 flags;
} ResourceFixup;

/* Relocated header of a loaded resource; its first two words and last two words are fixup pairs. */
typedef struct ResourceHeader {
    s16 *values;
    u32 valuesFlags;
    s16 *dependencies;
    u32 dependencyCount;
} ResourceHeader;

/* Slot 0 holds the resource count; slots 1..count hold the relocated resources. */
typedef struct ResourceSlot {
    ResourceHeader *header;
    s32 resourceCount;
} ResourceSlot;

/* A slot paired with its successor: the resource header sits one slot past the indexed entry. */
typedef struct ResourceSlotPair {
    ResourceSlot current;
    ResourceSlot next;
} ResourceSlotPair;

s32 func_1502B6BC(u32 *, s32, u32 *, s32, s32, s32, s32);
extern ResourceSlot *loadedResourceTable;

s32 loadResourceTable(s32 resourceId, s32 *countOut) {
    ResourceSlot *base;
    u32 index;
    s32 done;
    u32 count;
    ResourceFixup *reloc;
    ResourceHeader *header;

    count = 0;
    base = loadedResourceTable = (ResourceSlot *)func_1502B6BC(0, 0, &count, 3, 8, 0, resourceId);
    if (base == NULL) {
        *countOut = 0;
        return 0;
    }
    base->resourceCount = count - 1;
    *countOut = count - 1;
    for (index = 1; index < count; index++) {
        done = 0;
        reloc = (ResourceFixup *)loadedResourceTable[index].header;
        while (!done) {
            reloc->offset += (s32)loadedResourceTable[index].header;
            if (reloc->flags & 0x80000000) {
                done = 1;
            }
            reloc->flags &= 0x0FFFFFFF;
            reloc++;
        }
        header = *(ResourceHeader **)(((u8 (*)[8])base)[index - 1] + 8); // FAKE: byte offset past the indexed slot, base[index].header moves the strength-reduced cursor
        header->dependencyCount = (header->dependencyCount & 0x0FFFFFFF) >> 1;
    }
    return 1;
}

void func_10004074(s32);

void unloadResourceTable(void) {
    if (loadedResourceTable != NULL) {
        func_10004074((s32)loadedResourceTable);
        loadedResourceTable = NULL;
    }
}

s32 lookupResourceDependencies(s32 unusedResourceId, s32 slotIndex, s32 *descriptorIndexOut, s32 *valuesOut) {
    ResourceSlot *table;
    ResourceSlotPair *slot;
    ResourceHeader *header;
    s16 *dependencies;
    u32 index;
    u32 count;

    table = loadedResourceTable;
    slot = (ResourceSlotPair *)((u8 *)table + slotIndex * 8); // FAKE: byte-pointer base-first sum, &table[slotIndex] swaps the addu operands
    if (table == NULL) {
        if (descriptorIndexOut != NULL) {
            *descriptorIndexOut = 0xBF;
        }
        if (valuesOut != NULL) {
            *valuesOut = 0;
        }
        return 0;
    }
    header = slot->next.header;
    if (header == NULL) {
        if (descriptorIndexOut != NULL) {
            *descriptorIndexOut = 0xBF;
        }
        if (valuesOut != NULL) {
            *valuesOut = 0;
        }
        return 0;
    }
    if (descriptorIndexOut != NULL) {
        *descriptorIndexOut = header->dependencies[0];
        header = slot->next.header;
    }
    if (valuesOut != NULL) {
        *valuesOut = header->values[0];
        header = slot->next.header;
    }
    index = 0;
    count = header->dependencyCount;
    if (count != 0) {
        dependencies = header->dependencies;
        do {
            index++;
            if (!(gameFlags[*dependencies >> 3] & (1 << (*dependencies & 7)))) {
                return 0;
            }
            dependencies++;
        } while (index < count);
    }
    return 1;
}
