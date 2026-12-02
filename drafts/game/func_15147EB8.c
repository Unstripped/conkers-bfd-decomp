// func_15147EB8 (src/game/game_175250.c): stage 3: full=52 text=52 reloc=0 shape=36; frame 0x28+s0 vs 0x30. Diagnosed: arg0 takes s0 because firstUseCost=0.25*CFG nodes (22) < caller cost of 3 calls; 4 dead do{}while(0) or a 3-iteration loop flips it to a0+home spills (target), so the original has >=2 more CFG nodes; target computes !failed once (sltiu a1 in beqz a2 delay slot) and spills it to temploc 0x18 below 5 named words (Conker set entry/state/index/count/product/list/position fits); result variable is copy-propagated, if(!result)/if((failed==0)==0) branch on a1 instead of a2; points must be a local loaded before the count test
typedef struct D7BTrailPoint {
    Vec3f position;
    f32 velocity;
    u16 phase;
    u8 pad12[2];
} D7BTrailPoint;

typedef struct D7BTrailMotion {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[2];
    u8 limit;
    s16 threshold;
    s16 scale;
    u8 checkA;
    u8 checkB;
    u8 onFail;
} D7BTrailMotion;

typedef struct D7BTrail {
    u8 pad0[0x1C];
    s16 level;
    u8 pad1E[0x2C - 0x1E];
    s8 count;
    s8 start;
    u8 pad2E[0x54 - 0x2E];
    Vec3f head;
    u8 pad60[0x94 - 0x60];
    D7BTrailPoint *points;
    D7BTrailMotion *motion;
} D7BTrail;

s8 func_15147EB8(D7BTrail *arg0) {
    D7BTrailMotion *motion;
    s8 failed;
    s32 limit;

    motion = arg0->motion;
    failed = FALSE;
    if (motion->checkA != 0) {
        if (D_8008A3E0[motion->checkA](arg0) == 0) {
            failed = TRUE;
        }
    }
    if (motion->checkB != 0 && !failed) {
        if (D_8008A3F8[motion->checkB](arg0) == 0) {
            failed = TRUE;
        }
    }
    if ((motion->flags & 0x40) && !failed) {
        if (arg0->level < motion->threshold) {
            limit = arg0->level * motion->scale;
            if (limit < motion->limit) {
                motion->limit = limit;
            }
        }
    }
    if (failed) {
        if (motion->onFail != 0) {
            D_8008A42C[motion->onFail](arg0, !failed, failed);
        }
    }
    if (arg0->count > 0) {
        arg0->head = arg0->points[arg0->start].position;
    } else {
        arg0->head.x = 0.0f;
        arg0->head.y = 0.0f;
        arg0->head.z = 0.0f;
    }
    return !failed;
}
