// func_150238D8 (src/game/game_50D80.c): stage 6: full=3 text=3 reloc=0 shape=0; frame/insn count exact, only bb L_A74 differs: target loads remaining into the variable (lhu v1; slt v1,a0; move v0,v1) while ours loads the fade->remaining CSE expression (lhu v0; move v1,v0; as1 then compares v0). Fixed so far: block-scoped state (as1 lifts lui D_800C3958 into compare block, Q1981), fade->remaining != 0xFFFF as expression (constant-first beq, Q1326), add order 4+0x38, '(remaining = fade->remaining) < fade->fadeOut' + 'else if (fadeIn != 0) { fadeIn = fade->fadeIn; ...}' (copy move a2,v1 after the test). Tried: u16/u32/u8 remaining (ring shift / sltu), param reuse, 0xFFFFU, remaining var at L_A2C (beql v0,t0), compare spellings, permuter 600s (no gain). uopt trace: expr 61 (v0, adjsave 2.75) vs var 73 (v1, 2.0).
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
