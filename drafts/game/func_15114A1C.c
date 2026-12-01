// func_15114A1C (src/game/game_13F9D0.c): stage 3: full=61 text=61 reloc=0 shape=12 (D6D, base f1bc8bb0); struct-indexed obj (D6DObjView) gives the target's addu v0,t6,s4 operand order; structure identical, only regalloc + missing s3 save (frame 0x38 vs 0x40). Diagnosis (uopt -l5): node isvar W=40/d=3 adj 13.33 beats count 13.0 (W=52/d=4) so node takes a0 (target: count a0, node a1 + move a0,a1); i*4 13.33 > i 12.2 (target i s0, i*4 s1); target needs a callee-saved phantom web between &D_800DBEF8 (8.0) and the offset IV (6.2) that emits no code (Q1005/Q1230); const 1 vs &placedObjects tie is bit order (reading placedObjects[i].flags70 before assigning obj flips it). Tried: node as CSE'd copy after an element test (full 55, adds a move), node void*/u32, block-scoped node, while loop, byte-offset handles, obj/node dead reads after the call (node/obj themselves go callee-saved and get used), deadsweep 2 rounds (node FAKEs, full 19). ds2 (D5K) form with if (placedObjectCount && placedObjectCount) {} + if (obj == 0) {} after loop: full 20 (FAKE, obj used in s2). Notes .scratch/D6D/notes.md
typedef struct D6DObjView {
    u8 pad0[0x4E];
    u8 kind4E;
    u8 pad4F[0x20];
    u8 flags6F;
    u8 flags70;
    u8 pad71[0x2F];
} D6DObjView;

void func_15114A1C(void) {
    s32 i;
    s32 node;
    D6DObjView *obj;

    for (i = 0; i < placedObjectCount; i++) {
        obj = &((D6DObjView *)placedObjects)[i];
        if ((obj->flags70 & 1) != 1) {
            node = ((s32 *)D_800DBEF8)[i];
            if (node != 0) {
                if (obj->kind4E != 3 && !(obj->flags6F & 0x80)) {
                    func_10004074(node);
                    ((s32 *)D_800DBEF8)[i] = 0;
                } else if (((u8 *)D_800DBEFC)[i] != 0) {
                    ((u8 *)D_800DBEFC)[i]--;
                } else {
                    func_10004074(node);
                    ((s32 *)D_800DBEF8)[i] = 0;
                }
            }
        } else if (!(obj->flags6F & 0x80)) {
            ((s32 *)D_800DBEF8)[i] = 0;
        }
    }
}
