#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12E540.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * Teardown hooks of an object that owns up to five effect nodes and a sound: the object-level
 * functions destroy or release every owned effect, and each effect-kind hook clears the owner
 * slot that points at the dying node (the node keeps a back pointer to its owner).
 */

void func_100111C8(u16);

/* The part of the owning object that starts 0x110 bytes in. */
typedef struct Game12E540Owned {
    u8 pad00[0x24];
    void *effects[5];
    u8 pad38[0x58];
    u16 soundHandle;
} Game12E540Owned;

typedef struct Game12E540Owner {
    u8 pad00[0x110];
    Game12E540Owned owned;
} Game12E540Owner;

void func_15101090(Game12E540Owner *owner) {
    Game12E540Owned *owned;

    owned = &owner->owned;
    if (owned->soundHandle != 0) {
        func_100111C8(owned->soundHandle);
    }
    if (owned->effects[1] != NULL) {
        effectNodeDestroy(owned->effects[1]);
    }
    if (owned->effects[2] != NULL) {
        effectNodeDestroy(owned->effects[2]);
    }
    if (owned->effects[0] != NULL) {
        effectNodeDestroy(owned->effects[0]);
    }
    if (owned->effects[3] != NULL) {
        effectNodeDestroy(owned->effects[3]);
    }
    if (owned->effects[4] != NULL) {
        effectNodeDestroy(owned->effects[4]);
    }
    effectGeneratedQuadDestroyDefault(owner);
}

void func_15101148(Game12E540Owner *owner) {
    Game12E540Owned *owned;

    owned = &owner->owned;
    if (owned->effects[1] != NULL) {
        effectNodeDestroyFree(owned->effects[1]);
    }
    if (owned->effects[2] != NULL) {
        effectNodeDestroyFree(owned->effects[2]);
    }
    if (owned->effects[0] != NULL) {
        effectNodeDestroyFree(owned->effects[0]);
    }
    if (owned->effects[3] != NULL) {
        effectNodeDestroyFree(owned->effects[3]);
    }
    if (owned->effects[4] != NULL) {
        effectNodeDestroyFree(owned->effects[4]);
    }
    effectGeneratedQuadDestroyFreeDefault(owner);
}

void func_151011E8(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0x124))->owned;
    owned->effects[1] = 0;
    effectGeneratedQuadDestroyDefault(node);
}

void func_15101210(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0x124))->owned;
    owned->effects[1] = 0;
    effectGeneratedQuadDestroyFreeDefault(node);
}

void func_15101238(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0x18))->owned;
    owned->effects[2] = 0;
    lightTypeDestroyDefault(node);
}

void func_15101260(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0x18))->owned;
    owned->effects[2] = 0;
    lightTypeDestroyFreeDefault(node);
}

void func_15101288(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0xD0))->owned;
    owned->effects[0] = 0;
    func_1513173C(node);
}

void func_151012B0(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0xD0))->owned;
    owned->effects[0] = 0;
    func_1513175C(node);
}

void func_151012D8(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0x170))->owned;
    owned->effects[3] = 0;
    func_151411A4(node);
}

void func_15101300(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0x170))->owned;
    owned->effects[3] = 0;
    func_151411C4(node);
}
void func_15101328(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0xA8))->owned;
    owned->effects[4] = 0;
    func_1513173C(node);
}

void func_15101350(u8 *node) {
    Game12E540Owned *owned;

    owned = &(*(Game12E540Owner **)(node + 0xA8))->owned;
    owned->effects[4] = 0;
    func_1513175C(node);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_12E540/func_15101378.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_12E540/func_151019C4.s")
