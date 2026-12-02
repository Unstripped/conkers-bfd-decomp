// func_1501BBB8 (src/game/game_48FD0.c): stage 3 (D8C note stands; not attempted by D8M this pass, base 3e32e17f): frame 0x68 vs 0x60. Frame rule to apply (from func_80003C6C/func_150D3FD4 this pass): frame = uopt def Mmt len (named words + one spilltemp slot per overlapping coloured expression item) + save/arg area; compare 'as1probe ucode' def Mmt len of cfe (--cfe) and uopt output to split named words from slots before moving locals. | stage 3: full=283 text=232 reloc=8 shape=110; text size now equal (3088): pad-error checks written as 4 unrolled copies? no - separate loop counters let uopt unroll both the error loop (fully, Q2092 bare if) and the channel loop (x2) (Q1224/Q1554 shared counter stops unroll); loops 3/4 as index loops; frame 0x68 vs 0x60 (pads at 0x44 vs 0x38): uopt keeps ~4 hidden words below the named locals, so the original has one word fewer below and one more above pads (replay must sit at -12)
s32 func_1501BBB8(void) {
    Game48FD0Pad *pad;
    s32 replay;
    u16 *prev;
    Game48FD0Pad pads[4];
    s32 i;
    s32 player;
    s32 count;
    u8 channel;
    u16 buttons;
    s32 x;

    pad = D_800BE748;
    prev = D_800BE718;
    do {
        *prev++ = pad->button;
        pad++;
    } while (pad < D_800BE748 + 4);
    func_10023440(&siMesgQueue, &D_800BE990, 1);
    func_10024C84(pads);
    saveRequestUpdate();
    D_80084064 = 1;
    connectedControllerMask = 0;
    for (i = 0; i < 4; i++) {
        if (pads[i].error) {
            pads[i].button = 0;
            pads[i].stickX = 0;
            pads[i].stickY = 0;
        } else {
            connectedControllerMask |= 1 << i;
        }
    }
    count = 4;
    if (currentLevel != 0x1D) {
        count = humanPlayerCount;
    }
    for (player = 0; player < 4; player++) {
        channel = playerControllerChannel[player];
        if (channel < 4 && player < count) {
            D_800BE748[player].stickX = pads[channel].stickX;
            D_800BE748[player].stickY = pads[channel].stickY;
            D_800BE748[player].button = pads[channel].button;
            D_800BE748[player].button |= D_800BE720[channel];
            D_800BE720[channel] = 0;
        } else {
            D_800BE748[player].button = 0;
            D_800BE748[player].stickX = 0;
            D_800BE748[player].stickY = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        buttons = D_800BE748[i].button;
        x = D_800BE748[i].stickX;
        D_800BE930[i] = ~D_800BE708[i] & buttons;
        D_800BE918[i].button = buttons;
        D_800BE708[i] = buttons;
        if ((x < 0 ? -x : x) >= 8) {
            D_800BE918[i].stickX = x - (x < 0 ? -1 : 1) * 7;
        } else {
            D_800BE918[i].stickX = 0;
        }
        x = D_800BE748[i].stickY;
        if ((x < 0 ? -x : x) >= 8) {
            D_800BE918[i].stickY = x - (x < 0 ? -1 : 1) * 7;
        } else {
            D_800BE918[i].stickY = 0;
        }
    }
    if (menuState == 2 || previousMenuState == 2) {
        replay = 1;
        inputReplayStep();
    } else {
        replay = 0;
    }
    for (i = 0; i != 4; i++) {
        buttons = D_800BE748[i].button;
        playerButtonsPressed[i] = ~D_800BE700[i] & buttons;
        D_800BE700[i] = buttons;
        if (replay == 0) {
            x = D_800BE748[i].stickX;
            if ((x < 0 ? -x : x) >= 8) {
                D_800BE748[i].stickX = x - (x < 0 ? -1 : 1) * 7;
            } else {
                D_800BE748[i].stickX = 0;
            }
            x = D_800BE748[i].stickY;
            if ((x < 0 ? -x : x) >= 8) {
                D_800BE748[i].stickY = x - (x < 0 ? -1 : 1) * 7;
            } else {
                D_800BE748[i].stickY = 0;
            }
        }
    }
    return (s32)D_800BE730;
}
