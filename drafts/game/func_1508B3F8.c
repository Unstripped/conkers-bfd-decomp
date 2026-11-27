// func_1508B3F8 (src/game/game_B4080.c): stage 5-6: full=134 text=133 reloc=2 shape=12 (deadsweep); 369 insns/frame 0x140/unroll/all FP regs/fs/s regs match; owns literal 1e8f (0x8009DA5C = 100000000.0f, replaces extern D_8009DA5C: lead must add a 4-byte sub-pool at 0x8009DA5C); open: node var allocates a0 (target v1, one candidate) + extra temploc shifting IV spill 0x90 vs 0x94 and ring t0/t1; as1 body budget for 4x unroll is tight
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
} B40BSearch;

void func_1508B3F8(void) {
    s32 i;
    s32 j;
    u8 best;
    s32 room;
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
    B40BSearch search;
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
                            room = func_15085DF8(ex, ey, ez, 0, func_15085DA8(ey));
                            if (room != -1) {
                                search.x = ex;
                                search.z = ez;
                                search.count = 0;
                                func_100226F0(search.visited, 0x20);
                                func_1508B2A8(room, (u8 *)&search);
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
