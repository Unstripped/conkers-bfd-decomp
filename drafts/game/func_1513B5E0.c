// func_1513B5E0 (src/game/game_168A90.c): stage 6: full=2 text=2 reloc=0 shape=2 (D9D re-measured at base 4f79cba1 with the draft's Game168A90Allocated first[4]/second[4] layout; C unchanged). New data on the D8BE as1 rule (IV init must carry the lowest .loc line): (1) cfe emits ONE .loc for a whole for-header at the 'for' keyword line, however init/cond/incr are split across lines (multi-line headers, comma-split init: full 2-3), so the uopt IV init (inherits the header .loc) can never sort below a for-init; (2) an explicit cursor variable initialised on the line before 'index = 0' gives the exact pre-loop schedule (with 'cursor = ...+4;' before 'buffer += ...' the loop bottom matches too) but costs a 10th named word: spill 0x50->0x4C and cursor/buffer take s0/s1 swapped (full 13); a ternary kind in the call args also costs a cfe temp word (full 16); reusing kind as the cursor (one s32 variable, casts) fixes the schedule but colours kind in s1 and shrinks the frame by 8 (full 20); dropping buffer for an index*stride expression is not strength-reduced (multu in the loop, full 49-66); reading back first[index] for the first call is forwarded and scores 2 (equivalent form). No natural C left: the remaining routes are a frame-word steer for the cursor form or a .loc steer. | stage 6: full=2 text=2 reloc=0 shape=2 (D8BE, base ffea265c; was 8; parked NON_MATCHING in .scratch/D8BE/game_168A90.c). Block 1 fixed by a nested scope declaring kind opened right after the header call (.bgnb = as1 block boundary; as1probe scan: a label after 'sw v0,0x70(sp)' gives 2; Q1647); kind's word keeps the spill at 0x50. Remaining: pre-loop order only (target 'move s1,s7' before 'sw t0,76(s7)', 'addiu s0,s7,248' after 'move s2,zero'). as1 rule (locgrid/order probes, robust to record order): ties break by .loc line and need line(IV init move s1,s7) < line(index=0) < line(buffer init); the guard's own line is irrelevant. The uopt IV init carries no LOC and inherits the last LOC before it (for/while/if guard line), which is never below the index-init line in C (for-init, comma-split for-init, while, if+do-while, index=0 moved up, buffer in for-incr all tried). An explicit cursor variable gets the exact schedule but adds a named word (spill 0x50->0x4C; Q2048) and swaps s0/s1; sibling scopes do not share words; if/else kind = ternary. Permuter 600 s from this form: no improvement.
typedef struct Game168A90Allocated {
    u8 pad00[0x4C];
    s32 *source;
    s32 size;
    s32 value;
    void *first[4];
    void *second[4];
} Game168A90Allocated;

extern s32 maxPlayerIndex;
s32 *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
void func_1510CE60(s32, s32, s32, s32, void *);
void *func_10022EC0(void *, const void *, u32);

typedef struct D8BESpawnView {
    u8 pad00[0x30];
    s32 field30;
    s32 field34;
} D8BESpawnView;

void *func_1513B5E0(s8 *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    u32 itemSize;
    s32 *header;
    s32 total;
    s32 index;
    u8 *buffer;
    u32 status;
    s32 count;
    Game168A90Allocated *result;

    header = func_1502B6BC(&status, 0, &count, 2, ((D8BESpawnView *)arg0)->field30,
                           ((D8BESpawnView *)arg0)->field34);
    {
        s32 kind;

        itemSize = *header - (s32)header - 0x28;
        total = itemSize * 2 * (maxPlayerIndex + 1);
        kind = arg1 ? 0x54 : 0x38;
        result = func_15167A68(kind, arg4, arg2 + total + 0xF8, 2, arg3, 1);
        if (result == NULL) {
            return NULL;
        }
        func_10022EC0((u8 *)result + 0x10, arg0, 0x3C);
        result->source = header;
        buffer = (u8 *)result + 0xF8;
        for (index = 0; index < maxPlayerIndex + 1; index++) {
            result->first[index] = buffer;
            result->second[index] = buffer + itemSize;
            func_10022EC0(buffer, (u8 *)header + 0x28, itemSize);
            func_10022EC0(result->second[index], (u8 *)header + 0x28, itemSize);
            buffer += (s32)(itemSize * 2);
        }
        result->value = *header;
        result->size = total;
        func_1510CE60(result->value, 0, 1, 0x3E, NULL);
        return result;
    }
}
