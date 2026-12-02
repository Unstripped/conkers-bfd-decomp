#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33990.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - saveGameLoad
 * - saveGameWrite
 * - saveGameErase
 * - saveOptionsRead
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* The TU's .bss, 0x800BE2F0..0x800BE42F, in address order; config/game/us-rodata.ld places it:
 * docs/evidence/data-layout/game_33990_bss.md. */
u8 D_800BE2F0[0x68];
u8 saveBuffer[0x80];
u8 D_800BE3D8[4];
s16 D_800BE3DC;
s8 D_800BE3DE;
s8 savedGameLevel;
u8 savedWarpEntry;
u32 D_800BE3E4;
s32 D_800BE3E8;
s8 saveRequestArg;
u8 *D_800BE3F0;
u8 saveSlots[0x30];

extern void func_15017790(void);
extern u64 cutsceneViewedBits[];
extern s32 D_800C3A64;
extern s32 D_800C3A68[];
extern s8 D_800D2E45;

void gameDataClear(void) {
    s32 index;

    func_15017790();
    index = 0;
    do {
        cutsceneViewedBits[index++] = 0;
    } while (index < 69);
    savedGameLevel = 0x18;
    D_800BE3E8 = 0;
    D_800D2E45 = 1;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_33990/saveGameLoad.s")
void func_10024F10(void);
s32 eepromWriteBlock(u8 *, u8, u8 *);
extern u8 prenmiReceived;
extern u8 siMesgQueue[];
typedef struct Game33990Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 padD;
    s8 bank;
    u8 padF;
} Game33990Record;
extern u8 *gameFlags;
extern u8 dialogueSeenFlags[];
extern u8 D_800BE35A;
s32 func_1502B5C8(u32 *, s32, ...);
s32 func_150859AC(s16, s16);
s32 eepromWriteStart(u8 *, u8, u8 *, s32);

void saveGameWrite(s32 bank) {
    u64 flag;
    Game33990Record *record;
    u8 *p;
    volatile s32 result; // FAKE: keeps the unused eepromWriteStart result store at 0x4C(sp) (Q1643)
    s32 index;
    s32 slot;
    s32 i;
    s32 j;
    u8 *out;
    u8 bits;
    u8 bit;
    u16 sum;

    record = &((Game33990Record *)saveSlots)[bank];
    index = (record->index + 1) & 0x7FFFFFFF;
    j = -1;
    for (i = 0; i < 3; i++) {
        if (((Game33990Record *)saveSlots)[i].index >= 0) {
            j &= ~(1 << ((Game33990Record *)saveSlots)[i].bank);
        }
    }
    slot = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & j) {
            slot = i;
        }
    }
    record->bank = slot;
    record->index = index;
    if (prenmiReceived == 0) {
        for (i = 0; i < 8; i++) saveBuffer[i] = 0xFE;
        func_10024F10();
        eepromWriteBlock(siMesgQueue, (slot << 4) + 0x13, saveBuffer);
    }
    if (D_800BE3F0 == NULL) {
        D_800BE3F0 = (u8 *)func_1502B5C8(NULL, 1, 7) + 8;
    }
    out = (u8 *)(u32)&D_800BE35A; // FAKE: integer cast keeps the pointer IV init at base+5 (addiu s4,v0,5; Q1644)
    *out++ = bank;
    *out++ = (index >> 24) & 0xFF;
    *out++ = (index >> 16) & 0xFF;
    *out++ = (index >> 8) & 0xFF;
    *out++ = index & 0xFF;
    for (i = 0; i < 0x1B; i++) {
        *out++ = gameFlags[i];
    }
    for (i = 0; i < 9; i++) {
        *out++ = dialogueSeenFlags[i];
    }
    *out++ = savedGameLevel;
    *out++ = savedWarpEntry;
    D_800BE3E4 = func_150859AC(0, 6);
    *out++ = (D_800BE3E4 >> 8) & 0xFF;
    *out++ = D_800BE3E4 & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 24) & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 16) & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 8) & 0xFF;
    *out++ = D_800BE3E8 & 0xFF;
    p = out;
    for (i = 0; i < 0x45; i++) *p++ = 0;
    bits = 0;
    bit = 0x80;
    for (i = 0; i < 0x45; i++) {
        flag = (u64)1 << (D_800BE3F0[i] - 1);
        for (j = 0; j < D_800BE3F0[i]; j++) {
            if (cutsceneViewedBits[i] & flag) {
                bits |= bit;
            }
            if (bit == 1) {
                *out++ = bits;
                bits = 0;
                bit = 0x80;
            } else {
                bit >>= 1;
            }
            flag >>= 1;
        }
    }
    sum = 0xCC;
    for (i = 2; i < 0x80; i++) sum += saveBuffer[i] << (i & 3);
    *(u16 *)saveBuffer = sum;
    func_10024F10();
    if (prenmiReceived == 0) {
        result = eepromWriteStart(siMesgQueue, (slot << 4) + 4, saveBuffer, 0x80);
    }
}

#if 0 /* CONKER_DEFERRED_CANDIDATE saveGameErase CURRENT (993) */
void saveGameErase(s32 arg0) {
    s32 i;
    s32 index;
    s32 next_index;
    s32 unused;
    u8 *flags;
    u8 *entry;
    u32 buffer;

    buffer = (u32)&saveBuffer;
    index = 0;
clear_loop:
    entry = (u8 *)(buffer + index);
    index++;
    *entry = 0xFF;
    if (index < 8) {
        goto clear_loop;
    }
    func_10024F10();
    flags = D_800BE3D8;
    index = 0;
    if (prenmiReceived == 0) {
        do {
            i = (index * 0x10) + 4;
            if (arg0 == *(s8 *)flags) {
                next_index = i + 1;
                unused = eepromWriteBlock(siMesgQueue, i & 0xFF, (u8 *)buffer);
                eepromWriteBlock(siMesgQueue, next_index & 0xFF, (u8 *)buffer);
            }
            index++;
            flags++;
        } while (index != 4);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE saveGameErase */
#pragma GLOBAL_ASM("asm/nonmatchings/game_33990/saveGameErase.s")
typedef struct Game33990Slot {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
} Game33990Slot;
extern Game33990Slot *D_80082BBC;
void saveRecordsReset(void) {
    s32 i;

    for (i = 0; i < 0x68; i++) {
        D_800BE2F0[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        D_80082BBC[i].f1 = 3;
        D_80082BBC[i].f3 = 2;
        D_80082BBC[i].f4 = 1;
        D_80082BBC[i].f2 = 10;
        switch (i) {
        case 0:
            D_80082BBC[i].f5 = 3;
            break;
        case 1:
        case 2:
            D_80082BBC[i].f5 = 5;
            break;
        case 7:
            D_80082BBC[i].f5 = 0x14;
            break;
        case 5:
            D_80082BBC[i].f5 = 0x14;
            D_80082BBC[i].f2 = 0;
            break;
        case 8:
        case 9:
            D_80082BBC[i].f5 = 3;
            break;
        }
        D_80082BBC[i].f9 = 0;
    }
}
void saveRecordsReset(void);
void func_151DD3A0(u8 *, s32, s16 *, s32);

void saveRecordsRead(void) {
    s32 i;
    u16 sum;

    func_151DD3A0(siMesgQueue, 0x44, (s16 *)D_800BE2F0, 0x70);
    sum = 0xCC;
    i = 2;
    do {
        sum += D_800BE2F0[i] << (i & 3);
        i++;
    } while (i < 0x68);
    if (*(u16 *)D_800BE2F0 != sum) {
        saveRecordsReset();
    }
}

void saveRecordsWrite(void) {
    s32 i;
    volatile s32 result; // FAKE: keeps the unused eepromWriteStart result store at 0x18(sp)
    u16 sum;

    sum = 0xCC;
    i = 2;
    do {
        sum += D_800BE2F0[i] << (i & 3);
        i++;
    } while (i < 0x68);
    *(u16 *)D_800BE2F0 = sum;
    if (prenmiReceived == 0) {
        result = eepromWriteStart(siMesgQueue, 0x44, D_800BE2F0, 0x70);
    }
}
extern s8 modeOptions[];
extern s8 D_800E0BFC;
extern s8 optionsLoaded;
void func_151DD9E4(void);
void func_151E7EF8(void);

void saveOptionsRead(void) {
    s32 i;
    u16 sum;
    s8 saved;

    func_151DD3A0(siMesgQueue, 0, (s16 *)saveBuffer, 0x20);
    sum = 0xCC;
    for (i = 2; i < 0x1E; i++) sum += saveBuffer[i] << (i & 3);
    saved = modeOptions[0x10];
    if (sum != *(u16 *)saveBuffer) {
        for (i = 0; i < 0x1C; i++) modeOptions[i] = -1;
    } else {
        for (i = 0; i < 0x1C; i++) modeOptions[i] = saveBuffer[i + 2];
    }
    modeOptions[0x10] = saved;
    func_151DD9E4();
    func_151E7EF8();
    optionsLoaded = 1;
}

void saveOptionsWrite(void) {
    s32 i;
    volatile s32 result; // FAKE: keeps the unused eepromWriteStart result store at 0x18(sp)
    u16 sum;

    for (i = 0; i < 0x1C; i++) saveBuffer[i + 2] = modeOptions[i];
    sum = 0xCC;
    for (i = 2; i < 0x1E; i++) sum += saveBuffer[i] << (i & 3);
    *(u16 *)saveBuffer = sum;
    if (prenmiReceived == 0) {
        result = eepromWriteStart(siMesgQueue, 0, saveBuffer, 0x20);
    }
}
void func_15007644(void) {

}
extern s8 saveRequest;

void saveRequestLoadOptions(void) {
    saveRequest = 6;
    saveRequestArg = 0;
}
void saveRequestSaveOptions(void) {
    saveRequest = 7;
    saveRequestArg = 0;
}
void saveRequestLoadRecords(void) {
    saveRequest = 4;
    saveRequestArg = 0;
}
void saveRequestSaveRecords(void) {
    saveRequest = 5;
    saveRequestArg = 0;
}
void gameDataClear(void);
extern u8 multiplayerActive;

void saveRequestLoadGame(s32 slot) {
    if (slot < 0) {
        gameDataClear();
    }
    if ((slot >= 0) && (slot < 4) && (multiplayerActive == 0)) {
        saveRequest = 1;
        saveRequestArg = slot;
    }
}
void saveRequestSaveGame(s32 slot) {
    if ((slot >= 0) && (slot < 3) && (multiplayerActive == 0)) {
        saveRequest = 2;
        saveRequestArg = slot;
    }
}
void saveRequestEraseGame(s32 slot) {
    if ((slot >= 0) && (slot < 3)) {
        saveRequest = 3;
        saveRequestArg = slot;
    }
}
extern s8 D_80082BC0;

void func_15007778(void) {
    Game33990Record *records;
    s32 i;

    records = (Game33990Record *)saveSlots;
    records[0].index = -1;
    records[1].index = -1;
    records[2].index = -1;
    records[0].bank = -1;
    records[1].bank = -1;
    records[2].bank = -1;
    D_800BE3DC = -1;
    D_800BE3DE = 0;
    D_80082BC0 = 1;
    for (i = 0; i < 0x1B; i++) {
        gameFlags[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        dialogueSeenFlags[i] = 0;
    }
    for (i = 0; i < 4; i++) ((s8 *)D_800BE3D8)[i] = -1; // LAYOUT: one-line for gives the unrolled li order t9,t0,t1,t2 (Q1842)
}
