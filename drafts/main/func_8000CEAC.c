// func_8000CEAC (src/main/init_B1B0.c): stage 3 (D8G draft unchanged; D8M base 3e32e17f re-score full=98, 310 vs 312): diagnosis only this pass. Ring renaming starts at 'andi t1,v1,0xffff': u16 remaining with '& 0xFFFF' emits two andi (as1 deletes one) and burns one ring register, so every later $t name is one step ahead; the target's single 'andi v0,v1,0xFFFF' is u32 remaining = masks[bit] & 0xFFFF (D8G d_u32, which also gives the Q2127 loop-head move). In the switch head the target ugen emits the D_80041970 row (a1) before the D_800417C0 record address (a3); d_u32 emits a3 first. Writing D_800417C0[arg0][bit] = step in every case instead of the record pointer: worse (203/222). Next: on d_u32 find what puts the 70-row CSE ahead of the record address (statement order of the first case), then the 0x70/0x58 spill temps (Q0553 slot order). | stage 3: full=98 text=84 reloc=9 shape=34 (310 vs 312 insns); D8G 2026-12-02 base 5780b1b0. remaining declared u16 (`remaining >>= 1`) makes masks[bit] load into v1 like the target (lhu v1; andi). Residuals: (1) target keeps the loop-carried mask in v0 and copies it to t1 at the loop head (`beqz t8; move t1,v0`): a block-scoped `u32 bits = remaining;` in the while body with latch `remaining = (bits >> 1) & 0xFFFF` reproduces that head copy exactly (.scratch/D8G/vce/d_u32.c, full 154) but then the latch order (target: addiu a2 first, `move v0,t3` in the exit-branch slot, bnezl on t3) and the temp slots shift; (2) uopt temp slots: target slot-expr spill 0x70, t0 (D_800418B0+arg0*64) 0x58; ours 0x6C/0x50 (one extra reserved temp ahead; a missing temp-reserving candidate); (3) body lui/addiu order and a0-vs-t6 temp. Tried: s32/u32/u16 remaining, (u16) casts, slot variants (no slot var: 7 named locals fixes slot 0x70 but shifts masks home), named switch local, block-scoped bit copy (312 insns but shape 42). Permuter 600s from this body: best 1370 only via two function-scope int copies of bit in the inner loop. Notes: frameTicks/actors are D_800BE9E4/D_800CC2D0 aliases (reloc names only).
extern s32 D_800417C0[][16];
extern s32 D_800418B0[][16];
extern s32 D_80041880[];
extern s32 D_80041890[];
extern s32 D_800418A0[];
extern u8 D_80041970[][16];
extern u8 D_800419A0;
extern u8 actors[];
void func_8507E7E4(void *, u8, u8, s32, s32);
void func_800084D8(u8);
void func_80008F58(u8);

void func_8000CEAC(s32 arg0) {
    void *message;
    s32 *modes;
    s32 step;
    SequenceRecordState *record;
    SequenceRecordState **slot;
    u16 *masks;
    u16 remaining;
    s32 bit;

    slot = &channelSequenceRecords[arg0];
    record = *slot;
    if (record != 0) {
        modes = record->field8;
        masks = record->fieldC;
        D_800418AC[arg0] = 0;
        while (func_80023440((OSMesgQueue *)(sequenceEventQueues + arg0 * 0x18),
                            &message, 0) == 0) {
            bit = (s32)message & 7;
            if ((s32)message & 0x10) {
                if ((u32)bit < 2) {
                    step = 0x514;
                    message = (void *)((s32)message >> 5);
                    if (D_80041890[arg0] != 0) {
                        D_800418A0[arg0] = (s32)message - D_80041890[arg0];
                    }
                    D_80041890[arg0] = (s32)message;
                    D_80041880[arg0] = (s32)message;
                }
                if (masks[bit] != 0) {
                    remaining = masks[bit] & 0xFFFF;
                    bit = 0;
                    D_800418AC[arg0] |= remaining & 0x7F;
                    while (bit < 16 && remaining != 0) {
                        if (remaining & 1) {
                            /* The record snapshot is dead until the queue is drained. */
                            record = (SequenceRecordState *)&D_800417C0[arg0][bit];

                            switch (modes[bit]) {
                            default:
                                D_80041970[arg0][bit] |= 1;
                                D_800418B0[arg0][bit] = step * frameTicks;
                                *(s32 *)record = step;
                                break;
                            case 0:
                                D_80041970[arg0][bit] ^= 1;
                                D_800418B0[arg0][bit] = 0x8000;
                                *(s32 *)record = step;
                                break;
                            case 1:
                                step >>= 1;
                                D_80041970[arg0][bit] ^= 1;
                                if (D_80041970[arg0][bit] == 0) {
                                    D_800418B0[arg0][bit] = step * frameTicks + 0x8000;
                                }
                                *(s32 *)record = step;
                                break;
                            case 2:
                                D_80041970[arg0][bit & 7] ^= 1;
                                D_80041970[arg0][bit | 8] = D_80041970[arg0][bit & 7] ^ 1;
                                D_800418B0[arg0][bit & 7] = 0x8000;
                                D_800418B0[arg0][bit | 8] = 0x8000;
                                *(s32 *)record = 0;
                                break;
                            }
                        }
                        bit++;
                        remaining >>= 1;
                    }
                }
                D_800419A0 = arg0;
            } else if (sequenceEventFlags & 1) {
                func_8507E7E4(actors, 0x44, 1, 0x12, 5);
            }
        }
        record = *slot;
        if (record->current == 0) {
            D_800418AC[arg0] |= 0x80;
            if (record->pauseMode == 0) {
                func_80008F58(arg0);
                (*slot)->pauseMode = 1;
            }
        } else if (record->pauseMode == 1) {
            func_800084D8(arg0);
            (*slot)->pauseMode = 0;
        }
        for (bit = 0; bit != 16; bit++) {
            if (D_800418B0[arg0][bit] != 0) {
                D_800418B0[arg0][bit] -= D_800417C0[arg0][bit] * frameTicks;
                if (D_800418B0[arg0][bit] < 0) {
                    D_800418B0[arg0][bit] = 0;
                }
            }
        }
    }
}
