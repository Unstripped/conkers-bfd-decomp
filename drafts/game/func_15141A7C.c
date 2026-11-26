// func_15141A7C (src/game/game_16EE20.c): stage 3 (1 insn short): full=3 text=3 reloc=0 shape=2; frame 0x48 and s0-s3 match. Levers: struct view (S16EE20Callback) for result check/count/call + s32-free; loop object assigned first, check via current->object, call via object (reloads id like target); nested { u8 *object; } scope (.bgnb) keeps lui s0/addiu s1 ahead of the 0x2F4 load (fixes beqz/nop). Remaining: loop bottom target 'lw t8,20(t7); sw t8,60(sp); jal; move a0,t8', ours 'lw a0,20(t7); jal; sw a0,60(sp)': ugen emits move $4,$24 and as1 coalesces it; as1probe: only a label between lw/sw and move fixes (full=0), but a real C label (L:;) makes ugen reload lw a0,60(sp) (k1), next-var + label colours next a0 (k7). Tried while/for/assignment-in-arg/next var/continue: no change.
typedef struct S16EE20Callback {
    void *fn;
    s32 count;
} S16EE20Callback;

typedef struct S16EE20Link {
    u8 pad0[0x10];
    u8 *object;
    struct S16EE20Link *next;
} S16EE20Link;

void func_15141A7C(void *arg0, s32 arg1) {
    s32 index;
    s32 result;
    S16EE20Link *current;

    if (D_800BE616 != 0) {
        return;
    }
    index = func_15141C0C(arg0);
    if (D_8008A084[index] != 0) {
        result = ((s32 (*)(s32, void *))D_8008A084[index])(
            func_15141CC0(func_1510F8CC(*(s32 *)((u8 *)arg0 + 0x184))), arg0);
        if (result != -1 && ((S16EE20Callback *)D_8008A0B4)[result].fn != NULL) {
            if (((S16EE20Callback *)D_8008A0B4)[result].count > 0) {
                func_15141E38(arg0, result);
            } else {
                ((void (*)(void *, s32, s32, s32))((S16EE20Callback *)D_8008A0B4)[result].fn)(
                    arg0, arg1, 0, result);
            }
        }
    }
    {
        u8 *object;

        current = *(S16EE20Link **)((u8 *)arg0 + 0x2F4);
        if (func_1514ECE0(current, 0x1A, (void **)&current) != 0) {
            do {
                object = current->object;
                if (((S16EE20Callback *)D_8008A0B4)[*(s32 *)(current->object + 0x28)].fn != NULL) {
                    ((void (*)(void *, s32, s16))((S16EE20Callback *)D_8008A0B4)[*(s32 *)(object + 0x28)].fn)(
                        arg0, arg1, *(s16 *)(object + 0xE));
                }
                current = current->next;
            } while (func_1514ECE0(current, 0x1A, (void **)&current) != 0);
        }
    }
}
