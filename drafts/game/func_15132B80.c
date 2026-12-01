// func_15132B80 (src/game/game_15F680.c): stage 6: full=72 text=72 reloc=0 shape=0; frame 0x70/s0+s1/enabled@0x6B match. Remaining: cursor(param) coloured s0 and effect s1 (target effect=s0, cursor=s1; uopt adjsave cursor 2.4 > effect 1.78), and the set-arg inner OR (set2|set1) goes to a1 (ugen dest hint) where target uses ring temp t3, shifting every later t-reg by one. Frame needs callback inlined (*(s8*)&field79) and lazily-evaluated (flags60 & 0x1000) (no lighting var in block after call: R forbids v0).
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
