// func_1508B3F8 (src/game/game_B4080.c): stage 6: full=38 text=37 reloc=2 shape=7 (LevB40; 43 -> 38 vs old draft). Levers: nested call func_15085DA8() hidden temp replaced by named s32 level (frame spill 0x94 now matches target), searchPtr local dropped (use &search). Remaining: j/best/call-result colours (target s0/s1/s2, ours s1/s2/s0 because the shared node=call-result+list-node var colours first) + 1e8 literal D_8009DA5C as C literal. Separate call-result var (room) + loop node var gives EXACT target colours j=s0,best=s1,room=s2,node=v1 but an extra raw list-load cand (ucvt of search.list[j]) takes a0 and shifts a0-a3 + puts t0 in uopt colours (ring shifts one t-reg, 268 lines); target has ONE candidate for the loop node (v1) and no separate var, but loop without node var (use search.list[j] thrice) changes FP-literal hoisting (371-377). Frame budget: 15 function-scope words above search (i j best level actorPtr actor state node bestDist dist dx ex ey ez searched); a 16th local costs +8 frame
extern s8 D_8008FD8C;
s32 func_15085DF8(f32, f32, f32, s32, s32);
void func_100226F0(void *, s32);
void func_1508B2A8(u8, u8 *);

typedef struct {
    f32 x;
    f32 z;
    f32 radiusSq;
    f32 dist[8];
    s16 count;
    u8 list[8];
    u8 visited[0x20];
} LevB40Search;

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
    LevB40Search search;
    GameB4080Entry *entries;
    u8 *pt;

    state = (s32 *)((u8 *)D_800D23B0 + 0x55C);
    entries = D_800D23B0->entries;
    for (i = 0; i < D_8008FD8C; i++) {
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
            for (actor = D_8008FD90; actor < D_8008FD8C; actor++) {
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
                            pt = D_800D2350 + node * 0x10;
                            dx = (f32)*(s16 *)pt - *(f32 *)(actorPtr + 0x14);
                            dist = (f32)*(s16 *)(pt + 4) - *(f32 *)(actorPtr + 0x1C);
                            dist = dx * dx + dist * dist;
                            if (dist < search.dist[j] && dist < bestDist) {
                                best = node;
                                bestDist = dist;
                            }
                        }
                        if (best != 0xFF) {
                            pt = D_800D2350 + best * 0x10;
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
    for (i = 0; i < D_8008FD8C; i++) {
        if (state[i] < 0) {
            state[i] = -1;
        }
    }
    D_800D23B0->count = 0;
}
