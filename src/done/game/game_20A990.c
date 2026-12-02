#include "types.h"
#include "PR/os_cont.h"
#include "PR/os_eeprom.h"

/*
 * Reviewed source unit: src/game/game_20A990.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void func_10025750(void);
void func_10025794(void);
/* __osSiRawStartDma: verified SDK address in config/game/us-sdk.ld. */
s32 func_100257C0(s32, void *);
s32 func_10023440(u8 *, s32, s32);
s32 eepromQueryType(u8 *, OSContStatus *);
void eepromPackWriteRequest(u8, const u8 *);
extern u8 D_80042A50;
extern u8 pifCommandBuffer[];

/* Byte layout of the SDK __OSContEepromFormat. */
typedef struct Game20A990EepromPacket {
    u8 txsize;
    u8 rxsize;
    u8 command;
    u8 address;
    u8 data[EEPROM_BLOCK_SIZE];
} Game20A990EepromPacket;

s32 eepromWriteBlock(u8 *queue, u8 address, u8 *buffer) {
    s32 ret;
    u8 *ptr;
    u16 type;
    Game20A990EepromPacket packet;
    OSContStatus sdata;

    ptr = pifCommandBuffer;
    func_10025750();
    ret = eepromQueryType(queue, &sdata);
    if (ret == 0) {
        type = sdata.type & (CONT_EEPROM | CONT_EEP16K);
        switch (type) {
        case CONT_EEPROM:
            if (address >= EEPROM_MAXBLOCKS) {
                ret = -1;
            }
            break;
        case CONT_EEPROM | CONT_EEP16K:
            if (address >= EEP16K_MAXBLOCKS) {
                ret = -1;
            }
            break;
        default:
            ret = CONT_NO_RESPONSE_ERROR;
        }
    }
    if (ret != 0) {
        func_10025794();
        return ret;
    }
    while (sdata.status & CONT_EEPROM_BUSY) {
        eepromQueryType(queue, &sdata);
    }
    eepromPackWriteRequest(address, buffer);
    func_100257C0(1, pifCommandBuffer);
    func_10023440(queue, 0, 1);
    func_100257C0(0, pifCommandBuffer);
    D_80042A50 = 5;
    func_10023440(queue, 0, 1);
    ptr += 4;
    packet = *(Game20A990EepromPacket *)ptr;
    ret = (packet.rxsize & 0xC0) >> 4;
    func_10025794();
    return ret;
}

void eepromPackWriteRequest(u8 address, const u8 *buffer) {
    u8 *dst = pifCommandBuffer;
    Game20A990EepromPacket packet;
    s32 i;

    *(u32 *)(pifCommandBuffer + 0x3C) = 1;
    packet.txsize = 0xA;
    packet.rxsize = 1;
    packet.command = 5;
    packet.address = address;
    for (i = 0; i < EEPROM_BLOCK_SIZE; i++) {
        packet.data[i] = *buffer++;
    }
    for (i = 0; i < 4; i++) {
        *dst++ = 0;
    }
    *(Game20A990EepromPacket *)dst = packet;
    dst += sizeof(Game20A990EepromPacket);
    *dst = 0xFE;
}
/* Byte layout of the SDK __OSContRequesFormat. */
typedef struct Game20A990Request {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
    u8 dummy1;
} Game20A990Request;

s32 eepromQueryType(u8 *queue, OSContStatus *status) {
    s32 result;
    s32 i;
    u8 *ptr;
    Game20A990Request request;

    for (i = 0; i < 16; i++) {
        ((u32 *)pifCommandBuffer)[i] = 0;
    }
    *(u32 *)(pifCommandBuffer + 0x3C) = 1;
    ptr = pifCommandBuffer;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    request.dummy = 0xFF;
    request.txsize = 1;
    request.rxsize = 3;
    request.cmd = 0;
    request.typeh = 0xFF;
    request.typel = 0xFF;
    request.status = 0xFF;
    request.dummy1 = 0xFF;
    *(Game20A990Request *)ptr = request;
    ptr += sizeof(request);
    *ptr = 0xFE;
    result = func_100257C0(1, pifCommandBuffer);
    func_10023440(queue, 0, 1);
    D_80042A50 = 0xFE;
    if (result != 0) {
        return result;
    }
    result = func_100257C0(0, pifCommandBuffer);
    func_10023440(queue, 0, 1);
    if (result != 0) {
        return result;
    }
    ptr = pifCommandBuffer;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    request = *(Game20A990Request *)ptr;
    status->errno = (request.rxsize & 0xC0) >> 4;
    status->type = (request.typel << 8) | request.typeh;
    status->status = request.status;
    return status->errno;
}
extern OSContPad D_800BE748[];
extern u8 *inputReplayEntries;
extern s32 frameTicks;
extern s32 inputReplayIndex;
extern s8 D_800E0BD2;

void inputReplayStep(void) {
    typedef struct { s8 x; s8 y; u16 time; u16 buttons; } Entry;
    OSContPad *input = D_800BE748;
    Entry *e;
    s32 idx;
    s32 next;
    s32 time;
    u16 held;

    held = input->button & START_BUTTON;
    idx = inputReplayIndex;
    e = (Entry *)inputReplayEntries + idx;
    input->stick_x = e->x;
    input->stick_y = e->y;
    input->button = e->buttons | held;
    D_800E0BD2 = 0;
    if (idx < 0x1F3) {
        next = e[1].time;
        if (frameTicks < next) {
            D_800E0BD2 = next - frameTicks;
        }
    }
    time = e->time;
    frameTicks = time;
    inputReplayIndex = idx + 1;
    if (inputReplayIndex >= 0x1F3) {
        inputReplayIndex = 0x1F3;
    }
}
