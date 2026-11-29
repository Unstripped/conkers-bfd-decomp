#include "types.h"
#include "libultra_os.h"

typedef struct ThreadState ThreadState;

typedef struct D3ESchedulerClient {
    struct D3ESchedulerClient *next;
    OSMesgQueue *queue;
    u32 flags;
} D3ESchedulerClient;

extern D3ESchedulerClient *D_8003B234;
extern OSMesgQueue *D_8003B230;
void func_800037F0(ThreadState *, s32, void (*)(void *), void *, void *, s32);
void func_80022A60(ThreadState *);

#pragma GLOBAL_ASM("asm/nonmatchings/main/init_50A0/func_800050A0.s")

void func_800051C8(D3ESchedulerClient *client, OSMesgQueue *queue) {
    client->queue = queue;
    client->next = D_8003B234;
    D_8003B234 = client;
}

extern u8 D_8003B240[];

void func_800051E8(void) {
    func_80023580(D_8003B230, D_8003B240, 0);
}

extern OSMesgQueue D_8003B9D0;
extern OSMesg D_8003B9E8[];
extern ThreadState D_8003B9F0;
void D_100052A0(void *);

void func_80005218(void) {
    func_80023790(&D_8003B9D0, D_8003B9E8, 2);
    func_800237C0(0xE, &D_8003B9D0, (OSMesg)5);
    func_800037F0(&D_8003B9F0, 0x15, D_100052A0, NULL, &D_8003B9D0, 0xFA);
    func_80022A60(&D_8003B9F0);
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


#pragma GLOBAL_ASM("asm/nonmatchings/main/init_50A0/func_800052A0.s")

