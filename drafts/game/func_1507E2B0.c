// func_1507E2B0 (src/game/game_AB760.c): stage 6: full=0 text=0 reloc=0 shape=0; matches as C (D6N copy .scratch/D6N/game_AB760.c: whole-file fdiff TEXT OK, objdump -dr identical) but needs SIX FAKE steers ('!= 1U' x2, '(u8)(one | 0)', 'one | 0' x2, dead 'one = 0;'): +120 hack debt vs -100 decomp, so not merged; find a natural form for the one-variable a1 web (Q0462 PRE hoist, Q1417 refs/blocks < 1.5)
void func_1507E2B0(struct GameAB760State *arg0) {
    u8 *state = (u8 *)arg0;
    s32 temp_v0;
    s32 one;
    s32 timestep;

    /* `one` is one register candidate (a1) with definitions before the +0x120 test and after
     * the timestep read; it must colour after temp_v0/timestep (adjsave < 1.5, Q1417). */
    if ((state[4] != 0x2B) && (D_800C35EA != 1U)) { // FAKE: 1U keeps the compare constant (a2) apart from one's s32 1
        if (state[0x127] != 0xFF) {
            one = 1;
            if (*(u8 *)((u8 *)*(void **)(state + 0x31C) + 0x120) != 0) {
                state[0x6A] = (u8)(one | 0); // FAKE: | 0 blocks copy propagation (Q0453); the CSE'd (u8) cvt counts one load
                state[0x6B] = one | 0; // FAKE: blocks copy propagation (Q0453)
                return;
            }
        }
        if ((s32)state[0x6A] >= 3) {
            state[0x6A] = 0;
        }
        if ((s32)state[0x6B] >= 3) {
            state[0x6B] = 0;
            one = 0; // FAKE: dead store stops uopt hoisting the next one = 1 to the join (Q0462)
        }
        temp_v0 = state[0x6E];
        timestep = frameTicks;
        one = 1;
        if (temp_v0 >= timestep) {
            state[0x6E] = temp_v0 - timestep;
            return;
        }
        state[0x6E] = 0;
        if (state[0x6C] != 1U) { // FAKE: 1U, see the first test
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
