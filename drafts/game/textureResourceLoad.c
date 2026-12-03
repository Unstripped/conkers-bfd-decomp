// textureResourceLoad (src/game/game_139FC0.c): stage 6: full=7 text=5 reloc=2 shape=7 (D8BS lever pass, base 9b59b897; parked NON_MATCHING in .scratch/D8BS/game_139FC0.c). Frame 0x50, s0, 193 insns and every named home match; reloc=2 is only scratchBuffer vs D_8003809C (same address). Diagnosis (uopt_trace -l5/-l6 + uoptreg2 compute_save/spilltemps): (1) output is split into ranges 69 (BB24 def -> BB27 call arg) and 121 (BB28-29); range 69 has adjsave 0.5 = (store 1 in BB24 + load 1 in BB27 - needregsave 1 in BB27) / 2 units, so it is coloured a1 (move a1,v0) where the target leaves it in its home (sw v0,0x44 in the bnez slot, lw a1,0x44); only a def that does not count as a register store (address-taken output: p = &output; *p, permuter 600 s found nothing else; deadsweep 10, worse) gives adjsave <= 0. (2) spilltemps gives one temploc per coloured expression in bit order, reusing a slot only when regions do not overlap: the target has a 4th mutually-overlapping coloured expression below the aligned-size bit (59) that ours lacks (unused slot 0x2C, aligned size at 0x28 vs ours 0x2C). Tried (D8BS): assignment-in-if, if/else on output, void*/u8* output, !output, store-before-free, output[1] array, nosize inline arg, volatile/address-taken output; none below 7.
void func_10004074(s32);
void func_10004514(s32, s32, s32, s32);
void func_10006240(s32, void *, s32);
u8 *func_1510D374(s32);
u8 *func_10003C6C(s32, s32, s32, s32, s32);
extern u8 textureResourceStoredSizes;
extern u8 D_800D9F68[];
extern s32 textureResourceAddresses[];
extern s8 textureResourceStates[];
extern s32 textureResourceFirstUsed, textureResourceLastUsed, scratchBuffer;
extern u8 D_800DBDBA;

extern u16 textureResourceDecompressedSizes[];

s32 textureResourceLoad(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 size;
    s32 romAddress;
    s32 output;
    s32 odd;
    s32 buffer;
    s32 readSize;

    if (arg0 < textureResourceFirstUsed) {
        textureResourceFirstUsed = arg0;
    }
    if (textureResourceLastUsed < arg0) {
        textureResourceLastUsed = arg0;
    }
    if (arg0 >= 0x1E52 || arg0 < 0) {
        return 0x80000000;
    }
    size = ((u16 *)&textureResourceStoredSizes)[arg0];
    readSize = size;
    if (size == 0) {
        textureResourceAddresses[arg0] = 0x80000000;
    } else if (textureResourceAddresses[arg0] == -1) {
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
        readSize += odd;
        if (readSize & 1) {
            readSize++;
        }
        buffer = (s32)func_10003C6C((readSize + 15) & ~15, 1, 2, 1, 2);
        if (buffer == 0) {
            return 0x80000000;
        }
        func_10004514(romAddress, buffer, (readSize + 15) & ~15, 1);
        size = textureResourceDecompressedSizes[arg0];
        output = (s32)func_10003C6C(size, 1, 1, 0, 2);
        if (output == 0) {
            func_10004074(buffer);
            return 0x80000000;
        }
        func_10006240(buffer + odd, (void *)output, scratchBuffer);
        func_10004074(buffer);
        textureResourceAddresses[arg0] = output;
        D_800D9F68[arg0] = 0;
    }
    if (arg1 != 0) {
        size = textureResourceDecompressedSizes[arg0];
        *arg1 = size;
    }
    if (textureResourceStates[arg0] < arg2) {
        textureResourceStates[arg0] = arg2;
    }
    if (arg3 != 0 && D_800D9F68[arg0] < 255) {
        D_800D9F68[arg0]++;
    }
    return textureResourceAddresses[arg0];
}
