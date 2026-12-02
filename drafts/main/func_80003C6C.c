// func_80003C6C (src/main/init_3C40.c): stage 4 (D8M, base 3e32e17f): full=78 text=76 reloc=2 shape=3, 299 insns, frame 0x70, s0/ra; register permutation only. Frame rule: uopt def Mmt len must be 80 = named words + spilltemp slots (coloured expression items whose regions overlap get separate slots, Q0553/Q2043); D8G h1 (size/nextFree split) has 20 named + 2 slots (aligned and end items both live in the loop) = 88 -> 0x78. Fix kept here: aligned reused as the oldNext pointer (19 named) + end defined with the ilod (block + block->header.taggedSize + 0xC; has_ilod blocks copy propagation, so end stays a variable, not a slot item) -> Mmt 80. Remaining: the ilod CSE item (block->taggedSize, adj 30) colours v0 first, so the loop aligned item gets v1 and size a2 (target aligned v0, size v1, end a0, block a1). Tie rule found: equal adjsave colours the lower candidate bit first, and bits follow statement order, so 'aligned = ...' before 'size = ...' wins a tie (v9: aligned 11.0 = size 11.0 -> aligned v0, size v1, end a0, block a1) but h1-shaped arms give aligned 10.5 < size 11.0. Arm 3 target keeps the aligned-12 temp in v0 across the whole arm (F1 form without the D8G offset reuse does that, but then &D_800380BC is not a ra candidate). Tried: union/aligned reuse combos (U1-U3), size after loop, no size var (ilod item adj 11 > aligned), block-scoped oldNext per arm (+3 words), permuter 600s on E1 (best output changes semantics). Variants in .scratch/D8M/v3c/. | stage 4 (D8M, base 3e32e17f, WIP): full=78 text=76 reloc=2 shape=3, frame 0x70 matches. Frame rule: target uopt def Mmt len 80 = 19 named words + 1 spilltemp slot; separate size/nextFree (D8G h1) needs either aligned reused as the oldNext pointer (no oldNext local) AND end defined with the ilod (block + block->header.taggedSize + 0xC: ilod blocks copy propagation, so end stays a variable instead of a slot-taking expression item). Remaining: register permutation (size a2 vs v1, aligned expr v1 vs v0; t1-t4 roles).
typedef struct {
    s16 values[5];
} AllocatorAlignmentTable;

extern AllocatorAlignmentTable D_8002AC34;
extern AllocatorAlignmentTable D_8002AC40;
extern AllocatorBlock *allocatorFirstBlock;
extern s32 D_800380C0;
extern s32 D_800380C4;
extern s32 D_800380C8;
extern s32 D_800380CC;
extern s32 D_800380D0;
extern s32 activityCode;
void func_850AD770(void);
void func_8000440C(void);

s32 func_80003C6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    AllocatorBlock *allocated;
    u8 *end;
    s32 aligned;
    u32 remainder;
    u32 size;
    AllocatorFreeBlock *nextFree;
    AllocatorBlock *previous;
    AllocatorBlock *following;
    AllocatorFreeBlock *prevFree;
    s32 offset;
    s32 mask;
    AllocatorAlignmentTable offsets;
    AllocatorAlignmentTable masks;
    s32 interruptMask;
    AllocatorFreeBlock *block;

    offsets = D_8002AC34;
    masks = D_8002AC40;
    D_800380C0 = arg0;
    D_800380C4 = arg1;
    D_800380C8 = arg2;
    D_800380CC = arg3;
    D_800380D0 = arg4;
    if (arg2 == 2) {
        arg0 = (s32)(((u32)arg0 + 0xF) & ~0xFU);
    }
    if (arg0 < 8) {
        arg0 = 8;
    }
    arg0 = (s32)(((u32)arg0 + 3) & ~3U);
    offset = offsets.values[arg2];
    mask = masks.values[arg2];
    if (arg4 == 1 && D_8002AC30 < 0x7800) {
        return 0;
    }
    interruptMask = func_80024880(1);
    if (arg3 == 0) {
        block = allocatorFreeListHead;
    } else {
        block = D_800380BC;
    }
    for (;;) {
        if (block == 0) {
            func_80024880(interruptMask);
            if (arg4 == 0) {
                activityCode = 0x0C000042;
                func_850AD770();
            }
            return 0;
        }
        size = block->header.taggedSize;
        aligned = (s32)((u8 *)block + offset + 0xC) & mask;
        end = (u8 *)block + block->header.taggedSize + 0xC;
        if ((u32)end >= aligned + (u32)arg0) {
            break;
        }
        if (arg3 == 0) {
            block = block->nextFree;
        } else {
            block = block->prevFree;
        }
    }
    if (arg3 == 0) {
        allocated = (AllocatorBlock *)((u32)aligned - 0xC);
        following = (AllocatorBlock *)((u32)allocated + (u32)arg0 + 0xC);
        remainder = (u32)block + size -
                    ((u32)allocated + (u32)arg0);
    } else {
        allocated = (AllocatorBlock *)((((u32)block + size -
                                        (u32)arg0 + 0xC) & mask) - 0xC);
        following = block->header.next;
        remainder = (u32)allocated - (u32)block;
    }
    previous = block->header.prev;
    nextFree = block->nextFree;
    prevFree = block->prevFree;
    if (arg3 == 0) {
        aligned = (s32)block->header.next;
        if (remainder >= 0x14) {
            following->next = (AllocatorBlock *)aligned;
            following->taggedSize = remainder - 0xC;
            if (aligned != 0) {
                ((AllocatorBlock *)aligned)->prev = following;
            }
            remainder = 0;
            ((AllocatorFreeBlock *)following)->nextFree = nextFree;
            ((AllocatorFreeBlock *)following)->prevFree = prevFree;
            if (nextFree != 0) {
                nextFree->prevFree = (AllocatorFreeBlock *)following;
            } else {
                D_800380BC = (AllocatorFreeBlock *)following;
            }
            if (prevFree != 0) {
                prevFree->nextFree = (AllocatorFreeBlock *)following;
            } else {
                allocatorFreeListHead = (AllocatorFreeBlock *)following;
            }
        } else {
            following = (AllocatorBlock *)aligned;
            if (nextFree != 0) {
                nextFree->prevFree = prevFree;
            } else {
                D_800380BC = prevFree;
            }
            if (prevFree != 0) {
                prevFree->nextFree = nextFree;
            } else {
                allocatorFreeListHead = nextFree;
            }
        }
        if (previous == 0) {
            allocatorFirstBlock = allocated;
        } else {
            previous->next = allocated;
            previous->taggedSize = (previous->taggedSize & 0xFF000000) |
                                   ((u32)allocated - (u32)previous - 0xC);
        }
        allocated->next = following;
        allocated->prev = previous;
        allocated->taggedSize = ((u32)arg1 << 24) | (remainder + (u32)arg0);
        if (following != 0) {
            following->prev = allocated;
        }
    } else if (remainder >= 0x14) {
        allocated->next = block->header.next;
        allocated->prev = &block->header;
        allocated->taggedSize = ((u32)arg1 << 24) |
                               ((u32)end - (u32)allocated - 0xC);
        aligned = (s32)allocated->next;
        if (aligned != 0) {
            ((AllocatorBlock *)aligned)->prev = allocated;
        }
        block->header.next = allocated;
        block->header.taggedSize = remainder - 0xC;
    } else {
        aligned = ((u32)block + offset + 0xC) & mask;
        allocated = (AllocatorBlock *)aligned - 1;
        allocated->next = following;
        allocated->prev = previous;
        allocated->taggedSize = ((u32)arg1 << 24) |
                               ((u32)end - (u32)allocated - 0xC);
        if (nextFree != 0) {
            nextFree->prevFree = prevFree;
        } else {
            D_800380BC = prevFree;
        }
        if (prevFree != 0) {
            prevFree->nextFree = nextFree;
        } else {
            allocatorFreeListHead = nextFree;
        }
        if (previous == 0) {
            allocatorFirstBlock = allocated;
        } else {
            offset = (u32)allocated - (u32)previous - 0xC;
            previous->next = allocated;
            previous->taggedSize = (previous->taggedSize & 0xFF000000) | offset;
        }
        aligned = (s32)allocated->next;
        if (aligned != 0) {
            ((AllocatorBlock *)aligned)->prev = allocated;
        }
        aligned = (s32)allocated->prev;
        if (aligned != 0) {
            ((AllocatorBlock *)aligned)->next = allocated;
        }
    }
    if (block == D_800380B0) {
        func_8000440C();
    }
    func_80024880(interruptMask);
    return (s32)((u32)allocated + 0xC);
}
