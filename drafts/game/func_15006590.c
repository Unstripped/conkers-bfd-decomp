// func_15006590 (src/game/game_33990.c): stage 2: full=161 text=146 reloc=12 shape=90 (deadsweep); frame 0xB0 and instruction count right, blocks follow the target; buf = D_800BE358 local stops checksum strength reduction (as target), key == 0x34 test duplicated in both branches. Open: &D_800D2E4C is CSEd into s8 for the whole function (target: direct lw at entry, s7 per branch); locals layout (target flag 0xA8, savedBank 0x7F, savedIndex 0x78, backup 0x5C, key spill 0x48); savedIndex/D_800BE3E8 as accumulator statements and a down-counting popcount loop look closer in the asm but scored worse in isolation; record field store order. Struct copy for the backup gives lwl/lwr (not the target byte loop).
typedef struct Game33990Record {
    u32 time;
    s32 score;
    s32 index;
    s8 status;
    u8 padD;
    s8 bank;
    u8 padF;
} Game33990Record;
extern u8 D_800BE3F8[];
extern u8 *D_800BE3F0;
extern u8 *D_800D2E4C;
extern u8 D_800D2E60[];
extern u8 D_800BE35A;
extern u8 D_800BE3E0;
extern u32 D_800BE3E4;
s32 func_1502B5C8(u32 *, s32, ...);
s32 func_150859AC(s16, s16);
s32 func_151DCEF0(u8 *, u8, u8 *, s32);
extern s8 D_800BE3DF;
extern s32 D_800BE3E8;
extern s32 D_800C3A60;
extern u8 D_800BE358[];
extern u8 D_800BE3D8[];
extern u8 D_800BE900[];
void func_10023D20(void *, s32);
void func_10022D10(void *, s32);
void func_151DD3A0(u8 *, s32, s16 *, s32);
void func_150064E0(void);
void func_15085710(s32, s32, s32);
extern s16 D_800BE3DC;
extern s8 D_800BE3DE;
extern s8 D_80082BC0;
extern u8 D_800D2E68;

void func_15006590(s32 bank) {
    u64 flag;
    u8 savedBank;
    s32 savedIndex;
    u8 backup[0x1B];
    s32 key;
    Game33990Record *record;
    u8 *src;
    u8 *dst;
    u8 *p;
    u8 *buf;
    s32 i;
    s32 j;
    s32 count;
    u8 value;
    u8 bits;
    u8 bit;
    u16 sum;

    src = D_800D2E4C;
    for (dst = backup; dst < backup + 0x1B; dst++) {
        *dst = *src++;
    }
    if (D_800BE3F0 == NULL) {
        D_800BE3F0 = (u8 *)func_1502B5C8(NULL, 1, 7) + 8;
    }
    buf = D_800BE358;
    func_10023D20(buf, 0x80);
    func_10022D10(buf, 0x80);
    key = (bank << 4) + 4;
    func_151DD3A0(D_800BE900, key & 0xFF, (s16 *)buf, 0x80);
    sum = 0xCC;
    i = 2;
    do {
        sum += buf[i] << (i & 3);
        i++;
    } while (i < 0x80);
    i = 0;
    if (sum != *(u16 *)buf) {
        func_150064E0();
        if (D_800BE3DC >= 0 && (u8)D_80082BC0 != 0) {
            for (i = 0; i < 0x1B; i++) {
                D_800D2E4C[i] = backup[i];
            }
        }
        if (key == 0x34) {
            D_80082BC0 = 0;
        }
    } else {
        p = &D_800BE35A;
        savedBank = *p++;
        savedIndex = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
        p += 4;
        for (i = 0; i < 0x1B; i++) {
            D_800D2E4C[i] = *p++;
        }
        for (i = 0; i < 9; i++) {
            D_800D2E60[i] = *p++;
        }
        D_800BE3DF = *p++;
        D_800BE3E0 = *p++;
        D_800BE3E4 = *p++ << 8;
        D_800BE3E4 |= *p++;
        func_15085710(0, 9, D_800BE3E4);
        D_800BE3E8 = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
        p += 4;
        bits = *p++;
        bit = 0x80;
        for (i = 0; i < 0x45; i++) {
            ((u64 *)&D_800C3A60)[i] = 0;
            flag = (u64)1 << (D_800BE3F0[i] - 1);
            for (j = 0; j < D_800BE3F0[i]; j++) {
                if (bits & bit) {
                    ((u64 *)&D_800C3A60)[i] |= flag;
                }
                if (bit == 1) {
                    bits = *p++;
                    bit = 0x80;
                } else {
                    bit >>= 1;
                }
                flag >>= 1;
            }
        }
        if ((u8)D_80082BC0 != 0 && savedBank < 3) {
            D_800BE3D8[bank] = savedBank;
            record = &((Game33990Record *)D_800BE3F8)[savedBank];
            if (record->index < savedIndex) {
                count = 0;
                for (i = 0; i < 0x1B; i++) {
                    value = D_800D2E4C[i];
                    for (j = 0; j < 8; j++) {
                        if (value & 1) {
                            count++;
                        }
                        value >>= 1;
                    }
                }
                record->time = D_800BE3E8;
                record->padD = count;
                record->status = D_800BE3DF;
                record->index = savedIndex;
                record->bank = bank;
                record->score = D_800BE3E4;
                if ((u8)count >= D_800BE3DC) {
                    D_800BE3DC = (u8)count;
                    if (D_800D2E68 & 0x20) {
                        D_800BE3DE = 1;
                    }
                } else {
                    for (i = 0; i < 0x1B; i++) {
                        D_800D2E4C[i] = backup[i];
                    }
                }
            } else {
                for (i = 0; i < 0x1B; i++) {
                    D_800D2E4C[i] = backup[i];
                }
            }
        }
        if (key == 0x34) {
            D_80082BC0 = 0;
        }
    }
}
