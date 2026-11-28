// actorCmdPlaySound (src/game/game_981E0.c): stage 5: full=135 text=131 reloc=4 shape=52; frame 0x50, block order, compare chains (no jump table) match, 278 vs 276 lines; regs differ: target type v0 (lbu), kind a2 (or a2,v0,zero, no andi), requestedKind a3, definition a0; ours type a3, kind via andi a0; u8 type/kind variants worse; tail speed-calc order (lui at/mtc1, div.s) differs. fdiff gives 'unexpected table relocation' for the whole file, compared via objdump.
void actorCmdPlaySound(void) {
    s32 sound;
    u32 requestedKind;
    u16 volume;
    f32 speed;
    f32 limit;
    u8 kind;
    s32 type;
    u8 *actor;
    u8 *definition;

    actor = currentActor;
    sound = commandArg & 0x7FF;
    type = actor[4];
    definition = D_800D1C90[type];
    requestedKind = (u32)commandArg >> 24;
    kind = type;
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
        type = func_1510F8CC(*(s32 *)(actor + 0x184));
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
            actor = currentActor;
            if (*(f32 **)(actor + 0x31C) != 0) {
                speed = **(f32 **)(actor + 0x31C);
            } else {
                speed = *(f32 *)(actor + 0x20);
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
            speed *= 0.5f / limit;
            speed += 0.5f;
            volume = (u32)((f32)(u32)volume * speed);
            if (type == 8) {
                func_10010630(((u16 *)&sound)[1], actor, volume, 500, 2500);
                return;
            }
            goto play;
        }
        break;
    case 0:
play:
        func_10010154(((u16 *)&sound)[1], actor, volume, 500, 2500);
        return;
    case 0x1000:
        func_10010344(((u16 *)&sound)[1], actor, 32000U, 500, 2500);
        return;
    case 0x3800:
        if (func_1001147C(*(u16 *)(actor + 0x8E)) != sound) {
            func_10010154(sound & 0xFFFF, currentActor, volume, 500, 2500);
            return;
        }
        break;
    case 0x3000:
        func_10010630(((u16 *)&sound)[1], actor, 32000, 500, 2500);
        break;
    }
}
