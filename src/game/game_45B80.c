#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_45B80.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150198FC
 * - func_15019F20
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_10001444(void);
void func_1501A39C(void);
void textBankReset(void);
s32 func_1501878C(void);
s32 eepromWriteStep(s32);
extern s8 frameStepAccumulator;
extern u16 D_800D18A0;
extern u16 viewWipeClosingMask;
extern s32 viewWipeSize;
extern s8 pathProgressUpdated;
extern s8 D_8002AC60;
extern s16 D_8002AC64;
extern s32 playerPadTable;

s32 func_1501BBB8(void);

void func_150186D0(void) {
    func_10001444();
    func_1501A39C();
    textBankReset();
    frameStepAccumulator = 1;
    D_800D18A0 = 0;
    viewWipeClosingMask = 0;
    viewWipeSize = 0;
    pathProgressUpdated = 0;
    while (func_1501878C() != 0) {
    }
    D_8002AC60 = 1;
    D_8002AC64 = 0xDAC;
    playerPadTable = func_1501BBB8();
    while (eepromWriteStep(1) != 0) {
    }
}
typedef struct Game45B80Command {
    u32 w0;
    u32 w1;
} Game45B80Command;

s32 func_10023440(u8 *, s16 **, s32);
void func_1517E1AC(void);
void func_151412BC(void);
void func_10004074(s32);
void func_151E51EC(void);
void func_1510B3B0(void);
void func_1510B51C(void);
void func_1501905C(void);
s32 func_15019130(void);
Game45B80Command *func_1501A680(Game45B80Command *);
void func_1515D69C(void);
void func_15167310(void);
void func_15018F80(s16);
s32 func_15019464(Game45B80Command *, s16);
s32 func_1515D6D0(s32, s32);
s32 func_150195A0(Game45B80Command *, s16);
void func_15019414(void);
s32 func_150198FC(Game45B80Command *);
Game45B80Command *func_15019CC8(Game45B80Command *, s32);
s32 func_15019BB8(Game45B80Command *, s32);
s32 func_15019E60(Game45B80Command *);
void *func_151E84B0(void *);
s32 func_15043384(s32);
void func_150347E8(void);
void func_1502E474(void);
void func_15189118(s32);
void func_15084A18(void);
void func_15125628(void);
void func_10004674(void);
void func_1510D404(void);
void func_15114A1C(void);
void func_1517CFC4(void);
void func_1501C880(s32, s32);
void func_1000E2F4(s32);
void func_10011E94(s32);
s32 func_151F2CDC(void);
void func_151F2BE8(void);
void func_151F2C4C(void);
extern u8 renderMesgQueue[];
extern s32 D_800DC9F0;
extern s16 gfxTasksPending;
extern u8 levelChangeState;
extern u8 gfxListReinitPending;
extern s32 gfxListBuffers[];
extern s32 D_800BE9CC;
extern u8 D_800D9AF0;
extern u8 D_800D9B18;
extern u8 gamePaused;
extern u8 pauseRequested;
extern u8 D_800BEAC2;
extern s32 gfxListCursor;
extern s32 maxPlayerIndex;
extern s32 renderPlayerIndex;
extern u8 viewPlayerIndex[];
extern u8 D_800BEBA0;
extern s32 D_800BEB9C;
extern s32 gfxListCommandLimit;
extern u8 D_800C1060[];
extern u8 identityMtx;
extern u8 drawBufferIndex;
extern u8 D_800D9B90[][0x20];
extern u8 levelJustLoaded;

s32 func_1501878C(void) {
    s16 *message;
    s16 i;

    message = NULL;
    func_10023440(renderMesgQueue, &message, 1);
    D_8002AC60 = 0;
    D_8002AC64 = 0x320;
    switch (*message) {
    case 2:
        func_1517E1AC();
        if (D_800DC9F0 != 0) {
            func_151412BC();
        }
        gfxTasksPending--;
        if (levelChangeState != 0 && gfxTasksPending == 0) {
            func_10004074(gfxListBuffers[0]);
            func_10004074(D_800BE9CC);
            gfxListBuffers[0] = 0;
            return 0;
        }
        break;
    case 1:
        if (levelChangeState == 0) {
            func_151E51EC();
            if (levelChangeState == 0) {
                if (gfxListReinitPending != 0) {
                    func_1501A39C();
                    gfxListReinitPending = 0;
                }
                if (D_800D9AF0 != 0) {
                    func_1510B3B0();
                }
                if (D_800D9B18 != 0) {
                    func_1510B51C();
                }
                func_1501905C();
                if (gamePaused != 0 || func_15019130() != 0) {
                    gfxListCursor = (s32)func_1501A680((Game45B80Command *)gfxListCursor);
                    func_1515D69C();
                    func_15167310();
                    for (i = 0; i <= maxPlayerIndex; i++) {
                        renderPlayerIndex = viewPlayerIndex[i];
                        func_15018F80(renderPlayerIndex);
                        gfxListCursor = func_15019464((Game45B80Command *)gfxListCursor, renderPlayerIndex);
                    }
                    if (D_800BEBA0 == 0) {
                        { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xE1000000; command->w1 = D_800BEB9C;
                            command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xDD0007FF; command->w1 = (u32)D_800C1060; }
                        { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xD9C2F9FA; command->w1 = 0; }
                        { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xD9FFFFFF; command->w1 = 0x220005; }
                        { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xDA380003; command->w1 = (u32)&identityMtx; }
                        { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xDC08000A; command->w1 = (u32)D_800D9B90[drawBufferIndex]; }
                        { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xDC08060A; command->w1 = (u32)(D_800D9B90[drawBufferIndex] + 0x10); }
                    }
                    {
                        s32 saved;

                        for (i = 0; i <= maxPlayerIndex; i++) {
                            saved = gfxListCursor;
                            renderPlayerIndex = viewPlayerIndex[i];
                            gfxListCursor = func_1515D6D0(gfxListCursor, renderPlayerIndex);
                            gfxListCursor = func_150195A0((Game45B80Command *)gfxListCursor, renderPlayerIndex);
                            if ((gfxListCommandLimit < (gfxListCursor - gfxListBuffers[drawBufferIndex]) >> 3) ? 1 : 0) {
                                gfxListCursor = saved;
                            }
                        }
                        renderPlayerIndex = 0;
                        func_15019414();
                        gfxListCursor = func_150198FC((Game45B80Command *)gfxListCursor);
                        for (i = 0; i <= maxPlayerIndex; i++) {
                            renderPlayerIndex = viewPlayerIndex[i];
                            gfxListCursor = func_1515D6D0(gfxListCursor, renderPlayerIndex);
                            gfxListCursor = (s32)func_15019CC8((Game45B80Command *)gfxListCursor, renderPlayerIndex);
                            if (gamePaused == 0 && maxPlayerIndex > 0) {
                                gfxListCursor = func_15019BB8((Game45B80Command *)gfxListCursor, renderPlayerIndex);
                            }
                        }
                        gfxListCursor = func_15019E60((Game45B80Command *)gfxListCursor);
                        if (gamePaused == 0 && maxPlayerIndex == 0) {
                            for (i = 0; i <= maxPlayerIndex; i++) {
                                renderPlayerIndex = viewPlayerIndex[i];
                                gfxListCursor = func_15019BB8((Game45B80Command *)gfxListCursor, renderPlayerIndex);
                            }
                        }
                        gfxListCursor = (s32)func_151E84B0((void *)gfxListCursor);
                        gfxListCursor = func_15043384(gfxListCursor);
                    }
                    func_150347E8();
                    func_1502E474();
                    func_15189118(0);
                    func_15084A18();
                    func_15125628();
                    { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xE9000000; command->w1 = 0; }
                    { Game45B80Command *command = (Game45B80Command *)gfxListCursor; gfxListCursor += 8; command->w0 = 0xDF000000; command->w1 = 0; }
                    func_10004674();
                    func_1510D404();
                    func_15114A1C();
                    func_1517CFC4();
                    func_1501C880(0, 1);
                    levelJustLoaded = 0;
                    if (gamePaused != 0) {
                        D_800BEAC2 = 2;
                    } else if (D_800BEAC2 > 0) {
                        D_800BEAC2--;
                    }
                    if (gamePaused != pauseRequested) {
                        gamePaused = pauseRequested;
                        if (gamePaused != 0) {
                            func_1000E2F4(1);
                            func_10011E94(1);
                            if (func_151F2CDC() != 0) {
                                func_151F2BE8();
                            }
                        } else {
                            func_1000E2F4(0);
                            func_10011E94(0);
                            if (func_151F2CDC() != 0) {
                                func_151F2C4C();
                            }
                        }
                    }
                }
            }
        }
        break;
    case 4:
        while (eepromWriteStep(1) != 0) {
        }
        for (;;) {
        }
    }
    return 1;
}

s32 func_150A09D0(s32);
void func_150619A8(void);
void func_1501C870(void);
void func_1502378C(void);
void func_1504A730(void);
void func_15085ABC(s16);
void func_1507C370(void);
void func_1507C8FC(void);
extern s32 frameTicks;
extern u8 D_800C35EA;
extern s16 activePlayerMask;

void func_15018DFC(void) {
    func_150A09D0(frameTicks);
    func_150619A8();
    func_1501C870();
    if (gamePaused == 0) {
        if (D_800C35EA == 1) {
            func_1502378C();
        } else {
            func_1504A730();
        }
        func_15085ABC(activePlayerMask);
    }
    func_1507C370();
    func_1507C8FC();
}
s32 func_151674F8(s32, s32, s16, s32);
union Game1A1E50DisplayCommand;
union Game1A1E50DisplayCommand *func_15174B48();
union Game1A1E50DisplayCommand *func_15174AA4();
void func_1517D7B0(s32 *, s32);
extern u8 multiplayerActive;
extern s32 currentLevel;

s32 func_15018E88(s32 commandCursor, s16 viewIndex) {
    if (multiplayerActive == 0) {
        func_1517D7B0(&commandCursor, 1);
    }
    commandCursor = func_151674F8(commandCursor, 0, viewIndex, 0);
    commandCursor = func_151674F8(commandCursor, 0, viewIndex, 1);
    return (s32)func_15174AA4(commandCursor, currentLevel, viewIndex);
}

s32 func_15018F08(s32 commandCursor, s16 viewIndex) {
    s32 result;

    result = (s32) func_15174B48(commandCursor, currentLevel, viewIndex);
    commandCursor = result; // FAKE: dead copy of result into the parameter, kept so result keeps its register across the calls
    result = func_151674F8(result, 1, viewIndex, 0);
    commandCursor = result; // FAKE: dead copy of result into the parameter, kept so result keeps its register across the calls
    commandCursor = func_151674F8(result, 1, viewIndex, 1);
    func_1517D7B0(&commandCursor, 2);
    return commandCursor;
}
s32 screenFadeIsDone(s32);
void screenFadeUpdate(s32);
/* Both callers load a0 before the jal (func_15018F80: or a0,s0,zero; func_15007B3C:
 * or a0,zero,zero) although the definition in game_487D0.c ignores it. */
void func_1501B640(s32);
extern s32 activityCode;
extern s16 D_800D3674;
extern u8 *cameras;
void func_15018F80(s16 viewIndex) {
    u8 *camera;

    camera = cameras + (viewIndex * 0x9A0);
    activityCode = 0x0A000000;
    if ((screenFadeIsDone(viewIndex) == 0) && (gamePaused == 0)) {
        screenFadeUpdate(viewIndex);
    }
    func_1501B640(viewIndex);
    D_800D3674 = (*(f32 *)(camera + 0x388) < 0.0f) ? -0x3E8 : 0x1388;
    warpUpdate(viewIndex);
    activityCode = 0;
}
void func_15019F20(void);
void rumbleUpdate(void);
void func_1501BB20(void);
void func_1502C380(void);
void func_10011BB8(void);
void func_10012020(void);
void func_150ADACC(s32);
void func_1000D758(f32, f32, s32);
s32 func_1501BBB8(void);
void effectBroadcastAll(s32, u8);
extern void *gfxListBodyStart[];
extern u8 menuState;

void func_1501905C(void) {
    gfxListCursor = (s32)gfxListBodyStart[drawBufferIndex];
    playerPadTable = func_1501BBB8();
    func_15019F20();
    if ((pauseRequested != 0) && (gamePaused == 0)) {
        effectBroadcastAll(0, 0x47);
    }
    rumbleUpdate();
    func_1501BB20();
    func_1502C380();
    func_1000D758(*(f32 *)(cameras + 0x2A4),
                  *(f32 *)(cameras + 0x2A8),
                  *(s32 *)(cameras + 0x2AC));
    func_10011BB8();
    if (menuState == 2) {
        func_150ADACC(0x81280783);
    }
    func_10012020();
}
void func_1510D864(void);
void func_10004250(void);
void func_15034F20(void);
void func_1510B690(void);
void func_15113180(void);
void func_15114188(void);
void func_15044A28(void);
void pathCameraRailsUpdate(void);
void func_15122AE0(void);
void func_1504ADD0(void);
void func_1501C860(void);
void func_1516706C(void);
void func_151671E8(void);
void func_1502BEE4(void);
void func_150A0D8C(void);
void func_15113218(void);
void func_1502C1A4(void);
void func_15113C88(void);
void func_150636F0(void);
void func_15183D28(void);
void func_151670C0(void);
void func_15177A94(void);
void func_151814FC(void);
void screenTintUpdate(void);
void screenPulseUpdate(void);
void func_15036148(void);
void func_1515D6C8(void);
void flagNodesUnload(s32);
void func_1509BBA0(s32);
void cutsceneAdvanceTime(s32);
void collisionSelectSet(s32);
void func_15113E54(s32);
void func_1501EC38(s32);
void func_15020EC4(s32);
void cutsceneEndIfFinished(s32);
void func_1510FC34(s32);
void spriteBuildViewProjection(s32);
void func_15112A80(s32);
void func_1511FC20(s32);
void func_15188B74(s32);
void fogSelectPreset(s32);
void func_150242F8(s32, s32);
void func_151749F8(s32, s32);
extern s8 defaultLightPriority;
extern u8 D_800CC2B0;
typedef struct { s32 value, counter; } Game45B80Counter;
extern Game45B80Counter D_80043B40[];

s32 func_15019130(void) {
    s32 index;
    u8 byteIndex;

    func_1510D864();
    flagNodesUnload(0);
    func_1509BBA0(2);
    defaultLightPriority = 0;
    func_10004250();
    cutsceneAdvanceTime(0);
    func_15034F20();
    func_1510B690();
    collisionSelectSet(0);
    func_15113180();
    if (gamePaused == 0) {
        func_15113E54(1);
    }
    if (gamePaused == 0) {
        func_15114188();
    }
    func_15044A28();
    func_15018DFC();
    func_150242F8(1, 0);
    func_1501EC38(0);
    func_150242F8(0, 0);
    func_15020EC4(0);
    cutsceneEndIfFinished(0);
    if (pathProgressUpdated != 0) {
        pathCameraRailsUpdate();
    }
    func_15122AE0();
    func_1504ADD0();
    collisionSelectSet(0);
    for (index = 0; maxPlayerIndex >= index; index++) {
        func_1510FC34(index);
    }
    func_1510B690();
    for (byteIndex = 0; maxPlayerIndex >= byteIndex; byteIndex++) {
        spriteBuildViewProjection(byteIndex);
    }
    func_15112A80(0);
    func_151749F8(currentLevel, 0);
    func_1501C860();
    func_1511FC20(drawBufferIndex);
    func_15188B74(0);
    if (gamePaused == 0) {
        func_1516706C();
        func_151671E8();
    }
    func_1502BEE4();
    if (multiplayerActive == 0) {
        func_150A0D8C();
    }
    func_15113218();
    func_15188B74(1);
    fogSelectPreset(currentLevel);
    func_1502C1A4();
    func_15113C88();
    if (D_800CC2B0 != 0) {
        func_150636F0();
    }
    if (gamePaused == 0) {
        func_15183D28();
        func_151670C0();
        func_15177A94();
    }
    if (gamePaused == 0) {
        func_151814FC();
    }
    screenTintUpdate();
    screenPulseUpdate();
    func_15036148();
    func_1515D6C8();
    for (index = 0; index < 508; index++) {
        D_80043B40[index].counter++;
    }
    return 1;
}
void func_15167010(void);
void func_1517ABB0(void);
void hudUpdate(void);

void func_15019414(void) {
    if (gamePaused == 0) {
        func_15167010();
    }
    func_1517ABB0();
    if (multiplayerActive == 0) {
        hudUpdate();
    }
}
void func_1510B958(s32);
s32 func_1510B9D0(s32, s16);
s32 func_1510FEA0(s32, s32);
s32 func_1515D6D0(s32, s32);
void *viewScissorEmit(void *, s16, s32, s32, s32, s32);
extern u8 *renderViews;
extern s16 D_80084480;

s32 func_15019464(Game45B80Command *commands, s16 viewIndex) {
    func_1510B958(viewIndex);
    { Game45B80Command *command = commands++; command->w0 = 0xDC080008; command->w1 = (u32)renderViews + (viewIndex * 0x180) + (drawBufferIndex * 0x10) + 0x40; }
    commands = viewScissorEmit(commands, viewIndex, 0, 0, 0, 0);
    if (gamePaused != 0) {
        return (s32)commands;
    }
    if (D_80084480 != 0) {
        return (s32)commands;
    }
    commands = (Game45B80Command *)func_1510FEA0((s32)commands, currentLevel);
    if ((screenFadeIsOpaque(viewIndex) != 0) || (D_800D18A0 & (1 << viewIndex))) {
        return (s32)commands;
    }
    return func_1510B9D0(func_1515D6D0((s32)commands, viewIndex), viewIndex);
}
s32 func_1510B7B4(Game45B80Command *, s32);
Game45B80Command *func_151135C4(Game45B80Command *, s32, s16);
Game45B80Command *func_151D6778(Game45B80Command *);
void *func_15186794(s32, s32);
s32 func_1502BAD0(void *, s32, s16);
Game45B80Command *func_15035FE8(s32, s32);
Game45B80Command *func_15188D00(Game45B80Command *, s32, s16);
extern u8 D_800BE575;

s32 func_150195A0(Game45B80Command *commands, s16 viewIndex) {
    u8 *camera = cameras + (viewIndex * 0x9A0);

    if (gamePaused != 0) {
        return (s32)commands;
    }
    if (D_80084480 != 0) {
        return (s32)commands;
    }
    if ((screenFadeIsOpaque(viewIndex) != 0) || (D_800D18A0 & (1 << viewIndex))) {
        return (s32)commands;
    }
    if (maxPlayerIndex > 0) {
        commands = (Game45B80Command *)func_1515D6D0(func_1510B7B4(commands, viewIndex), viewIndex);
        func_1510B958(viewIndex);
        { Game45B80Command *command = commands++; command->w0 = 0xDC080008; command->w1 = (u32)renderViews + (viewIndex * 0x180) + (drawBufferIndex * 0x10) + 0x40; }
        commands = viewScissorEmit(commands, viewIndex, 0, 0, 0, 0);
    }
    commands = func_151135C4(commands, 1, viewIndex);
    if (D_800BE575 == 2) {
        commands = func_151D6778(commands);
    }
    commands = func_15035FE8(func_1502BAD0(viewScissorEmit(func_15186794(func_151674F8(func_151674F8((s32)commands, 6, viewIndex, 0), 6, viewIndex, 1), viewIndex), viewIndex, 0, 0, 0, 0), 1, viewIndex), viewIndex);
    { Game45B80Command *command = commands++; command->w0 = 0xDA380003; command->w1 = (u32)&identityMtx; }
    if (*(s32 *)(camera + 0x5F0) & 1) {
        commands = (Game45B80Command *)func_15018F08((s32)func_151135C4((Game45B80Command *)func_15018E88((s32)commands, viewIndex), 0, viewIndex), viewIndex);
    } else {
        commands = (Game45B80Command *)func_15018E88((s32)func_151135C4((Game45B80Command *)func_15018F08((s32)commands, viewIndex), 0, viewIndex), viewIndex);
    }
    return func_151674F8(func_151674F8(func_1502BAD0(func_15188D00(func_15188D00(commands, 0, viewIndex), 1, viewIndex), 2, viewIndex), 2, viewIndex, 0), 2, viewIndex, 1);
}

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

Game45B80Command *func_151D5E90(Game45B80Command *, s32, s32, s32);
void func_151D61B0(s32);
Game45B80Command *func_1501A680(Game45B80Command *);
Game45B80Command *func_1517E28C(Game45B80Command *, s32);
Game45B80Command *func_15172F70(Game45B80Command *);
Game45B80Command *func_15181EE0(Game45B80Command *);
Game45B80Command *func_1517F564(Game45B80Command *);
Game45B80Command *hudDraw(Game45B80Command *);
void *func_15096934(void *);
extern s32 framebuffers[];
extern s8 D_80082F90;
extern s32 framebufferWidth;
extern s32 framebufferHeight;
extern s32 depthBuffer;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150198FC CURRENT (1285) */
void func_150198FC(Game45B80Command *arg0) {
    if (D_800BE575 == 1) {
        arg0 = func_151D6778(arg0);
    }
    if (maxPlayerIndex != 0) {
        renderPlayerIndex = maxPlayerIndex + 1;
        { Game45B80Command *command = arg0++; command->w0 = 0xDC080008; command->w1 = (u32)(renderViews + (renderPlayerIndex * 0x180) + 0x40); }
    } else {
        { Game45B80Command *command = arg0++; command->w0 = 0xDC080008; command->w1 = (u32)(renderViews + 0x40); }
    }
    arg0 = viewScissorEmit(arg0, 0xFF, 0, 0, 0, 0);
    if (gamePaused != 0) {
        if (D_80082F90 == 0) {
            { Game45B80Command *command = arg0++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(framebufferWidth - 1, 0, 12); command->w1 = depthBuffer; }
            { Game45B80Command *command = arg0++; command->w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)0 * 4.0f), 12, 12) | _SHIFTL((s32)((f32)0 * 4.0f), 0, 12); command->w1 = _SHIFTL(0, 24, 2) | _SHIFTL((s32)((f32)framebufferWidth * 4.0f), 12, 12) | _SHIFTL((s32)((f32)framebufferHeight * 4.0f), 0, 12); }
            arg0 = func_1501A680(func_151D5E90(arg0, framebuffers[1 - drawBufferIndex], 0, 1));
            D_80082F90 = 1;
        } else if (D_80082F90 < 5) {
            D_80082F90++;
            func_151D61B0(depthBuffer);
        }
        arg0 = func_151D5E90(arg0, depthBuffer, 0, 1);
    } else {
        D_80082F90 = 0;
    }
    if (screenFadeIsOpaque(0) == 0) {
        arg0 = func_15181EE0(func_15172F70(func_1517E28C(arg0, currentLevel)));
    }
    arg0 = func_1517F564(arg0);
    if (gamePaused == 0 && pauseRequested == 0) {
        arg0 = hudDraw(arg0);
    }
    func_15096934((void *)func_151674F8(func_151674F8((s32)arg0, 3, 0, 0), 3, 0, 1));
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150198FC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_45B80/func_150198FC.s")
s32 screenTintDraw(s32, s32);
s32 screenFadeDraw(s32, s32);
s32 func_15180580(s32, s32);
s32 func_1507DB6C(s32, s32);

s32 func_15019BB8(Game45B80Command *commands, s32 viewIndex) {
    { Game45B80Command *command = commands++; command->w0 = 0xDC080008; command->w1 = (u32)renderViews + (viewIndex * 0x180) + (drawBufferIndex * 0x10) + 0x40; }
    commands = viewScissorEmit(commands, viewIndex, 0, 0, 0, 0);
    commands = (Game45B80Command *)screenTintDraw((s32)commands, viewIndex);
    commands = (Game45B80Command *)screenFadeDraw((s32)commands, viewIndex);
    commands = (Game45B80Command *)func_15180580((s32)commands, viewIndex);
    if ((D_800D18A0 & (1 << viewIndex)) || (viewWipeClosingMask & (1 << viewIndex))) {
        commands = (Game45B80Command *)func_1507DB6C((s32)commands, viewIndex);
    }
    commands = (Game45B80Command *)func_151674F8((s32)commands, 4, viewIndex, 0);
    return func_151674F8((s32)commands, 4, viewIndex, 1);
}
extern u8 *viewFixedMatrices[];

typedef struct Game45B80Record {
    u8 pad0[0x40];
    u8 viewports[12][0x10];
    u8 matrices[2][0x40];
} Game45B80Record;

Game45B80Command *func_15019CC8(Game45B80Command *commands, s32 viewIndex) {
    { Game45B80Command *command = commands++; command->w0 = 0xDC080008; command->w1 = (u32)((Game45B80Record *)renderViews)[viewIndex].viewports[drawBufferIndex]; }
    commands = viewScissorEmit(commands, viewIndex, 0, 0, 0, 0);
    { Game45B80Command *command = commands++; command->w0 = 0xDA380003; command->w1 = (u32)&identityMtx; }
    { Game45B80Command *command = commands++; command->w0 = 0xDA380007; command->w1 = (u32)((Game45B80Record *)renderViews)[viewIndex].matrices[drawBufferIndex]; }
    if (currentLevel == 0x1D) {
        commands = (Game45B80Command *)func_1502BAD0(commands, 6, viewIndex);
    }
    commands = (Game45B80Command *)func_151674F8((s32)commands, 5, 0, 0);
    commands = (Game45B80Command *)func_151674F8((s32)commands, 5, 0, 1);
    { Game45B80Command *command = commands++; command->w0 = 0xDA380007; command->w1 = (u32)((Game45B80Record *)renderViews)[viewIndex].matrices[drawBufferIndex]; }
    { Game45B80Command *command = commands++; command->w0 = 0xDA380005; command->w1 = (u32)(viewFixedMatrices[drawBufferIndex] + (viewIndex << 6)); }
    return commands;
}
s32 func_151E8620(s32);
s32 func_15043384(s32);

s32 func_15019E60(Game45B80Command *commands) {
    if (maxPlayerIndex != 0) {
        renderPlayerIndex = maxPlayerIndex + 1;
        { Game45B80Command *command = commands++; command->w0 = 0xDC080008; command->w1 = (u32)(renderViews + (renderPlayerIndex * 0x180) + 0x40); }
    } else {
        { Game45B80Command *command = commands++; command->w0 = 0xDC080008; command->w1 = (u32)(renderViews + 0x40); }
    }
    return func_15043384(func_151E8620((s32)viewScissorEmit(commands, 0xFF, 0, 0, 0, 0)));
}
void frameAnimationsUpdate(void);
extern f32 frameDeltaHistory[10];
extern u32 slowMotionTickAccumulator;
extern u8 frameDeltaHistoryIndex;
extern u8 frameDeltaHistoryCount;
extern u8 frameSteps;
extern f32 frameDelta;
extern f32 frameDeltaInverse;
extern s32 elapsedFrameTicks;
extern s32 D_800BE9B0;
extern f32 averageFrameDelta;
extern f32 averageFrameDeltaInverse;
extern s32 unscaledFrameTicks;
extern u8 slowMotionDivisor;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15019F20 CURRENT (4090) */
void func_15019F20(void) {
    s32 ticks;
    u32 accumulated;
    u32 divisor;
    u32 quotient;
    f32 total;
    s32 i;

    ticks = frameTicks;
    unscaledFrameTicks = ticks;
    divisor = slowMotionDivisor;
    if (divisor != 0) {
        if (divisor == 1) {
            frameTicks = 0;
            frameStepAccumulator = 0;
            ticks = 0;
            frameDelta = 0.0f;
        } else {
            accumulated = slowMotionTickAccumulator + (u32)ticks;
            frameDelta = (f32)ticks / (f32)divisor;
            frameTicks = (s32)frameDelta;
            frameDelta *= 0.5f;
            if (accumulated >= divisor) {
                quotient = accumulated / divisor;
                frameTicks = (s32)quotient;
                ticks = (s32)quotient;
                slowMotionTickAccumulator = accumulated - quotient * accumulated;
            } else {
                slowMotionTickAccumulator = accumulated;
                frameTicks = 0;
                ticks = 0;
            }
        }
    } else {
        frameDelta = (f32)ticks * 0.5f;
    }
    frameStepAccumulator = (u8)frameStepAccumulator & 1;
    frameStepAccumulator = (u8)((u32)(u8)frameStepAccumulator + (u32)ticks);
    frameSteps = (u8)frameStepAccumulator >> 1;
    if (frameDelta != 0.0f) {
        frameDeltaInverse = 1.0f / frameDelta;
    } else {
        frameDelta = 0.0f;
        frameDeltaInverse = 0.0f;
    }
    elapsedFrameTicks = (s32)((u32)elapsedFrameTicks + (u32)ticks);
    D_800BE9B0 = elapsedFrameTicks % 30;
    frameDeltaHistory[frameDeltaHistoryIndex] = frameDelta;
    frameDeltaHistoryIndex++;
    if (frameDeltaHistoryIndex == 10) {
        frameDeltaHistoryIndex = 0;
    }
    if (frameDeltaHistoryCount < 10) {
        frameDeltaHistoryCount++;
        averageFrameDelta = frameDelta;
        averageFrameDeltaInverse = frameDeltaInverse;
    } else {
        total = 0.0f;
        for (i = 0; i < 10; i++) {
            total += frameDeltaHistory[i];
        }
        averageFrameDelta = total * 0.1f;
        if (averageFrameDelta != 0.0f) {
            averageFrameDeltaInverse = 1.0f / averageFrameDelta;
        } else {
            averageFrameDeltaInverse = 0.0f;
        }
    }
    frameAnimationsUpdate();
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15019F20 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_45B80/func_15019F20.s")
