// func_1508B3F8 (src/game/game_B4080.c): stage 6: full=38 text=37 reloc=2 shape=7 (D8AR: renamed to playerActorCount/humanPlayerCount/pathNodes, type D8ARSearch; 1e8f literal = own rodata D_8009DA5C, ROM word 0x4CBEBC20, an extern f32 instead hoists its address into s6: 53). Derived rule (uopt_trace -l5): the loop node variable's stores survive (dead, deadout) in the remainder loop and the first unrolled copy, where the CSE candidate ucvt(ilod search.list[j]) carries the value, so the variable is live in those blocks and interferes with the candidate. Shared with the func_15085DF8 result (this draft) the variable colours first into s0 (call-crossing) and the candidate gets v1: copies 2-4 load into s0 (target v1) and j/best/result take s1/s2/s0 (target s0/s1/s2). A loop-only variable (separate result var room, or level reused for the loop node) fixes j/best/result but colours v1 first and pushes the candidate to a0, plus a t0 unroll-remainder var (133-134). Target has v1 for both: needs a form where the loop variable is not referenced in the remainder loop/first copy. No node variable (search.list[j] twice) loses the 4x unroll (275); u8 loop var shrinks the frame by 8; deadsweep sweep --rounds 1: no improvement.
extern s8 playerActorCount;
s32 func_15085DF8(f32, f32, f32, s32, s32);
void func_100226F0(void *, s32);

typedef struct {
    f32 x;
    f32 z;
    f32 radiusSq;
    f32 dist[8];
    s16 count;
    u8 list[8];
    u8 visited[0x20];
} D8ARSearch;

void func_1508B3F8(void) {
    s32 i;
    s32 j;
    u8 best;
    s32 level;
    u8 *actorPtr;
    s32 actor;
    s32 *state;
    s32 node;
    f32 bestDist;
    f32 dist;
    f32 dx;
    f32 ex;
    f32 ey;
    f32 ez;
    s32 searched;
    D8ARSearch search;
    GameB4080Entry *entries;
    u8 *pt;

    state = (s32 *)((u8 *)D_800D23B0 + 0x55C);
    entries = D_800D23B0->entries;
    for (i = 0; i < playerActorCount; i++) {
        if (state[i] != -1) {
            state[i] = -2;
        }
    }
    {
        for (i = 0; i < D_800D23B0->count; i++) {
            search.radiusSq = entries[i].radiusSq;
            ex = (f32)entries[i].x;
            ey = (f32)entries[i].y;
            ez = (f32)entries[i].z;
            searched = 0;
            for (actor = humanPlayerCount; actor < playerActorCount; actor++) {
                actorPtr = &actors + actor * 0x32C;
                dist = *(f32 *)(actorPtr + 0x18) - ey;
                if (dist < 200.0f && dist > -100.0f) {
                    dx = *(f32 *)(actorPtr + 0x14) - ex;
                    dist = *(f32 *)(actorPtr + 0x1C) - ez;
                    best = 0xFF;
                    if (dx * dx + dist * dist < search.radiusSq + 100.0f) {
                        bestDist = 100000000.0f;
                        if (searched == 0) {
                            search.count = 0;
                            searched = 1;
                            level = func_15085DA8(ey);
                            node = func_15085DF8(ex, ey, ez, 0, level);
                            if (node != -1) {
                                search.x = ex;
                                search.z = ez;
                                search.count = 0;
                                func_100226F0(search.visited, 0x20);
                                func_1508B2A8(node, (u8 *)&search);
                            }
                        }
                        for (j = 0; j < search.count; j++) {
                            node = search.list[j];
                            pt = pathNodes + node * 0x10;
                            dx = (f32)*(s16 *)pt - *(f32 *)(actorPtr + 0x14);
                            dist = (f32)*(s16 *)(pt + 4) - *(f32 *)(actorPtr + 0x1C);
                            dist = dx * dx + dist * dist;
                            if (dist < search.dist[j] && dist < bestDist) {
                                best = node;
                                bestDist = dist;
                            }
                        }
                        if (best != 0xFF) {
                            pt = pathNodes + best * 0x10;
                            if (state[actor] != -2) {
                                *(s32 *)((u8 *)D_800D23B0 + actor * 4 + 0x5C) = 1;
                            }
                            state[actor] = pt[7];
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < playerActorCount; i++) {
        if (state[i] < 0) {
            state[i] = -1;
        }
    }
    D_800D23B0->count = 0;
}
