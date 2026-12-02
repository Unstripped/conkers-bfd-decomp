#include "types.h"

/*
 * Reviewed source unit: src/main/init_3BD0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

typedef struct AllocatorBlock {
    struct AllocatorBlock *next;
    struct AllocatorBlock *prev;
    u32 taggedSize;
} AllocatorBlock;

typedef struct AllocatorFreeBlock {
    AllocatorBlock header;
    struct AllocatorFreeBlock *nextFree;
    struct AllocatorFreeBlock *prevFree;
} AllocatorFreeBlock;

extern u32 D_80038098;
extern AllocatorFreeBlock *D_800380B0;
extern AllocatorBlock *allocatorFirstBlock;
extern AllocatorFreeBlock *allocatorFreeListHead;
extern AllocatorFreeBlock *D_800380BC;
extern AllocatorFreeBlock D_800E9D10;

void func_80003BD0(void) {
    allocatorFirstBlock = &D_800E9D10.header;
    allocatorFirstBlock->next = 0;
    allocatorFirstBlock->prev = 0;
    allocatorFirstBlock->taggedSize = D_80038098 - (u32)&D_800E9D10 - 0x14;
    ((AllocatorFreeBlock *)allocatorFirstBlock)->nextFree = 0;
    ((AllocatorFreeBlock *)allocatorFirstBlock)->prevFree = 0;
    allocatorFreeListHead = D_800380BC = (AllocatorFreeBlock *)allocatorFirstBlock;
    D_800380B0 = (AllocatorFreeBlock *)allocatorFirstBlock;
}
