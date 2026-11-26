// func_1505E650 (src/game/game_83300.c): stage 4: full=48 text=48 reloc=0 shape=28 (G83Near, was 61/64; two deadsweep FAKE dead ifs on D_800C3638); needs u16 arg1 in the file prototype (line 202: void func_1505E650(Game83300Actor *, u16, ...)); both callers (lines 234, 667) still match under whole-file fdiff with it. Left: arg0 stays memory-resident (sw a0,72(sp) at entry, lw before every use) where the target keeps a0 coloured and spills only around func_150229E4 (sw a0,0x48(sp)/lw a0,0x48(sp)); arg1 not coloured either (target: lhu a3,0x4E(sp) at entry, sh/lhu around the call). arg0's post-call piece has adjsave~0 and forbidden v0..t0 (all 7 taken by interfering webs: model, count, cvt(count), cvt(arg1), table, entry...). u8/u16/s32/u32 model/count types, index copy of arg1 (72 variants) did not change it.
s32 func_150229E4(void *);
extern u8 D_800C3638;
extern u8 D_800C3654;
extern u16 D_800C5A90[];
extern void *D_800D1588[];
void func_1505DFDC(Game83300Actor *);
void func_1505E0C4(Game83300Actor *, u16 *, u8 *, s32, s32, s32, s32, f32, f32, f32, f32, s32);

// deadsweep round 2: full=48 text=48 inserted `if (D_800C3638 == 0) {}` at line 25
void func_1505E650(Game83300Actor *arg0, u16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    Game83300Inner *inner;
    u16 *entry;
    u8 *table;
    s32 model;
    u16 count;

    model = arg0->modelIndex;
    if (D_800C3638 && D_800C3638) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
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
    if (D_800C3638 == 0) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
    inner = arg0->field_2D0;
    if (inner == 0 || count == 0 || arg1 >= count) {
        return;
    }
    table = (u8 *)D_800D1588[model];
    if (table == 0) {
        func_1505DFDC(arg0);
        return;
    }
    if (arg1 >= D_800C5A90[model]) {
        return;
    }
    entry = (u16 *)(table + (arg1 * 8));
    if (*(u16 *)table == 0x3E7 || *entry == 0x3E7) {
        return;
    }
    if (*entry >= 0x7530) {
        func_1505DFDC(arg0);
        return;
    }
    if (*((u8 *)arg0 + 0x2FF) == 0) {
        arg3 = 0.0f;
    }
    func_1505E0C4(arg0, entry, (u8 *)inner, 0, 0, arg1, 0, arg2, arg3, arg4, arg5, arg6);
}
