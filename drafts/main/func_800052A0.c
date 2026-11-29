// func_800052A0 (src/main/init_50A0.c): stage 6: full=19 text=0 reloc=19 shape=19; text-identical with a function-local static u64 D_8003BC20 (only a function-scope static stops uopt hoisting &G into an s-register; D3E 2026-11-29); needs the same main .bss carve as func_800050A0 (TU .bss 0x8003B260..0x8003BC28)
typedef struct ThreadState ThreadState;
extern OSMesgQueue D_8003B9D0;
extern OSMesg D_8003B9E8[];
extern ThreadState D_8003B9F0;
void D_100052A0(void *);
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
extern u8 D_8002AC5C;
extern ThreadState D_80031AE0;
extern ThreadState D_80035910;
extern u8 D_80084064;
extern D3EPakDevice D_800BE760[4];
extern OSMesgQueue D_800BE900;
extern u8 D_800BE944[4];
extern u8 D_800BE948[4];
extern OSMesg D_800BE990;
void func_80022E00(ThreadState *);
void func_80022BB0(ThreadState *, s32);
void func_800093CC(void);
u64 func_80024F40(void);
void func_800242B0(void);
void func_80024F10(void);
s32 func_800057E0(OSMesgQueue *, D3EPakDevice *, s32);
s32 func_80005570(D3EPakDevice *);

void func_800052A0(void *arg0) {
    static u64 D_8003BC20;
    OSMesg msg;
    s32 i;

    msg = NULL;
    if (__osShutdown == 0) {
        func_80023440(&D_8003B9D0, &msg, 1);
    }
    D_8002AC5C = 1;
    func_80022E00(&D_80035910);
    func_80022E00(&D_80031AE0);
    func_800093CC();
    D_8003BC20 = func_80024F40();
    func_800242B0();
    D_8002AAE0 = 1;
    func_80022BB0(NULL, 0xB);
    if (D_8002AAE4 != 0) {
        if (D_80084064 == 0) {
            func_80023440(&D_800BE900, &D_800BE990, 1);
        }
        for (i = 0; i < 4; i++) {
            if (D_800BE944[i] != 0) {
                func_800057E0(&D_800BE900, &D_800BE760[i], i);
                func_80005570(&D_800BE760[i]);
                D_800BE948[i] = 0;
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
