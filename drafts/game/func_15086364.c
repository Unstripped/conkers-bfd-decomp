// func_15086364 (src/game/game_B3020.c): stage 6: full=6 text=6 reloc=0 shape=0; frame/callee-saved/flow exact, only loop1 (start-node neighbours) regalloc: target lbu a3 (links[i] load) + &open[openCount] in t0 + other from a3, ours load t0 / &open a3 / other from the v1 avoid copy (uilod cand 66 adj 4.3 coloured after &open cand 94 adj 6.7). Keys found: cur=i reuse with walk/relax copies, n as selection counter+walk+relax var, relax tests on n but avoid on node->links[i], openCount - 1 == k (Q2238), for (i = 0, k = 0;...) relax head, one-line flags for.
/* D9AK: needs GameB3020Point.pad7[7] split into `u8 pad7[2]; u8 links[5];` (links at 0x9). */
extern u8 D_80087298;
s32 func_15086C70(s32);
f32 pathNodeDistance(s32, s32);

s32 func_15086364(s32 start, s8 numTargets, s8 numAvoid, u8 *targets, u8 *avoid) {
    s32 i;
    s32 j;
    s32 k;
    s32 notTarget;
    s32 openCount;
    s32 pathLen;
    s32 penalty;
    s32 best;
    s32 cur;
    s32 n;
    s32 slot;
    f32 total;
    s32 newDist;
    s32 curDist;
    s32 result;
    s32 smoothed;
    f32 dx;
    f32 dy;
    f32 dz;
    GameB3020Point *node;
    GameB3020Point *other;
    s32 dist[200];
    u8 open[200];
    u8 prev[200];
    u8 path[64];
    u8 flags[64];

    D_80087298 = 0xFF;
    D_800D2354 = 0;
    if (numTargets <= 0) {
        return 0xFF;
    }
    if (start < 0 || start >= pathNodeCount) {
        return 0xFF;
    }
    notTarget = 1;
    for (j = 0; j < numTargets; j++) {
        if (start == targets[j]) {
            notTarget = 0;
        }
    }
    openCount = 0;
    if (notTarget == 0) {
        D_80087298 = start;
        return start;
    }
    for (i = 0; i < pathNodeCount; i++) {
        dist[i] = 1000000;
    }
    node = (GameB3020Point *)(pathNodes + (start << 4));
    for (i = 0; i < 5; i++) {
        if (node->links[i] != 0xFF) {
            penalty = 0;
            for (j = 0; j < numAvoid; j++) {
                if (node->links[i] == avoid[j]) {
                    penalty = 5000;
                }
            }
            other = (GameB3020Point *)(pathNodes + (node->links[i] << 4));
            open[openCount] = node->links[i];
            prev[node->links[i]] = start;
            openCount++;
            dx = node->x - other->x;
            dy = node->y - other->y;
            dz = node->z - other->z;
            dist[node->links[i]] = (s16)sqrtf(dx * dx + dy * dy + dz * dz) + penalty;
        }
    }
    pathLen = 0;
    do {
        best = 1000000;
        k = 0xFF;
        for (n = 0; n < openCount; n++) {
            if (open[n] != 0xFF && dist[open[n]] < best) {
                best = dist[open[n]];
                k = n;
            }
        }
        if (k != 0xFF) {
            if (openCount - 1 == k) {
                openCount--;
            }
            notTarget = 0;
            i = open[k];
            open[k] = 0xFF;
            for (j = 0; j < numTargets; j++) {
                if (i == targets[j]) {
                    notTarget = 1;
                }
            }
            if (notTarget) {
                D_80087298 = i;
                n = i;
                while (n != start) {
                    path[pathLen++] = n;
                    n = prev[n];
                }
                path[pathLen++] = n;
                k = 0xFF;
            } else {
                curDist = dist[i];
                node = (GameB3020Point *)(pathNodes + (i << 4));
                cur = i;
                for (i = 0, k = 0; i < 5; i++) {
                    n = node->links[i];
                    if (n != 0xFF && n != start) {
                        penalty = 0;
                        for (j = 0; j < numAvoid; j++) {
                            if (node->links[i] == avoid[j]) {
                                penalty = 5000;
                            }
                        }
                        other = (GameB3020Point *)(pathNodes + (n << 4));
                        dx = node->x - other->x;
                        dy = node->y - other->y;
                        dz = node->z - other->z;
                        newDist = (s32)sqrtf(dx * dx + dy * dy + dz * dz) + curDist + penalty;
                        if (newDist < dist[n]) {
                            slot = 0xFF;
                            for (; k < openCount; k++) {
                                if (slot == 0xFF && open[k] == 0xFF) {
                                    slot = k;
                                }
                                if (n == open[k]) {
                                    dist[n] = newDist;
                                    prev[n] = cur;
                                    k = openCount + 10;
                                }
                            }
                            if (k == openCount) {
                                prev[n] = cur;
                                dist[n] = newDist;
                                if (slot == 0xFF) {
                                    slot = openCount++;
                                }
                                open[slot] = n;
                            }
                            k = 0;
                        }
                    }
                }
            }
        }
    } while (k != 0xFF);
    if (pathLen < 2) {
        return 0xFF;
    }
    pathLen -= 2;
    result = path[pathLen];
    for (i = 0; i <= pathLen + 1; i++) flags[i] = func_15086C70(path[i]) != 0;
    total = 0.0f;
    smoothed = 0;
    if (flags[pathLen] && (!flags[pathLen + 1] || (pathLen > 0 && !flags[pathLen - 1]))) {
        smoothed = 1;
    }
    while (pathLen > 0) {
        i = pathLen - 1;
        if (flags[pathLen - 1]) {
            while (i >= 0 && flags[i]) {
                i--;
            }
            i++;
        }
        total += pathNodeDistance(path[pathLen], path[i]);
        if (!smoothed) {
            smoothed = 1;
            if (flags[pathLen]) {
                result = path[i];
            }
        }
        pathLen = i;
    }
    D_800D2354 = total;
    return result;
}
