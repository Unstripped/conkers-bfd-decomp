// func_15188F84 (src/game/game_1B5CC0.c): stage 6: full=17 text=17 reloc=0 shape=2 (same size/frame/saved set); remaining: arg0 s3 vs target s2 and count copy s2 vs s3 (priority swap), placedObjects sum operand order addu t5,a0,t4 vs t5,t4,a0 and beq t5,a2 vs a2,t5. Key levers found: a 'view' index variable (=0) for D_800DBEE8[view] / (&D_80089240)[view] reproduces the a1=0 index reload in the loop (type irrelevant, 101 vs 93 insns without it); placedObjects-sum on the left of == gets placedObjects into a0. Untried: prodfirst/idxfirst sum orders with the flipped compare (.scratch/D5B/v8f84/v3.py), decl-order search for s2/s3.
extern u8 drawBufferIndex;
void func_10023A10(void *, void *, s32);
extern u8 **D_80089240;
extern u8 **D_80089250[];
extern u16 D_800DBEE8[];
extern u8 *placedObjects;

void func_15188F84(u8 *arg0) {
    s32 count;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    u8 *target;
    u8 *dst;
    s32 view;

    view = 0;
    count = arg0[1];
    cur = drawBufferIndex * count;
    other = (drawBufferIndex ^ 1) * count;
    for (i = 0; i < D_800DBEE8[view]; i++) {
        if (placedObjects + *(u16 *)(*(&D_80089240)[view] + i * 4) * 0xA0 == *(u8 **)(arg0 + 0x10)) {
            break;
        }
    }
    if (i == D_800DBEE8[view]) {
        arg0[2] = 0;
        return;
    }
    target = *D_80089250[drawBufferIndex] + (*(u16 *)(*(&D_80089240)[view] + i * 4) << 6);
    for (i = 0; i < count; i++) {
        j = i + 1;
        if (count == j) {
            dst = target;
        } else {
            dst = *(u8 **)(arg0 + 8) + ((i + other + 1) << 6);
        }
        func_10023A10(dst, *(u8 **)(arg0 + 8) + ((cur + i) << 6), 0x40);
    }
    if (arg0[1] != arg0[2]) {
        arg0[2]++;
    }
}
