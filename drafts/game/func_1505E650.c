// func_1505E650 (src/game/game_83300.c): stage 6: full=4 text=4 reloc=0 shape=0 (Lev83, was 48 with 2 FAKE dead ifs; both FAKEs removed). Lever applied: needs the file prototype at line ~202 changed to (Game83300Actor *, u16, f32, f32, f32, f32, s32) (both in-file callers stay byte-identical; other TUs pass constants or & 0xFFFF). Fixes: entry = ((u16 (*)[4])D_800D1588[model])[arg1] (base-first addu, and the ilod keeps entry a variable so *entry shares v0 with the table pointer, cvt(arg1) gets v1); no table local, D_800D1588[model] read inline; locals entry/model/count/inner give model@0x40, inner@0x38. Left: ugen ring order at 0x1505E740: target lhu t6,0(v0) (*table) / sll t7,a3,3 (arg1*8), ours sll t6 / lhu t7 (ugen emits the entry def before the *table load; a comma-in-compare, split ifs, entry-def placement, first-word local all fail). Copy-prop variants with a table local: 50 (cvt(arg1) t0, *entry v1). Permuter 600 s from the 50-line base: best only a u8 flag local (no fix).
s32 func_150229E4(void *);
extern u8 D_800C3638;
extern u8 D_800C3654;
extern u16 D_800C5A90[];
extern void *D_800D1588[];
void func_1505DFDC(Game83300Actor *);
void func_1505E0C4(Game83300Actor *, u16 *, u8 *, s32, s32, s32, s32, f32, f32, f32, f32, s32);

void func_1505E650(Game83300Actor *arg0, u16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    u16 *entry;
    s32 model;
    s32 count;
    Game83300Inner *inner;

    model = arg0->modelIndex;
    if (D_800C3638 != 0) {
        if (D_800C3654 == 0) {
            return;
        }
        if (func_150229E4(arg0) != 0) {
            return;
        }
    }
    if (arg0->modelIndex == 0xFF) {
        return;
    }
    count = D_800C5A90[arg0->modelIndex];
    if (count == 0) {
        return;
    }
    inner = arg0->field_2D0;
    if (inner == NULL || count == 0 || arg1 >= count) {
        return;
    }
    if (D_800D1588[model] == NULL) {
        func_1505DFDC(arg0);
        return;
    }
    if (arg1 >= D_800C5A90[model]) {
        return;
    }
    entry = ((u16 (*)[4])D_800D1588[model])[arg1];
    if (*(u16 *)D_800D1588[model] == 999 || *entry == 999) {
        return;
    }
    if (*entry >= 30000) {
        func_1505DFDC(arg0);
        return;
    }
    if (*((u8 *)arg0 + 0x2FF) == 0) {
        arg3 = 0.0f;
    }
    func_1505E0C4(arg0, entry, (u8 *)inner, 0, 0, arg1, 0, arg2, arg3, arg4, arg5, arg6);
}
