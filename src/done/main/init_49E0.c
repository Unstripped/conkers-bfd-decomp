#include "types.h"
#include "libultra_os.h"

/*
 * Reviewed source unit: src/main/init_49E0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    void *framebuffer;
    u8 pad14[4];
    u8 task[0x40];
    OSMesgQueue *completionQueue;
    void *completionMessage;
} SchedulerTask;

extern SchedulerTask *currentGfxTask;
extern u8 prenmiReceived;
void func_8515FDA0(s32);
void func_80024830(void *);

void func_80005020(void);
extern u8 gfxSchedulerState;
extern u8 retracesSinceFrameStart;

typedef struct SchedulerClient {
    struct SchedulerClient *next;
    OSMesgQueue *queue;
    u32 flags;
} SchedulerClient;

void func_80004DB0(void);
void func_80004FE0(void);
void func_80003330(u8 *);
void func_8000349C(u8 *);
u32 func_80024A30(void);
s32 func_80024A40(void *, u64, u64, OSMesgQueue *, void *);
u32 func_80024B20(u8 *);
void func_80024BA0(void);
void func_80024BC0(void *);
extern SchedulerTask *currentAudioTask;
extern s8 audioStartPending;
extern s8 D_8003A580;
extern u8 audioTaskRunning;
extern u8 gfxTaskRunning;
extern u8 gfxRdpDone;
extern u8 audioStartTimer;
extern u16 D_8003A5C8;
extern OSMesgQueue audioTaskQueue;
extern OSMesgQueue schedulerEventQueue;
extern SchedulerClient *schedulerClients;
extern u8 D_8003B23A;
extern u8 retraceMessage[];
extern u8 siMesgQueue[];

void func_800049E0(void *arg0) {
    void *message;
    SchedulerClient *client;
    u64 delay;

    audioTaskRunning = 0;
    gfxSchedulerState = 0;
    gfxRdpDone = 1;
    gfxTaskRunning = 0;
    *(s16 *)retraceMessage = 1;
    message = 0;
    arg0 = 0; // FAKE: thread argument reused as a scratch flag; a separate local grows the frame 0x68 to 0x70 (Q0233)
    D_8003A5C8 = 4;
    while (1) {
        func_80023440(&schedulerEventQueue, &message, 1);
        switch ((s32)message) {
        case 0:
            client = schedulerClients;
            while (client != 0) {
                if ((client->flags & 1) == 0) {
                    func_80023580(client->queue, retraceMessage, 0);
                }
                client = client->next;
            }
            if ((retracesSinceFrameStart != 0xFF) && (retracesSinceFrameStart < 0xFF)) {
                retracesSinceFrameStart++;
            }
            if (D_8003B23A != 0) {
                D_8003B23A--;
            }
            arg0 = (void *)(u32)audioTaskRunning; // FAKE: audioTaskRunning read into the reused thread argument (Q0233)
            if ((arg0 == 0) && (audioStartPending == 0)) {
                if (func_80023440(&audioTaskQueue, (OSMesg *)&currentAudioTask, 0) == 0) {
                    delay = 200000;
                    if ((gfxSchedulerState != 0) || ((func_80024A30() & 0x80000000U) == 0)) {
                        delay = 20000;
                    }
                    func_80024A40(&audioStartTimer, delay, 0, &schedulerEventQueue, (void *)3);
                    audioStartPending = 1;
                }
            }
            if (audioTaskRunning == 0) {
                func_80004DB0();
            }
            arg0 = 0; // FAKE: resets the reused thread argument (Q0233)
            break;
        case 2:
            if (gfxSchedulerState == 3) {
                if (func_80024B20(currentGfxTask->task) == 1) {
                    func_80003330(currentAudioTask->task);
                    func_8000349C(currentAudioTask->task);
                    audioTaskRunning = 1;
                    gfxSchedulerState = 4;
                } else {
                    gfxSchedulerState = 1;
                    func_80003330(currentAudioTask->task);
                    func_8000349C(currentAudioTask->task);
                    audioTaskRunning = 1;
                    gfxTaskRunning = 0;
                }
            } else if (audioTaskRunning != 0) {
                func_80023580(currentAudioTask->completionQueue, currentAudioTask->completionMessage, 1);
                audioTaskRunning = 0;
                if (gfxSchedulerState == 4) {
                    func_80003330(currentGfxTask->task);
                    func_8000349C(currentGfxTask->task);
                    D_8003A580 = 1;
                    gfxSchedulerState = 1;
                }
            } else {
                gfxTaskRunning = 0;
                if (gfxRdpDone == 1) {
                    func_80004FE0();
                }
            }
            break;
        case 1:
            gfxRdpDone = 1;
            if (gfxTaskRunning == 0) {
                func_80004FE0();
            }
            break;
        case 3:
            audioStartPending = (s32)arg0; // FAKE: stores the reused thread argument, always 0 here (target sb zero at 0x328)
            if (gfxTaskRunning != 0) {
                func_80024BA0();
                gfxSchedulerState = 3;
            } else {
                func_80003330(currentAudioTask->task);
                func_8000349C(currentAudioTask->task);
                audioTaskRunning = 1;
            }
            break;
        case 6:
            if (prenmiReceived == 0) {
                func_80024BC0(siMesgQueue);
            }
            break;
        }
    }
}
void func_80004F00(void);
void func_80004FE0(void);
void *func_80024E20(void);
void *func_80024E60(void);
extern OSMesgQueue gfxTaskQueue;
extern u8 D_8003B239;
extern u8 D_8003B23A;

void func_80004DB0(void) {
    if (gfxSchedulerState == 0) {
        if (func_80023440(&gfxTaskQueue, (OSMesg *)&currentGfxTask, 0) == 0) {
            if ((func_80024E20() != currentGfxTask->framebuffer) &&
                (func_80024E60() != currentGfxTask->framebuffer) &&
                ((D_8003B23A == 0) || (retracesSinceFrameStart >= D_8003B239))) {
                if ((retracesSinceFrameStart != 0xFF) &&
                    ((retracesSinceFrameStart >= D_8003B239) || (D_8003B23A == 0))) {
                    D_8003B239 = retracesSinceFrameStart;
                }
                func_80004F00();
                return;
            }
            gfxSchedulerState = 2;
        }
    } else if (gfxSchedulerState == 2) {
        if ((D_8003B23A == 0) || (retracesSinceFrameStart >= D_8003B239)) {
            func_80004F00();
        }
    } else if (gfxSchedulerState == 6) {
        func_80004FE0();
    }
}
void func_80003330(u8 *);
void func_8000349C(u8 *);
extern SchedulerTask *D_8002AC58;
extern s8 D_8003A580;
extern OSMesgQueue *retraceMessageQueue;
extern s32 frameTicks;
extern u8 cutsceneState;

void func_80004F00(void) {
    if (prenmiReceived == 0) {
        func_80003330(currentGfxTask->task);
        func_8000349C(currentGfxTask->task);
        D_8003A580 = 0;
        D_8002AC58 = currentGfxTask;
        gfxTaskRunning = 1;
        gfxRdpDone = 0;
        if ((retracesSinceFrameStart == 0xFF) || ((retracesSinceFrameStart >= 0xB) && ((retracesSinceFrameStart >= 0x15) || (cutsceneState != 1)))) {
            retracesSinceFrameStart = 2;
        }
        frameTicks = retracesSinceFrameStart;
        retracesSinceFrameStart = 0;
        gfxSchedulerState = 1;
        func_80023580(retraceMessageQueue, retraceMessage, 0);
    }
}
void func_80004FE0(void) {
    if ((s32)retracesSinceFrameStart <= 0) {
        gfxSchedulerState = 6;
        return;
    }
    func_80005020();
}
void func_80005020(void) {
    void *framebuffer;

    gfxSchedulerState = 0;
    framebuffer = currentGfxTask->framebuffer;
    if ((currentGfxTask->flags & 0x40) && (prenmiReceived == 0)) {
        func_8515FDA0((s32)framebuffer);
        func_80024830(framebuffer);
    }
    func_80023580(currentGfxTask->completionQueue, currentGfxTask->completionMessage, 1);
}
