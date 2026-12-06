#include "types.h"
#include "libultra_os.h"

typedef OSThread ThreadState;

typedef struct D3ESchedulerClient {
    struct D3ESchedulerClient *next;
    OSMesgQueue *queue;
    u32 flags;
} D3ESchedulerClient;

/* Stack of D_8003B6A0; its top is gfxTaskMessages. */
u64 D_8003B260[0x80];
OSMesg gfxTaskMessages[4];
OSMesg audioTaskMessages[4];
OSMesg schedulerEventMessages[8];
ThreadState D_8003B6A0;
/* Stack of preNmiThread; its top is preNmiQueue. */
u64 D_8003B850[0x30];
OSMesgQueue preNmiQueue;
OSMesg preNmiMessages[2];
ThreadState preNmiThread;
u8 D_8003BBA0[0x80];

extern D3ESchedulerClient *schedulerClients;
extern OSMesgQueue *retraceMessageQueue;
extern u8 retracesSinceFrameStart;
extern u8 D_8003B239;
extern u8 D_8003B23A;
extern OSMesgQueue gfxTaskQueue;
extern OSMesgQueue audioTaskQueue;
extern OSMesgQueue schedulerEventQueue;
void D_100049E0(void *);
void func_800037F0(ThreadState *, s32, void (*)(void *), void *, void *, s32);
void func_80022A60(ThreadState *);
void func_800039C0(void);
void func_80024EA0(OSMesgQueue *, OSMesg, s32);

void func_800050A0(OSMesgQueue *messageQueue) {
    D_8003B260[0] = 0xFEFEFEFE;
    schedulerClients = NULL;
    retraceMessageQueue = messageQueue;
    retracesSinceFrameStart = 0xFF;
    D_8003B239 = 0;
    D_8003B23A = 0;
    func_80023790(&gfxTaskQueue, gfxTaskMessages, 3);
    func_80023790(&audioTaskQueue, audioTaskMessages, 1);
    func_80023790(&schedulerEventQueue, schedulerEventMessages, 8);
    func_800039C0();
    func_80024EA0(&schedulerEventQueue, NULL, 1);
    func_800237C0(9, &schedulerEventQueue, (OSMesg)1);
    func_800237C0(4, &schedulerEventQueue, (OSMesg)2);
    func_800037F0(&D_8003B6A0, 0x14, D_100049E0, NULL, &gfxTaskMessages, 0xD);
    func_80022A60(&D_8003B6A0);
}

void func_800051C8(D3ESchedulerClient *client, OSMesgQueue *queue) {
    client->queue = queue;
    client->next = schedulerClients;
    schedulerClients = client;
}

extern u8 retraceMessage[];

void func_800051E8(void) {
    func_80023580(retraceMessageQueue, retraceMessage, 0);
}

void D_100052A0(void *);

void func_80005218(void) {
    func_80023790(&preNmiQueue, preNmiMessages, 2);
    func_800237C0(0xE, &preNmiQueue, (OSMesg)5);
    func_800037F0(&preNmiThread, 0x15, D_100052A0, NULL, &preNmiQueue, 0xFA);
    func_80022A60(&preNmiThread);
}

void func_80005298(void) {
}

typedef struct D3EPakDevice {
    s32 status;
    OSMesgQueue *queue;
    s32 channel;
    u8 pad0C[0x59];
    u8 activeBank;
} D3EPakDevice;

extern s32 __osShutdown;
extern u8 D_8002AAE0;
extern u8 D_8002AAE4;
extern u8 prenmiReceived;
extern ThreadState gameThread;
extern ThreadState D_80035910;
extern u8 D_80084064;
extern D3EPakDevice rumblePaks[4];
extern OSMesgQueue siMesgQueue;
extern u8 rumblePakReady[4];
extern u8 rumbleMotorRunning[4];
extern OSMesg D_800BE990;
void func_80022E00(ThreadState *);
void func_80022BB0(ThreadState *, s32);
void audioDriverStop(void);
u64 func_80024F40(void);
void func_800242B0(void);
void func_80024F10(void);
s32 func_800057E0(OSMesgQueue *, D3EPakDevice *, s32);
s32 func_80005570(D3EPakDevice *);

void func_800052A0(void *unused) {
    static u64 D_8003BC20;
    OSMesg msg;
    s32 i;

    msg = NULL;
    if (__osShutdown == 0) {
        func_80023440(&preNmiQueue, &msg, 1);
    }
    prenmiReceived = 1;
    func_80022E00(&D_80035910);
    func_80022E00(&gameThread);
    audioDriverStop();
    D_8003BC20 = func_80024F40();
    func_800242B0();
    D_8002AAE0 = 1;
    func_80022BB0(NULL, 0xB);
    if (D_8002AAE4 != 0) {
        if (D_80084064 == 0) {
            func_80023440(&siMesgQueue, &D_800BE990, 1);
        }
        for (i = 0; i < 4; i++) {
            if (rumblePakReady[i] != 0) {
                func_800057E0(&siMesgQueue, &rumblePaks[i], i);
                func_80005570(&rumblePaks[i]);
                rumbleMotorRunning[i] = 0;
            }
        }
    }
    while (func_80024F40() < D_8003BC20 + 0x22ADD7) {
    }
    while (func_80024F40() < D_8003BC20 + 0x7270E0) {
    }
    func_80024F10();
    while (1) {
    }
}
