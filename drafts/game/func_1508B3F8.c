// func_1508B3F8 (src/game/game_B4080.c): stage 6: full=36 text=33 reloc=2 shape=5 (D10N, base 663c2514; from D8AR's 38). 1e8f literal = own rodata D_8009DA5C (ROM word 0x4CBEBC20); callee func_15085DA8 is now pathGroupAtHeight (u8); LEVER: this file must declare 's32 func_15085DF8(f32, f32, f32, s32, s32);' (definition in game_B3020.c takes s8,s8 but the caller passes the u8 group result unextended in the stack slot, so the s8 prototype adds sll/sra). Fixed: 'searched = 1;' written after the pathGroupAtHeight call (target fills the jal slot with li s5,1 after mov.s fa0). Remaining (uopt_trace -l5): the node variable shared with the func_15085DF8 result is coloured first (adjsave 2640) into s0 because unrolled copies 2-4 (new load instances) keep the VARIABLE while the remainder loop and copy 1 (the |0 instance) use the CSE candidate ucvt(ilod list[j]) (v1) and keep only dead, deadout stores of the variable (Q2195): j/best/result s1/s2/s0 vs target s0/s1/s2 and copies 2-4 load into s0 (target v1). A loop-only node (result in level) gives the var v1 but the dead stores at the remainder/copy-1 blocks make it interfere with the candidate (a0) and every loop a-register shifts by one (133). Unroll size (Q1686): removing node (2 list reads), removing pt (inline sums) or both all lose the 4x unroll (270-275); u8/s32 node, block-scoped node, node via (search.list + j)[0] or raw ((u8 *)&search)[0x2E + j], assignment inside the pt expression: no gain; bestDist literal moved before best = 0xFF: worse (46). Next: a form whose copies 2-4 also substitute the candidate (variable dead everywhere -> result var coloured after j/best = s2).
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
} D10NSearch;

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
    D10NSearch search;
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
                            level = pathGroupAtHeight(ey);
                            searched = 1;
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
