// func_1507E2B0 (src/game/game_AB760.c): stage 6: full=2 text=2 reloc=0 shape=2; u32 one with defs in bb3 (before the +0x120 test) and bb9 (after timestep) plus '| 0' FAKE copy-prop blockers (Q0453): everything matches except uopt hoists the bb9 'one = 1' to the bb5 join (li a1,1 at L314 instead of after lw frameTicks; Q0462). Diagnosis (uopt -l5, Q1417 adjsave=refs/bucket(blocks)): the target's a1 in bb3-4 and bb9-15 must be ONE candidate (v0/v1 forbidden only via bb9), coloured after temp(v0)/timestep(v1) at 1.5, but one with def bb3 + 2 uses bb4 + def bb9 + use bb15 over 6 blocks is 5/3=1.67 (takes v0: n_dead0/q_arm2 with a dead 'one = 0' that stops the hoist, full=11 shape=0). Needs <=4 refs or >=10 live blocks without the hoist. Def in bb4 is locally propagated (first arm v0, full=3 shape=0). Permuter 600s: best = this. Variants .scratch/D6H/e2b0/
struct GameAB760State;
extern u8 D_800C35EA;
extern s32 frameTicks;

void func_1507E2B0(struct GameAB760State *arg0) {
    u8 *state = (u8 *)arg0;
    s32 temp_v0;
    u32 one;
    s32 timestep;

    /* `one` is a register variable (a1) with two definitions (bb3, bb9);
     * `| 0` blocks copy propagation of the constant (Q0453/Q0520). */
    if ((state[4] != 0x2B) && (D_800C35EA != 1)) {
        if (state[0x127] != 0xFF) {
            one = 1;
            if (*(u8 *)((u8 *)*(void **)(state + 0x31C) + 0x120) != 0) {
                state[0x6A] = one | 0; // FAKE: blocks copy propagation (Q0453)
                state[0x6B] = one | 0; // FAKE: blocks copy propagation (Q0453)
                return;
            }
        }
        if ((s32)state[0x6A] >= 3) {
            state[0x6A] = 0;
        }
        if ((s32)state[0x6B] >= 3) {
            state[0x6B] = 0;
        }
        temp_v0 = state[0x6E];
        timestep = frameTicks;
        one = 1;
        if (temp_v0 >= timestep) {
            state[0x6E] = temp_v0 - timestep;
            return;
        }
        state[0x6E] = 0;
        if (state[0x6C] != 1) {
            state[0x6A] ^= 1;
            state[0x6B] ^= 1;
            if (state[0x6A] == 0) {
                state[0x6E] = (randomU32() % 140U) + 0xA;
                return;
            }
            state[0x6E] = one | 0; // FAKE: blocks copy propagation (Q0453)
        }
    }
}
