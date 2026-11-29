// func_800050A0 (src/main/init_50A0.c): stage 6: full=3 text=0 reloc=3 shape=3; text-identical with a function-local static u64 D_8003B260 (D3E 2026-11-29); needs a main .bss carve: the object then owns .bss and the TU's statics (0x8003B260 stack 0x400, D_8003B9D0 queue, D_8003B9F0 thread, D_8003BC20 u64 ...) must sit at their addresses; extern u64 gives two lui at (Q0308)
typedef struct ThreadState ThreadState;

typedef struct D3ESchedulerClient {
    struct D3ESchedulerClient *next;
    OSMesgQueue *queue;
    u32 flags;
} D3ESchedulerClient;

extern D3ESchedulerClient *D_8003B234;
extern OSMesgQueue *D_8003B230;
extern u8 D_8003B238;
extern u8 D_8003B239;
extern u8 D_8003B23A;
extern OSMesgQueue D_8003B1E8;
extern OSMesgQueue D_8003B200;
extern OSMesgQueue D_8003B218;
extern OSMesg D_8003B660[];
extern OSMesg D_8003B670[];
extern OSMesg D_8003B680[];
extern ThreadState D_8003B6A0;
void D_100049E0(void *);
void func_800037F0(ThreadState *, s32, void (*)(void *), void *, void *, s32);
void func_80022A60(ThreadState *);
void func_800039C0(void);
void func_80024EA0(OSMesgQueue *, OSMesg, s32);

void func_800050A0(OSMesgQueue *arg0) {
    static u64 D_8003B260;

    D_8003B260 = 0xFEFEFEFE;
    D_8003B234 = NULL;
    D_8003B230 = arg0;
    D_8003B238 = 0xFF;
    D_8003B239 = 0;
    D_8003B23A = 0;
    func_80023790(&D_8003B1E8, D_8003B660, 3);
    func_80023790(&D_8003B200, D_8003B670, 1);
    func_80023790(&D_8003B218, D_8003B680, 8);
    func_800039C0();
    func_80024EA0(&D_8003B218, NULL, 1);
    func_800237C0(9, &D_8003B218, (OSMesg)1);
    func_800237C0(4, &D_8003B218, (OSMesg)2);
    func_800037F0(&D_8003B6A0, 0x14, D_100049E0, NULL, &D_8003B660, 0xD);
    func_80022A60(&D_8003B6A0);
}
