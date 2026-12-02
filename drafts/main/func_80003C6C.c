// func_80003C6C (src/main/init_3C40.c): stage 4 (parked NON_MATCHING in .scratch/D8G/init_3C40.c): full=121 text=119 reloc=2 shape=3, same 299 insns, frame 0x70, s0/ra; D8G 2026-12-02 base 5780b1b0. Lever (permuter 600s, 1370->750): in the last arm reuse the dead `offset` local for `allocated - previous - 0xC` before `previous->next = allocated`; that alone fixes the instruction count/shape and makes &D_800380BC a uopt address candidate in $ra like the target. Remaining: register permutation only. Target: v0 aligned, v1 size/nextFree, a0 end, a1 block, a2 prevFree, a3 allocated, t1 following, t2 arg3, t3 offset, t4 previous, t5 remainder, ra &D_800380BC. Ours: v0 = CSE'd end expression (block+size+0xC, priority 30), v1 aligned, a0 block, a1 size, a2 end var (priority 4). Splitting the union into `u32 size` + `AllocatorFreeBlock *nextFree` (declared last) gives block a1 / end a0 computed in place like the target (full 100, .scratch/D8G/v3c/h1.c) but grows the frame to 0x78: the original has only 8 locals between allocated(0x6C) and offset(0x48), so one of end/aligned/remainder/previous/following/oldNext/prevFree must be a reused variable (target v0 = aligned then oldNext in arms 1-2; v1 = size, nextFree, then arm-3 oldNext). Tried: u32 end, pointer compares, end/aligned order, assignment in condition, explicit (u32)&D_800380BC / (&allocatorFreeListHead)[1] for the $ra address (no effect without the offset reuse). activityCode is a D_8003C8E0 alias (reloc name only).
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
    /* The size is consumed before the free-list link is loaded. */
    union {
        u32 size;
        AllocatorFreeBlock *next;
    } blockPhase;
    AllocatorBlock *previous;
    AllocatorBlock *following;
    AllocatorBlock *oldNext;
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
        blockPhase.size = block->header.taggedSize;
        aligned = (s32)((u8 *)block + offset + 0xC) & mask;
        end = (u8 *)block + blockPhase.size + 0xC;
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
        remainder = (u32)block + blockPhase.size -
                    ((u32)allocated + (u32)arg0);
    } else {
        allocated = (AllocatorBlock *)((((u32)block + blockPhase.size -
                                        (u32)arg0 + 0xC) & mask) - 0xC);
        following = block->header.next;
        remainder = (u32)allocated - (u32)block;
    }
    previous = block->header.prev;
    blockPhase.next = block->nextFree;
    prevFree = block->prevFree;
    if (arg3 == 0) {
        oldNext = block->header.next;
        if (remainder >= 0x14) {
            following->next = oldNext;
            following->taggedSize = remainder - 0xC;
            if (oldNext != 0) {
                oldNext->prev = following;
            }
            remainder = 0;
            ((AllocatorFreeBlock *)following)->nextFree = blockPhase.next;
            ((AllocatorFreeBlock *)following)->prevFree = prevFree;
            if (blockPhase.next != 0) {
                blockPhase.next->prevFree = (AllocatorFreeBlock *)following;
            } else {
                D_800380BC = (AllocatorFreeBlock *)following;
            }
            if (prevFree != 0) {
                prevFree->nextFree = (AllocatorFreeBlock *)following;
            } else {
                allocatorFreeListHead = (AllocatorFreeBlock *)following;
            }
        } else {
            following = oldNext;
            if (blockPhase.next != 0) {
                blockPhase.next->prevFree = prevFree;
            } else {
                D_800380BC = prevFree;
            }
            if (prevFree != 0) {
                prevFree->nextFree = blockPhase.next;
            } else {
                allocatorFreeListHead = blockPhase.next;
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
        oldNext = allocated->next;
        if (oldNext != 0) {
            oldNext->prev = allocated;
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
        if (blockPhase.next != 0) {
            blockPhase.next->prevFree = prevFree;
        } else {
            D_800380BC = prevFree;
        }
        if (prevFree != 0) {
            prevFree->nextFree = blockPhase.next;
        } else {
            allocatorFreeListHead = blockPhase.next;
        }
        if (previous == 0) {
            allocatorFirstBlock = allocated;
        } else {
            offset = (u32)allocated - (u32)previous - 0xC;
            previous->next = allocated;
            previous->taggedSize = (previous->taggedSize & 0xFF000000) | offset;
        }
        oldNext = allocated->next;
        if (oldNext != 0) {
            oldNext->prev = allocated;
        }
        oldNext = allocated->prev;
        if (oldNext != 0) {
            oldNext->next = allocated;
        }
    }
    if (block == D_800380B0) {
        func_8000440C();
    }
    func_80024880(interruptMask);
    return (s32)((u32)allocated + 0xC);
}
