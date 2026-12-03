// func_15114A1C (src/game/game_13F9D0.c): stage 3: full=61 text=61 reloc=0 shape=12 (frame 0x38 vs 0x40: target saves an unused s3). D8BD lever pass: the file's PlacedObject with a cast, '&((PlacedObject *)placedObjects)[i]', keeps the target's addu v0,t6,<IV> order (plain '&placedObjects[i]' gives addu v0,<IV>,t6), so D6D's local D6DObjView view is not needed. Derived rule (uopt -l5): five independent colouring-order differences remain, all priority/bit ties, no cut issue: node 13.33 (W40/3) > count 13.0 (W52/4) gives node a0 (target count a0, node a1 + 'move a0,a1' at both calls); i*4 13.33 > i 12.2 (target i s0, i*4 s1); a call-crossing phantom between &D_800DBEF8 (8.0) and the offset IV (6.2) must take s3 and emit no code: per uoptcopy (find_replacements refuses has_ilod) only a variable copied from a load-containing expression whose reads are later served from the CSE register can do that (Q1230); a dead read instead colours and uses the variable (D5K/D6D); const 1 vs &placedObjects 2.0 tie is bit order. Tried (D8BD): struct pair view of D_800DBEF8/D_800DBEFC through one pointer (folds to one base: frame 0x30, 6 saves; worse). Previous: see .scratch/D6D/notes.md (q1s 55, g1 43, ds2 2 FAKEs 20, deadsweep 19).
/* PlacedObject: the file's typedef in src/game/game_13F9D0.c (stride 0xA0; attachKind 0x4E, updateFlags 0x6F, stateFlags 0x70). */
extern s32 placedObjectCount;
extern PlacedObject *placedObjects;
void func_10004074(s32);
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;

void func_15114A1C(void) {
    s32 i;
    s32 node;
    PlacedObject *obj;

    for (i = 0; i < placedObjectCount; i++) {
        obj = &((PlacedObject *)placedObjects)[i];
        if ((obj->stateFlags & 1) != 1) {
            node = ((s32 *)D_800DBEF8)[i];
            if (node != 0) {
                if (obj->attachKind != 3 && !(obj->updateFlags & 0x80)) {
                    func_10004074(node);
                    ((s32 *)D_800DBEF8)[i] = 0;
                } else if (((u8 *)D_800DBEFC)[i] != 0) {
                    ((u8 *)D_800DBEFC)[i]--;
                } else {
                    func_10004074(node);
                    ((s32 *)D_800DBEF8)[i] = 0;
                }
            }
        } else if (!(obj->updateFlags & 0x80)) {
            ((s32 *)D_800DBEF8)[i] = 0;
        }
    }
}
