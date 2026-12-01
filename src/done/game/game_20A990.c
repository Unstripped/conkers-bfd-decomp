#include "types.h"

/*
 * Reviewed source unit: src/game/game_20A990.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void func_10025750(void);
void func_10025794(void);
/* __osSiRawStartDma: verified SDK address in config/game/us-sdk.ld. */
s32 func_100257C0(s32, void *);
s32 func_10023440(u8 *, s32, s32);
s32 eepromQueryType(u8 *, u16 *);
void eepromPackWriteRequest(u8, const u8 *);
extern u8 D_80042A50;
extern u8 pifCommandBuffer[];

s32 eepromWriteBlock(u8 *arg0, u8 arg1, u8 *arg2) {
    typedef struct { u8 bytes[12]; } Packet12;
    typedef struct { u16 type; u8 status; u8 err; } Status;
    s32 ret;
    u8 *ptr;
    u16 type;
    Packet12 packet;
    Status sdata;

    ptr = pifCommandBuffer;
    func_10025750();
    ret = eepromQueryType(arg0, (u16 *)&sdata);
    if (ret == 0) {
        type = sdata.type & 0xC000;
        switch (type) {
        case 0x8000:
            if (arg1 >= 0x40) {
                ret = -1;
            }
            break;
        case 0xC000:
            if (arg1 >= 0x100) {
                ret = -1;
            }
            break;
        default:
            ret = 8;
        }
    }
    if (ret != 0) {
        func_10025794();
        return ret;
    }
    while (sdata.status & 0x80) {
        eepromQueryType(arg0, (u16 *)&sdata);
    }
    eepromPackWriteRequest(arg1, arg2);
    func_100257C0(1, pifCommandBuffer);
    func_10023440(arg0, 0, 1);
    func_100257C0(0, pifCommandBuffer);
    D_80042A50 = 5;
    func_10023440(arg0, 0, 1);
    ptr += 4;
    packet = *(Packet12 *)ptr;
    ret = (packet.bytes[1] & 0xC0) >> 4;
    func_10025794();
    return ret;
}
extern u8 D_800E0A31[];

void eepromPackWriteRequest(u8 arg0, const u8 *arg1) {
    typedef struct {
        u8 txsize;
        u8 rxsize;
        u8 command;
        u8 address;
        u8 data[8];
    } EepromPacket;
    u8 *dst = pifCommandBuffer;
    EepromPacket packet;
    s32 i;

    *(s32 *)(pifCommandBuffer + 0x3C) = 1;
    packet.txsize = 0xA;
    packet.rxsize = 1;
    packet.command = 5;
    packet.address = (u8)arg0;
    for (i = 0; i < 8; i++) {
        packet.data[i] = *arg1++;
    }
    for (i = 0; i < 4; i++) {
        *dst++ = 0;
    }
    *(EepromPacket *)dst = packet;
    dst += sizeof(EepromPacket);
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
extern u8 *inputReplayEntries;

s32 eepromQueryType(u8 *arg0, u16 *arg1) {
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
    func_10023440(arg0, 0, 1);
    D_80042A50 = 0xFE;
    if (result != 0) {
        return result;
    }
    result = func_100257C0(0, pifCommandBuffer);
    func_10023440(arg0, 0, 1);
    if (result != 0) {
        return result;
    }
    ptr = pifCommandBuffer;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    request = *(Game20A990Request *)ptr;
    ((u8 *)arg1)[3] = (request.rxsize & 0xC0) >> 4;
    *arg1 = (request.typel << 8) | request.typeh;
    ((u8 *)arg1)[2] = request.status;
    return ((u8 *)arg1)[3];
}
extern u8 D_800BE748[];
extern s32 frameTicks;
extern s32 inputReplayIndex;
extern s8 D_800E0BD2;

void inputReplayStep(void) {
    typedef struct { s8 x; s8 y; u16 time; u16 buttons; } Entry;
    typedef struct { u16 buttons; s8 x; s8 y; } Input;
    Input *input = (Input *)D_800BE748;
    Entry *e;
    s32 idx;
    s32 next;
    s32 time;
    u16 held;
    held = input->buttons & 0x1000;
    idx = inputReplayIndex;
    e = (Entry *)inputReplayEntries + idx;
    input->x = e->x;
    input->y = e->y;
    input->buttons = e->buttons | held;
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
