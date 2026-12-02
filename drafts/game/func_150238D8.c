// func_150238D8 (src/game/game_50D80.c): stage 6: full=3 text=3 reloc=0 shape=0 (D8I lever pass, base 23821116; C unchanged from D8F). DERIVED (uopt -l5 + uoptemit.c reemit Ustr): expr {564} = (s32)fade->remaining has ONE live range over bb11-23 (A2C test through B24), coloured v0 (adjsave 2.75) before var remaining (v1, 2.0); the target also uses v0 for that CSE at A2C/B24, so only the A74 emission order differs. reemit's Ustr path (emit_expr(assigned_value,3) saves the CSE register, then genrop Ustr var) always loads into the CSE register and copies into the var (lhu v0; move v1,v0); the target's var-first order (lhu v1; move v0,v1) needs A74's RHS to be a different uopt candidate than {564} (so {564} gets its value from the var), yet still one lhu. Tried and >= base: 48-variant grid (assignment inline/separate/none x first-arm/else-arm/B24 var-vs-expr x A2C var-vs-expr), u16/u32/s16/u8 var with signed casts, RHS spellings (&0xFFFF, (u32), *(u16*)((u8*)fade+4), ((u16*)fade)[2]); deadsweep sweep --rounds 1 (D_800C35E8 D_800C3958 fade fadeIn remaining) no gain; D8F permuter 600s no gain. Files: .scratch/D8I/mk238*.py, t5.txt.
s32 func_150238D8(Game50D80FadeOwner *arg0, s32 arg1, u32 *arg2,
    s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    Game50D80Fade *fade;
    s32 remaining;
    s32 fadeIn;

    fade = arg0->fade;
    if ((fade->enabled != 0 && cutsceneTime[fade->owner] >= cutsceneDuration[fade->owner]) ||
        (arg0->flags & 0x80)) {
        *arg2 = 0;
        *arg6 = 0;
        func_10004074((s32)fade);
        return 1;
    }
    if (fade->event == D_800C35E8[fade->owner]) {
        Game50D80DispatchState *state = D_800C3958[fade->owner];

        if (state != NULL) {
            arg0->x = *(f32 *)state[fade->index].bytes;
            arg0->y = *(f32 *)(D_800C3958[fade->owner][fade->index].bytes + 4) +
                      *(f32 *)(D_800C3958[fade->owner][fade->index].bytes + 0x38);
            arg0->z = *(f32 *)(D_800C3958[fade->owner][fade->index].bytes + 8);
        }
    }
    if (fade->remaining != 0xFFFF) {
        if (frameTicks < fade->remaining) {
            fade->remaining -= frameTicks;
        } else {
            *arg2 = 0;
            *arg6 = 0;
            func_10004074((s32)fade);
            return 1;
        }
    }
    *arg2 = fade->level;
    if ((remaining = fade->remaining) < fade->fadeOut) {
        if (remaining != 0) {
            *arg2 = *arg2 * remaining / fade->fadeOut;
        }
    } else if (fade->fadeIn != 0) {
        fadeIn = fade->fadeIn;
        if (fade->total - fade->fadeIn < fade->remaining) {
            *arg2 = *arg2 * (fade->total - fade->remaining) / fadeIn;
        }
    }
    if (fade->remaining != 0xFFFF && cutsceneSkipState != 0) {
        *arg2 = *arg2 * cutsceneSkipTimer / 30;
        if (frameTicks >= cutsceneSkipTimer) {
            *arg2 = 0;
            *arg6 = 0;
            func_10004074((s32)fade);
            return 1;
        }
    }
    return 0;
}
