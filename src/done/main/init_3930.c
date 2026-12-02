#include "types.h"

/*
 * Reviewed source unit: src/main/init_3930.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

extern u8 extendedMemoryActive;
extern u32 rdpFifoStart;
extern u32 rdpFifoEnd;
extern u32 D_80038098;
extern u32 scratchBuffer;

void func_80003930(void) {
    if (extendedMemoryActive != 0) {
        rdpFifoStart = 0x807F5000;
        rdpFifoEnd = 0x807FE000;
        scratchBuffer = 0x807FE000;
        D_80038098 = 0x807F5000;
        return;
    }
    rdpFifoStart = 0x803F5000;
    rdpFifoEnd = 0x803FE000;
    scratchBuffer = 0x803FE000;
    D_80038098 = 0x803F5000;
}
