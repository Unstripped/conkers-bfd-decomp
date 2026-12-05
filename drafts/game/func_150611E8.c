// func_150611E8 (src/game/game_83300.c): stage 6: full=21 text=21 reloc=0 shape=0 (D10F); only FP registers differ (target speed f2 / blend f16 / FP ring one ahead, ours f0/f2). Levers found: (*(T ***)&pathPointTables)[path][i].x ixa field subscripts drop the cvt so uopt unrolls 4x and strength-reduces the whole element address; s32 count; bestIndex != count - 1 (uopt rewrites to count-first beq); byte-offset (u8 *)points + bestIndex * 8 for base-first addu; next-then-prev distances via dx/dz + nextDist; s32 angle + u16 yaw copy (andi early, ori t9 from v0); locals ordered points,bestIndex,best,i,x,z,count,speed,blend for the 0x38 frame
typedef struct D10FPathPoint {
    s16 x;
    s16 y;
    s16 z;
    u16 speed;
} D10FPathPoint;

void func_150611E8(u8 *actor, s32 path) {
    D10FPathPoint *points;
    s32 bestIndex;
    s32 best;
    s32 i;
    s16 x;
    s16 z;
    s32 count;
    f32 speed;
    f32 blend;
    D10FPathPoint *point;
    s32 dx;
    s32 dz;
    u32 rawSpeed;
    u16 yaw;
    u8 *link;
    s32 angle;
    s32 nextDist;

    count = ((u8 *)pathPointCounts)[path];
    if (count >= 3) {
        x = *(f32 *)(actor + 0x14);
        z = *(f32 *)(actor + 0x1C);
        best = 0x7FFFFFFF;
        for (i = 0; i < count; i++) {
            dx = x - (*(D10FPathPoint ***)&pathPointTables)[path][i].x;
            dz = z - (*(D10FPathPoint ***)&pathPointTables)[path][i].z;
            if (dx * dx + dz * dz < best) {
                bestIndex = i;
                best = dx * dx + dz * dz;
            }
        }
        if (bestIndex != 0 && bestIndex != count - 1) {
            points = (*(D10FPathPoint ***)&pathPointTables)[path];
            if (best >= 0x6D61) {
                point = (D10FPathPoint *)((u8 *)points + bestIndex * 8);
                dx = x - point[1].x;
                dz = z - point[1].z;
                nextDist = dx * dx + dz * dz;
                dx = x - point[-1].x;
                dz = z - point[-1].z;
                if (dx * dx + dz * dz < nextDist) {
                    bestIndex--;
                }
            }
            point = (D10FPathPoint *)((u8 *)points + bestIndex * 8);
            rawSpeed = point[1].speed;
            if (rawSpeed == 0) {
                speed = 8.0f;
            } else {
                speed = rawSpeed;
            }
            blend = speed * D_8009968C;
            if (blend > 1.0f) {
                blend = 1.0f;
            }
            angle = yawFromXZDelta(point[1].x - point[0].x, point[0].z - point[1].z, 0);
            yaw = angle;
            link = *(u8 **)(actor + 0x31C);
            if (link != NULL && speed > 20.0f) {
                *(s16 *)(link + 0x68) = angle | 1;
            }
            actorBlendDrift((s32)actor, yaw, speed, blend);
        }
    }
}
