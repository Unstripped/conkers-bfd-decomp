// func_151EB06C (src/game/game_215960.c): stage 6: full=107 text=105 reloc=2 shape=5; frame 0x98, s0-only, stack slots and branch shape identical. Remaining: D_800900B8 load web coloured v1 (target ring t2) shifting later ring temps by one; D_80090060=D_891 store vs lui a0 scheduling swap; one move s0,v0. Needs: struct tag on Game1ED90CObject typedef; D_80090058/5C via (*(struct Game1ED90CObject **)&G) lvalue view; block-scoped locals (id in then-arm, draw-block locals); if/else for start and for value-=lim vs 1000000
typedef struct G21B06CSelect {
    u8 pad0[8];
    u8 mode;
    u8 selection;
} G21B06CSelect;

extern u8 *D_800D2E4C;
extern s8 D_8008FDA8;
extern u8 D_800BEAC0;
extern u8 D_800BEAC1;
extern s8 D_8008FEF0;
extern s8 D_800900B8;
extern s16 D_8008FDCC;
extern s32 D_8009005C;
extern s32 D_80090060;
extern s32 D_800BE9F0;
extern u8 D_800C35EA;
extern s16 D_800C3C9E;
extern s32 *D_800891BC[];
extern G21B06CSelect *D_800B0DF0;
extern f32 *D_800BE628;
extern u8 D_80090028[];
extern u8 D_800E0C38[];
extern s16 D_800E0C30;
extern f32 D_800ABADC;
extern f32 D_800ABAE0;
extern f32 D_800ABAE4;
extern u8 D_1647[], D_1648[], D_1653[], D_1654[];
extern u8 D_7D3[], D_7D4[], D_7FC[], D_7F1[], D_7F2[], D_82F[], D_830[], D_80E[], D_891[], D_7F6[];
s8 func_151E564C(void);
Game215960Command *func_151E89A0(Game215960Command *, s32, s32);
s32 func_151EA15C(s32, s32, s16, s32);
Game215960Command *func_150900F0(Game215960Command *, s32);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
void func_151EF954(void *, f32, f32, f32, f32, f32, f32, f32);
struct Game1ED90CObject;
struct Game1ED90CObject *func_151ED90C(s32, s32, s32, f32);
Gfx *func_151EDBDC(Gfx *, struct Game1ED90CObject *, f32, f32, f32);
s32 func_1509BE40(s32, s32, s32);
void *func_1509B570(s32);
void func_1510D694(s32);
void func_151EDB58(void *);

Game215960Command *func_151EB06C(Game215960Command *arg0) {
    s32 flag;
    s32 value;
    s32 offset;
    s32 hasValue;
    s32 i;
    s32 start;

    flag = ((D_800D2E4C[0x19] & 4) != 0) || (D_8008FDA8 < 0);
    if ((D_800BE616 != 0) && (D_800BEAC0 == 0) && (D_800BEAC1 == 0)) {
        if ((func_151E564C() == 0) || (D_8008FDD4->rules == 1)) {
            arg0 = func_151E89A0(arg0, 0, 0xFF);
        }
    } else {
        D_800E0C78 = 0;
    }
    if ((D_800BEAC0 == 0) || (D_8008FEF0 != 0)) {
        if ((*(struct Game1ED90CObject **)&D_80090058) != 0) {
            func_151EDB58((*(struct Game1ED90CObject **)&D_80090058));
            func_151EDB58((*(struct Game1ED90CObject **)&D_8009005C));
            (*(struct Game1ED90CObject **)&D_80090058) = 0;
        }
        D_8008FDCC = 0;
        D_800900B8 = 0;
        return arg0;
    }
    if ((D_800B0DF0->mode == 4) && (D_800900B8 == 0)) {
        if (D_800BE9F0 == 0x13) {
            s32 id = D_800891BC[D_800B0DF0->selection][2];
            for (i = 0; i != 0x48; i++) {
                if ((id != (s32)D_1647) && (id != (s32)D_1648) && (id != (s32)(D_1648 + 1)) && (id != (s32)D_1653) && (id != (s32)D_1654) && (id != (s32)(D_1654 + 1))) {
                    func_1510D694(id);
                }
                id++;
            }
            start = 0x4E;
        } else {
            start = 0;
        }
        for (i = start; i < 0x168; i++) {
            func_1510D694(D_800891BC[D_800B0DF0->selection][2] + i);
        }
    }
    if (D_800900B8 < 5) {
        D_800900B8 += 1;
        return arg0;
    }
    {
    void *actor;
    s32 scale;
    s32 remaining;
    s32 lim;
    s32 count;
    s32 pow;
    D_8008FDCC += 0x20;
    if (D_8008FDCC >= 0x100) {
        D_8008FDCC = 0xFF;
    }
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_8008FDCC, 0, 8); }
    D_80090060 = (s32)D_891;
    func_1510D0EC((s32)D_7D3, &remaining, 3, 0);
    func_1510D0EC((s32)D_7D4, &remaining, 3, 0);
    func_1510D0EC((s32)D_7FC, &remaining, 3, 0);
    func_1510D0EC((s32)(D_7FC + 1), &remaining, 3, 0);
    func_1510D0EC((s32)D_7F1, &remaining, 3, 0);
    func_1510D0EC((s32)D_7F2, &remaining, 3, 0);
    func_1510D0EC((s32)D_82F, &remaining, 3, 0);
    func_1510D0EC((s32)D_830, &remaining, 3, 0);
    if (D_800BE616 != 0) {
        func_1510D0EC((s32)D_80E, &remaining, 3, 0);
        func_1510D0EC((s32)(D_80E + 1), &remaining, 3, 0);
    }
    if (D_800BE616 == 0) {
        value = func_150859AC(0, 6);
        if (value == 0x7D00) {
            value = 1000000;
        }
        if ((func_1509BE40(0, 0x5082, 0x1A) != 0) && (func_1509BE40(0, 0x5083, 0x1A) == 0)) {
            actor = func_1509B570(0x83);
            if (actor != NULL) {
                scale = *(s32 *)((u8 *)actor + 0x64);
                if (scale == 0) {
                    value = 0;
                } else if (scale < 3) {
                    value = value * scale / 3;
                }
            } else {
                value = 0;
            }
        }
        if (D_800C35EA == 1) {
            lim = D_800C3C9E;
            if (lim != -1) {
                if (lim == 0) {
                    value = 0;
                } else {
                    if (lim == 0x7D00) {
                        value = 1000000;
                    } else {
                        value -= lim;
                    }
                }
            }
        }
        if (value > 0) {
            hasValue = 1;
        } else {
            hasValue = 0;
        }
        arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x3C, 3, 1, 1.0f, 0);
        if ((*(struct Game1ED90CObject **)&D_80090058) == 0) {
            (*(struct Game1ED90CObject **)&D_80090058) = func_151ED90C(0xA4, 0x17, 0, 1.0f);
            (*(struct Game1ED90CObject **)&D_8009005C) = func_151ED90C(0xA2, 8, 0, 1.0f);
        }
        { Game215960Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x220404; }
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = 0xFFFFFFFF; }
        arg0 = func_150900F0(arg0, 1);
        func_151EF954(D_800E0C38, -(D_800BE628[1] * 0.5f), D_800BE628[1] * 0.5f, -(D_800BE628[2] * 0.5f), D_800BE628[2] * 0.5f, 1.0f, D_800ABADC, 1.0f);
        D_800E0C30 = D_8008FDCC;
        if (((*(struct Game1ED90CObject **)&D_80090058) != 0) && (hasValue != 0)) {
            pow = 10;
            offset = -0x10;
            while (pow < value) {
                pow *= 10;
                offset -= 0x10;
            }
            arg0 = (Game215960Command *)func_151EDBDC((Gfx *)arg0, (*(struct Game1ED90CObject **)&D_80090058), (f32)offset + -10.0f, -83.0f, D_800ABAE0);
        }
        if (((*(struct Game1ED90CObject **)&D_8009005C) != 0) && (flag != 0)) {
            arg0 = (Game215960Command *)func_151EDBDC((Gfx *)arg0, (*(struct Game1ED90CObject **)&D_8009005C), 70.0f, 80.0f, D_800ABAE4);
        }
        { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
        { Game215960Command *command = arg0++; command->w0 = 0xEF002C3F; command->w1 = 0x504244; }
        if (flag != 0) {
            count = func_150859AC(0, 3);
            if (count != 0) {
                count -= 1;
            }
            if (count >= 100) {
                count = 99;
            }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_8008FDCC, 0, 8); }
            arg0 = func_151EADFC(arg0, 0xEC, 0x1E, count);
        }
        if (hasValue != 0) {
            { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_8008FDCC, 0, 8); }
            D_80090060 = (s32)D_7F6;
            arg0 = func_151ED430(arg0, &D_80090060, offset + 0xA5, 0xAA, 1, 1, 1.0f, 0);
            arg0 = func_151EADFC(arg0, offset + 0xAD, 0x9B, value);
        }
    } else {
        arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x12, 3, 1, 1.0f, 0);
        arg0 = (Game215960Command *)func_151EA15C((s32)arg0, 0x85, D_8008FDCC, 1);
    }
    }
    return arg0;
}
