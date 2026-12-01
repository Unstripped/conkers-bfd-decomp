// func_1510D0EC (src/game/game_139FC0.c): stage 5: full=76 text=89 reloc=0 shape=6; frame 0x50 + s0 + instruction count match with 6 named locals (compressedSize, romAddress, output, odd, buffer, size-unused) and inline ((u16*)&D_80091D20)[arg0] / D_800B0E58[arg0] / D_800B87A0[arg0] / (cs+15)&~15 expressions (their CSE spills land at the target's 0x34/0x30 temps); 'compressedSize += odd' (r2) gives compressedSize v1 like the target. Remaining: target reloads compressedSize into a0 after func_1510D374 and puts the sum in v0 (a separate size variable), odd v1/romAddress t0 (ours t0/t1), output uncoloured (sw v0,0x44 in the bnez slot; ours a1 then spill), alignedSize temp 0x28 (target has one more cross-block temp between entry and alignedSize; ours 0x2C) and the ring shift that follows. 10-local layout (offset/entry/result/alignedSize named, e0) gives frame 0x60: they are copy-propagated into temps (offset=arg0;offset*=2, <<1, register keyword: no change). Permuter 600s: no useful hint.
void func_10004074(s32);
void func_10004514(s32, s32, s32, s32);
void func_10006240(s32, void *, s32);
u8 *func_1510D374(s32);
u8 *func_10003C6C(s32, s32, s32, s32, s32);
extern u8 D_80091D20;
extern u16 D_800B87A0[];
extern u8 D_800D9F68[];
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_8003809C;
extern u8 D_800DBDBA;

s32 func_1510D0EC(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 compressedSize;
    s32 romAddress;
    s32 output;
    s32 odd;
    s32 buffer;
    s32 size;

    if (arg0 < D_800D9F58) {
        D_800D9F58 = arg0;
    }
    if (D_800D9F5C < arg0) {
        D_800D9F5C = arg0;
    }
    if (arg0 >= 0x1E52 || arg0 < 0) {
        return 0x80000000;
    }
    compressedSize = ((u16 *)&D_80091D20)[arg0];
    if (compressedSize == 0) {
        D_800B0E58[arg0] = 0x80000000;
    } else if (D_800B0E58[arg0] == -1) {
        D_800DBDBA = 5;
        if (arg2 == 0x3F) {
            arg2 = 0x3E;
        }
        romAddress = (s32)func_1510D374(arg0);
        if (romAddress & 1) {
            romAddress--;
            odd = 1;
        } else {
            odd = 0;
        }
        compressedSize += odd;
        if (compressedSize & 1) {
            compressedSize++;
        }
        buffer = (s32)func_10003C6C((compressedSize + 15) & ~15, 1, 2, 1, 2);
        if (buffer == 0) {
            return 0x80000000;
        }
        func_10004514(romAddress, buffer, (compressedSize + 15) & ~15, 1);
        output = (s32)func_10003C6C(D_800B87A0[arg0], 1, 1, 0, 2);
        if (output == 0) {
            func_10004074(buffer);
            return 0x80000000;
        }
        func_10006240(buffer + odd, (void *)output, D_8003809C);
        func_10004074(buffer);
        D_800B0E58[arg0] = output;
        D_800D9F68[arg0] = 0;
    }
    if (arg1 != 0) {
        *arg1 = D_800B87A0[arg0];
    }
    if (D_800BC448[arg0] < arg2) {
        D_800BC448[arg0] = arg2;
    }
    if (arg3 != 0 && D_800D9F68[arg0] < 255) {
        D_800D9F68[arg0]++;
    }
    return D_800B0E58[arg0];
}
