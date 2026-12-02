// func_15132B80 (src/game/game_15F680.c): stage 6: full=72 text=72 reloc=0 shape=0; frame 0x70/s0+s1/enabled@0x6B match (D6G draft, unchanged by D8E). Remaining: cursor(param) s0 / effect s1 swapped vs target, and the set-arg inner OR (set1|set2) coloured a1 where the target has t3 (later t-ring shifted by one). RULE derived (D8E uopt_trace -l 5): compute_save = refs/len with len=((n-2)>>2)+2: effect 16 refs over n=31 blocks (len 9) = 1.78, cursor 24 refs over n=34 (len 10) = 2.4, so cursor is coloured first and takes s0. The target's instruction stream has the same 16 effect / 24 cursor references, so no single dead statement can flip it (deadsweep --extra cursor effect flags textured: 899 variants, none); the target needs effect >= 22 refs at len 9, or cursor <= 17 refs at len 10 (tie at equal adjsave goes to effect's lower bit 2). A void* arg1 copied to a typed local: worse (78). Next: find the source structure that removes ~7 cursor references from uopt's view (e.g. the display-list cursor held in a second variable for part of the function, or early returns not reading cursor) before touching the OR/t3 ring.
s32 *effectGfxSetGeometryMode(s32 *, s32, s32);
void *effectGfxSetEnvColor(void *, s32, s32, s32, s32, u8 *);
s32 func_151462C8(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);
typedef s32 *(*Game15F680Draw)(s32 *, Game15F680TransformState *, s32);
extern Game15F680Draw D_800899A4[];
extern u8 D_80083740;
extern u8 D_800838C0;

s32 *func_15132B80(s32 *cursor, Game15F680TransformState *effect, s16 arg2) {
    s32 flags;
    u8 enabled;
    s32 textured;

    flags = effect->flags60;
    if (!(flags & 0x200000)) {
        return cursor;
    }
    if (flags & 0x20000) {
        return cursor;
    }
    if (!(flags & 0x40000)) {
        return cursor;
    }
    enabled = TRUE;
    if (effect->alpha70 < 0xFF) {
        { s32 *first = cursor; cursor += 2; first[0] = 0xDB060020; first[1] = (s32)&D_80083740; }
    } else {
        { s32 *first = cursor; cursor += 2; first[0] = 0xDB060020; first[1] = (s32)&D_800838C0; }
    }
    if (effect->flags60 & 0x10000) {
        if (*(s8 *)&effect->field79 != -1) {
            cursor = D_800899A4[*(s8 *)&effect->field79](cursor, effect, arg2);
        }
    }
    cursor = effectGfxSetEnvColor(cursor, 0, 0, 0, effect->alpha70, &enabled);
    cursor = effectGfxSetGeometryMode(cursor,
                                      ((effect->flags60 & 0x800) ? 0x20000 : 0) |
                                          ((effect->flags60 & 0x1000) ? 0x400000 : 0) | 5 | 0x200000,
                                      ((effect->flags60 & 0x800) ? 0 : 0x20000) |
                                          ((effect->flags60 & 0x1000) ? 0 : 0x400000) | 0x600 | 0x10000 | 0x40000 |
                                          0x80000);
    flags = effect->flags60;
    if (flags & 0x800) {
        if (flags & 0x1000) {
            textured = 1;
        } else {
            textured = 0;
        }
        cursor = (s32 *)func_151462C8((s32)cursor, (u8 *)effect + 0x14C, effect->field7A, (u8 *)effect->field7C,
                                      effect->field80, arg2, &effect->field38, textured,
                                      *(s32 *)((u8 *)effect + 0x128));
    }
    { s32 *first = cursor; cursor += 2; first[0] = 0xDA380003; first[1] = (s32)((u8 *)effect + (drawBufferIndex << 6) + 0x90); }
    { s32 *second = cursor; cursor += 2; second[0] = 0xDE000000; second[1] = ***(s32 ***)((u8 *)effect + 0x8C); }
    return cursor;
}
