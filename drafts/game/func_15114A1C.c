// func_15114A1C (src/game/game_13F9D0.c): stage 3: full=61 text=61 reloc=0 shape=12 (D5K); structure identical (branch order, per-path count reloads) but 8 vs 9 saved s-regs (target saves an unused s3, frame 0x40): a phantom callee-saved candidate with priority between &D_800DBEF8 (8.0) and the offset IV (6.2); deadsweep: 'if (node && node) {}' after the first func_10004074 gives shape 0 but colours node itself callee-saved (target keeps node in a1, count in a0) -> phantom must be a separate web; tried block-local obj, offset IV, u8/s32 timer/flags/kind locals, do-while count, old m2c form (hoists &placedObjectCount)
void func_15114A1C(void) {
    s32 i;
    s32 node;
    u8 *obj;

    for (i = 0; i < placedObjectCount; i++) {
        obj = placedObjects + i * 0xA0;
        if ((obj[0x70] & 1) != 1) {
            node = ((s32 *)D_800DBEF8)[i];
            if (node != 0) {
                if (obj[0x4E] != 3 && !(obj[0x6F] & 0x80)) {
                    func_10004074(node);
                    ((s32 *)D_800DBEF8)[i] = 0;
                } else if (((u8 *)D_800DBEFC)[i] != 0) {
                    ((u8 *)D_800DBEFC)[i]--;
                } else {
                    func_10004074(node);
                    ((s32 *)D_800DBEF8)[i] = 0;
                }
            }
        } else if (!(obj[0x6F] & 0x80)) {
            ((s32 *)D_800DBEF8)[i] = 0;
        }
    }
}
