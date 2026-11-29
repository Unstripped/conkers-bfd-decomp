// actorCmdPlaySound (src/game/game_981E0.c): stage 5: full=64 text=64 reloc=0 shape=12 (D3R, from 135): currentActor read directly (no actor local), s32 kind, 'u8 model' last-declared, second 0.5 literal spelled '0.50f' (Q0473/Q1725; div.s 0.5/limit then lands in the limit<speed block like the target). Left: (1) prologue: lbu goes straight into kind; target = lbu v0 + 'move a2,v0' hoisted into the beqz stall + then-arm 'b' to next, i.e. an else-arm 'kind = model' (tried: that form colours kind a1 and spills the currentActor candidate, adjsave 0.71 < kind 1.33; full=80); (2) volume colours t0, target a2 (a2 forbidden in its range); (3) sound 'lw a2,0x4C(sp)' not hoisted above 'bne type,12'. Permuter hints scored lower but look wrong: 'type = commandArg & 0x3800; switch (type)' full=43 (selector becomes a3, target keeps the shared cfe selector temp in v0); 'model = definition[5]; kind = D_80086CAC[model][0]' full=44; both together 83. Union sound = same as ((u16 *)&sound)[1].
void actorCmdPlaySound(void) {
    s32 sound;
    u32 requestedKind;
    u16 volume;
    f32 speed;
    f32 limit;
    s32 kind;
    s32 type;
    u8 *definition;
    u8 model;

    sound = commandArg & 0x7FF;
    model = currentActor[4];
    definition = modelInfoTable[model];
    requestedKind = (u32)commandArg >> 24;
    kind = model;
    if (definition[4] != 0) {
        kind = D_80086CAC[definition[5]][0];
    }
    D_800D187C = 0;
    switch (commandArg & 0xC000) {
    case 0x4000:
        if (kind != requestedKind) {
            return;
        }
        break;
    case 0x8000:
        if (kind == requestedKind) {
            return;
        }
        break;
    }
    if (commandArg & 0x10000) {
        D_800D187C = commandArg + 1;
        return;
    }
    volume = 32000;
    switch (commandArg & 0x3800) {
    case 0x2000:
        if (maxPlayerIndex >= 2) {
            return;
        }
        type = func_1510F8CC(*(s32 *)(currentActor + 0x184));
        if (type == 12 && (f32)*(s16 *)(currentActor + 0xCC) > -17.0f) {
            sound = func_1000F568(156, 2);
        } else if (D_80099C48 != *(f32 *)(currentActor + 0x118) &&
                   *(f32 *)(currentActor + 0x18) <= *(f32 *)(currentActor + 0x118)) {
            sound = func_10011EB8(8, 0, sound);
            type = 8;
        } else {
            sound = func_10011EB8(type, &volume, sound);
        }
        if (sound != 0) {
                    if (*(f32 **)(currentActor + 0x31C) != 0) {
                speed = **(f32 **)(currentActor + 0x31C);
            } else {
                speed = *(f32 *)(currentActor + 0x20);
            }
            if (type == 12) {
                limit = 10.0f;
            } else {
                limit = 30.0f;
            }
            if (limit < speed) {
                speed = limit;
            }
            if (speed < 0.0f) {
                speed = 0.0f;
            }
            speed *= 0.50f / limit;
            speed += 0.5f;
            volume = (u32)((f32)(u32)volume * speed);
            if (type == 8) {
                func_10010630(((u16 *)&sound)[1], currentActor, volume, 500, 2500);
                return;
            }
            goto play;
        }
        break;
    case 0:
play:
        func_10010154(((u16 *)&sound)[1], currentActor, volume, 500, 2500);
        return;
    case 0x1000:
        func_10010344(((u16 *)&sound)[1], currentActor, 32000U, 500, 2500);
        return;
    case 0x3800:
        if (func_1001147C(*(u16 *)(currentActor + 0x8E)) != sound) {
            func_10010154(sound & 0xFFFF, currentActor, volume, 500, 2500);
            return;
        }
        break;
    case 0x3000:
        func_10010630(((u16 *)&sound)[1], currentActor, 32000, 500, 2500);
        break;
    }
}
