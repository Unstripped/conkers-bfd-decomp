#include "types.h"

/*
 * Reviewed source unit: src/game/game_48FD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_controller_io_group.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1501BBB8
 * - saveRequestUpdate
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

u64 func_10026968(u64, u64);
u64 func_10026868(u64, u64);
s32 func_10024A40(void *, u64, u64, void *, void *);
extern u64 D_8002BD10;
extern u8 D_80084064;
extern u8 schedulerEventQueue[];
extern u8 D_800BE6E0[];
extern f32 D_80096960;
void rumbleRequest(u8, f32, f32);

void func_1501BB20(void) {
    u64 temp_ret;

    if (D_80084064 != 0) {
        temp_ret = func_10026968(25ULL, D_8002BD10);
        temp_ret = func_10026868(temp_ret, 1000000ULL);
        func_10024A40(D_800BE6E0, temp_ret, 0ULL, schedulerEventQueue, (void *)6);
        D_80084064 = 0;
    }
}
/* SDK message queue and per-channel Pak records; see PR/os_message.h and PR/os_pfs.h. */
typedef struct Game48FD0Queue {
    void *receiveThreads;
    void *sendThreads;
    s32 validCount;
    s32 first;
    s32 messageCount;
    void **messages;
} Game48FD0Queue;

/* SDK OSContPad layout: a six-byte record, four controller channels. */
typedef struct Game48FD0Pad {
    u16 button;
    s8 stickX;
    s8 stickY;
    u8 error;
} Game48FD0Pad;

s32 func_10023440(Game48FD0Queue *, void **, s32);
void func_10024C84(Game48FD0Pad *);
void saveRequestUpdate(void);
void inputReplayStep(void);
extern Game48FD0Queue siMesgQueue;
extern void *D_800BE990;
extern u8 playerControllerChannel[4];
extern s8 humanPlayerCount;
extern u16 D_800BE700[4];
extern u16 D_800BE708[4];
extern u16 playerButtonsPressed[4];
extern u16 D_800BE718[4];
extern u16 D_800BE720[4];
extern Game48FD0Pad *D_800BE730[4];
extern u8 connectedControllerMask;
extern Game48FD0Pad D_800BE748[4];
extern Game48FD0Pad D_800BE918[4];
extern u16 D_800BE930[4];
extern s32 currentLevel;
extern u8 menuState;
extern u8 previousMenuState;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1501BBB8 CURRENT (13530) */
s32 func_1501BBB8(void) {
    Game48FD0Pad pads[4];
    Game48FD0Pad *input;
    Game48FD0Pad *output;
    u16 *history;
    u16 *edges;
    s32 channel;
    s32 playerCount;
    s32 mode;
    s32 magnitude;
    s32 sign;
    s8 x;
    s8 y;
    u8 physical;
    u16 buttons;

    input = D_800BE748;
    history = D_800BE718;
    do {
        *history++ = input->button;
        input++;
    } while (input < D_800BE748 + 4);
    func_10023440(&siMesgQueue, &D_800BE990, 1);
    func_10024C84(pads);
    saveRequestUpdate();
    D_80084064 = 1;
    connectedControllerMask = 0;
    for (channel = 0; channel != 4; channel++) {
        if (pads[channel].error != 0) {
            pads[channel].button = 0;
            pads[channel].stickX = 0;
            pads[channel].stickY = 0;
        } else {
            connectedControllerMask |= 1 << channel;
        }
    }
    playerCount = 4;
    if (currentLevel != 0x1D) {
        playerCount = humanPlayerCount;
    }
    for (channel = 0; channel != 4; channel++) {
        physical = playerControllerChannel[channel];
        if (physical < 4 && channel < playerCount) {
            buttons = pads[physical].button;
            D_800BE748[channel].stickX = pads[physical].stickX;
            D_800BE748[channel].stickY = pads[physical].stickY;
            D_800BE748[channel].button = buttons;
            D_800BE748[channel].button |= D_800BE720[physical];
            D_800BE720[physical] = 0;
        } else {
            D_800BE748[channel].button = 0;
            D_800BE748[channel].stickX = 0;
            D_800BE748[channel].stickY = 0;
        }
    }
    input = D_800BE748;
    output = D_800BE918;
    history = D_800BE708;
    edges = D_800BE930;
    do {
        buttons = input->button;
        x = input->stickX;
        *edges++ = ~*history & buttons;
        output->button = buttons;
        *history = buttons;
        magnitude = x < 0 ? -x : x;
        if (magnitude >= 8) {
            sign = x < 0 ? -1 : 1;
            output->stickX = x - sign * 7;
        } else {
            output->stickX = 0;
        }
        y = input->stickY;
        input++;
        magnitude = y < 0 ? -y : y;
        if (magnitude >= 8) {
            sign = y < 0 ? -1 : 1;
            output->stickY = y - sign * 7;
        } else {
            output->stickY = 0;
        }
        output++;
        history++;
    } while (output < D_800BE918 + 4);
    if (menuState == 2 || previousMenuState == 2) {
        mode = 1;
        inputReplayStep();
    } else {
        mode = 0;
    }
    input = D_800BE748;
    history = D_800BE700;
    edges = playerButtonsPressed;
    do {
        buttons = input->button;
        *edges++ = ~*history & buttons;
        *history = buttons;
        if (mode == 0) {
            x = input->stickX;
            magnitude = x < 0 ? -x : x;
            if (magnitude >= 8) {
                sign = x < 0 ? -1 : 1;
                input->stickX = x - sign * 7;
            } else {
                input->stickX = 0;
            }
            y = input->stickY;
            magnitude = y < 0 ? -y : y;
            if (magnitude >= 8) {
                sign = y < 0 ? -1 : 1;
                input->stickY = y - sign * 7;
            } else {
                input->stickY = 0;
            }
        }
        history++;
        input++;
    } while (history != D_800BE700 + 4);
    return (s32) D_800BE730;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1501BBB8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_48FD0/func_1501BBB8.s")

void rumbleRequestLevel(u8 arg0, u8 arg1) {
    f32 offset;
    f32 first;
    f32 second;

    if (arg1 > 8) {
        arg1 = 8;
    }
    if (arg1 == 8) {
        first = 20.0f;
        second = 0.0f;
    } else if (arg1 == 0) {
        first = 0.0f;
        second = 99.0f;
    } else {
        offset = ((f32)arg1 - 1.0f) * D_80096960 * 5.0f;
        first = offset + 2.0f;
        second = 7.0f - offset;
    }
    rumbleRequest(arg0, first, second);
}
extern u8 rumbleRequested[4];
extern u8 rumblePakReady[4];
extern f32 rumbleClock[4];
extern f32 rumbleOnTime[4];
extern f32 rumbleOffTime[4];
extern f32 rumblePeriod[4];

void rumbleRequest(u8 arg0, f32 arg1, f32 arg2) {
    u8 temp_v0;

    temp_v0 = playerControllerChannel[arg0];
    if ((temp_v0 < 4) && (rumblePakReady[temp_v0] != 0)) {
        rumbleRequested[temp_v0] = 1;
        rumbleClock[temp_v0] = 0.0f;
        rumbleOnTime[temp_v0] = arg1;
        rumbleOffTime[temp_v0] = arg2;
        rumblePeriod[temp_v0] = arg1 + arg2;
    }
}

void rumbleStop(u8 arg0) {
    u8 temp_v0 = playerControllerChannel[arg0];

    if ((s32)temp_v0 < 4) {
        rumbleRequested[temp_v0] = 0;
    }
}
typedef struct Game48FD0Pak {
    s32 status;
    void *queue;
    s32 channel;
    u8 id[32];
    u8 label[32];
    s32 version;
    s32 directorySize;
    s32 inodeTable;
    s32 mirrorInodeTable;
    s32 directoryTable;
    s32 inodeStartPage;
    u8 banks;
    u8 activeBank;
} Game48FD0Pak;


s32 func_100057E0(Game48FD0Queue *, Game48FD0Pak *, s32);
s32 func_10005570(Game48FD0Pak *);
s32 func_100056A0(Game48FD0Pak *);
extern Game48FD0Pak rumblePaks[4];
extern u8 D_800BE938;
extern u8 rumbleRequestedPrevious[4];
extern u8 rumbleMotorRunning[4];
extern f32 frameDelta;
extern u8 gamePaused;
extern u8 pauseRequested;
extern u8 D_800BEAC2;
extern u8 D_800BEAC3;
extern u8 D_800E0A00;

void rumbleUpdate(void) {
    s32 channel;
    u8 enabled;

    for (channel = 0; channel < 4; channel++) {
        if (D_800BE938 != 0) {
            if (func_100057E0(&siMesgQueue, &rumblePaks[channel], channel) == 0) {
                if (rumblePakReady[channel] == 0) {
                    rumblePakReady[channel] = 1;
                    rumbleRequested[channel] = 0;
                    rumbleRequestedPrevious[channel] = 0;
                    rumbleMotorRunning[channel] = 0;
                    rumbleClock[channel] = 0.0f;
                    rumbleOnTime[channel] = 1.0f;
                    rumbleOffTime[channel] = 1.0f;
                    rumblePeriod[channel] = 2.0f;
                    func_10005570(&rumblePaks[channel]);
                }
            } else {
                rumblePakReady[channel] = 0;
            }
        }
        if (rumblePakReady[channel] != 0) {
            if (D_800BEAC3 != 0 || D_800E0A00 != 0) {
                func_100057E0(&siMesgQueue, &rumblePaks[channel], channel);
                func_10005570(&rumblePaks[channel]);
                rumbleMotorRunning[channel] = 0;
                rumbleRequested[channel] = 0;
            }
            if (pauseRequested == 0 && gamePaused == 0 && D_800BEAC2 == 0 &&
                D_800BEAC3 == 0 && D_800E0A00 == 0) {
                switch (rumbleRequested[channel]) {
                case 0:
                    if (rumbleRequestedPrevious[channel] == 1) {
                        func_100057E0(&siMesgQueue, &rumblePaks[channel], channel);
                        func_10005570(&rumblePaks[channel]);
                        rumbleMotorRunning[channel] = 0;
                    }
                    break;
                case 1:
                    rumbleClock[channel] += frameDelta;
                    while (rumblePeriod[channel] < rumbleClock[channel]) {
                        rumbleClock[channel] -= rumblePeriod[channel];
                    }
                    enabled = (rumbleOnTime[channel] <= rumbleClock[channel]) ? 0 : 1;
                    if (enabled != 0) {
                        if (rumbleMotorRunning[channel] == 0) {
                            func_100056A0(&rumblePaks[channel]);
                        }
                    } else if (rumbleMotorRunning[channel] == 1) {
                        func_10005570(&rumblePaks[channel]);
                    }
                    rumbleMotorRunning[channel] = enabled;
                    break;
                }
            }
            rumbleRequestedPrevious[channel] = rumbleRequested[channel];
        }
    }
    D_800BE938 = 0;
    D_800BEAC3 = 0;
    D_800E0A00 = 0;
}

void rumbleStop(u8);

void rumbleStopAll(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        rumbleStop(i);
    }
}
void func_10004074(s32);
void gameDataClear(void);
void saveRecordsReset(void);
s32 eepromWriteStep(s32);
void saveGameLoad(s8);
void saveGameWrite(s8);
void saveGameErase(s8);
void saveRecordsRead(void);
void saveRecordsWrite(void);
void saveOptionsRead(void);
void saveOptionsWrite(void);
u8 func_151DD460(void *);
extern s8 saveRequest;
extern u8 D_80084068;
extern s8 saveRequestArg;
extern s32 D_800BE3F0;

#if 0 /* CONKER_DEFERRED_CANDIDATE saveRequestUpdate CURRENT (2320) */
void saveRequestUpdate(void) {
    s32 count;
    s8 action;
    u8 status;

    eepromWriteStep(0);
    action = saveRequest;
    if (action != 0) {
        status = D_80084068;
        if (status != 2) {
            D_80084068 = func_151DD460(&siMesgQueue);
            status = *(volatile u8 *)&D_80084068;
            action = saveRequest;
        }
        if (status != 2) {
            switch (action) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                break;
            }
            count = 19;
            if (count > 0) {
                for (; count > 0; count--) {
                }
            }
            if (action == 1) {
                gameDataClear();
            } else if (action == 4) {
                saveRecordsReset();
            }
            saveRequest = 0;
            return;
        }
        switch (action) {
        case 1:
            saveGameLoad(saveRequestArg);
            break;
        case 2:
            saveGameWrite(saveRequestArg);
            break;
        case 3:
            saveGameErase(saveRequestArg);
            break;
        case 4:
            saveRecordsRead();
            break;
        case 5:
            saveRecordsWrite();
            break;
        case 6:
            saveOptionsRead();
            break;
        case 7:
            saveOptionsWrite();
            break;
        }
        saveRequest = 0;
        if (D_800BE3F0 != 0) {
            func_10004074(D_800BE3F0 - 8);
            D_800BE3F0 = 0;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE saveRequestUpdate */
#pragma GLOBAL_ASM("asm/nonmatchings/game_48FD0/saveRequestUpdate.s")
