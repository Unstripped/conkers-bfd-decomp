// func_1506C460 (src/game/game_981E0.c): stage 5: full=135 text=125 reloc=10 shape=27 (D3R, from 151 on the current file): func_15083568 now declared 's32 (s32, s32, f32, s32)' to agree with the file's later prototype (call passes 1.0f); arg9&0x20 arm 'other = currentActor->f222; actor->f80 = other; actor->f126 = other;' (one load like the target, drops the 'if (angle) {}' FAKE: 151 -> 143); 'dy = ...' before 'dz = ...' (143 -> 135). Left: angle trunc/mfc1 goes straight into t0 (target mfc1 t8, addiu t0,t8,-0x4000; ring 2 behind; (s16)/(s16)(s32) casts 145, (u16) 176); func_1505DADC arg3 sra tN/andi a2 vs target sra a2/andi t7/move a2 (u8 or K&R protos, count/i temp: 151-190, no gain); li 5/li 5/li 0x1C0 hoists above if(arg9&0x20) and 255 CSE into a0; loop end 'actors+20300' vs target label (reloc only).
typedef struct G98C460Actor {
    s32 kind;
    u8 pad4[0x1];
    u8 mode;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    f32 vy;
    f32 vz;
    f32 f28;
    u8 pad2C[0xF];
    u8 f3B;
    f32 speed;
    f32 heading;
    u8 pad44[0x22];
    u8 f66;
    u8 pad67[0xF];
    u16 f76;
    u8 pad78[0x2];
    u16 f7A;
    u8 pad7C[0x3];
    u8 f7F;
    u8 f80;
    u8 f81;
    u8 f82;
    u8 f83;
    u8 pad84[0x34];
    f32 fB8;
    u8 padBC[0x14];
    u8 fD0;
    u8 padD1[0xB];
    f32 fDC;
    f32 fE0;
    s16 fE4;
    s16 fE6;
    u8 padE8[0x4];
    f32 fEC;
    f32 fF0;
    u8 padF4[0x4];
    s32 fF8;
    u8 padFC[0x7];
    u8 f103;
    u8 pad104[0x10];
    f32 f114;
    u8 pad118[0xA];
    u8 f122;
    u8 pad123[0x1];
    u8 f124;
    u8 f125;
    u8 f126;
    u8 pad127[0xF];
    u8 f136;
    u8 pad137[0x15];
    f32 f14C;
    f32 f150;
    u8 pad154[0xC];
    s16 f160;
    u8 pad162[0x68];
    u8 f1CA;
    u8 pad1CB[0x9];
    void *f1D4;
    u8 pad1D8[0x4A];
    u8 f222;
    u8 pad223[0xF];
    u8 f232;
    u8 pad233[0x45];
    s16 f278;
    u8 pad27A[0x8];
    s16 f282;
    u8 f284;
    u8 pad285[0x7B];
    s32 slots[5];
    void *f314;
    u8 pad318[0x4];
    void *f31C;
    u8 pad320[0xC];
} G98C460Actor;

typedef struct G98C460Offset {
    s16 x, y, z;
    s16 node;
} G98C460Offset;

extern G98C460Offset D_80099AD8[];
extern u8 D_80099AC4[];
extern f32 D_80099C90, D_80099C94, D_800CC2E4, D_800CC2E8, D_800CC2EC;
extern u8 D_800BE616;
extern u8 D_800C3E90;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
u8 *func_1505ED34(void);
void func_151EFEB8(void *, s32);
void *func_1515D480(s32);
void *func_1515D440(void);
u8 *func_15158BD0(void *, u8, s32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_1505A630(f32, f32, s32);
u8 func_1505DADC(void *, s16 *, s32, s32, s32);
f32 func_150484A0(f32, f32);
void func_15060F28(u8 *, s32);
void func_10010154(s32, u8 *, s32, s32, s32);
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_1506AC8C(void *, s32, s32);
s32 func_15083568(s32, s32, f32, s32);

u8 *func_1506C460(f32 arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, s32 arg5, f32 arg6, f32 arg7, f32 *arg8, s32 arg9, s32 arg10) {
    G98C460Actor *actor;
    s16 heading;
    s16 angle;
    s32 slot;
    s32 anim;
    s32 count;
    s32 i;
    void *base;
    f32 x, y, z;
    f32 matrix[4][4];
    u8 other;
    G98C460Actor *target;
    f32 pad1; // FAKE: unreferenced frame word (target slot count)
    f32 ty;
    f32 dist;
    f32 tx, ty2, tz;
    f32 pad3, pad4;
    f32 dx, dy, dz;
    f32 ox, oz, oy;
    G98C460Actor *rec;
    f32 pad5;
    f32 pitch;
    f32 oy2;
    s32 flags;

    count = 0;
    for (i = 0; i < 25; i++) {
        if (((G98C460Actor *)&actors)[i].kind == 4) {
            count++;
        }
    }
    if (count >= 5) {
        actor = (G98C460Actor *)func_1505EEB0(4, &slot);
        func_15060F28((u8 *)actor, 0);
    } else {
        actor = (G98C460Actor *)func_1505ED34();
        if ((u32)(actor - (G98C460Actor *)&actors) >= 25 && count > 0) {
            actor = (G98C460Actor *)func_1505EEB0(4, &slot);
            func_15060F28((u8 *)actor, 0);
        }
    }
    actor->f136 = 0xB;
    actor->kind = 4;
    actor->f1CA = 1;
    actor->f7A = ((G98C460Actor *)currentActor)->f7A;
    if (arg8 != 0) {
        actor->x = arg8[0];
        actor->y = arg8[1];
        actor->z = arg8[2];
    } else if (((G98C460Actor *)currentActor)->f1D4 == 0) {
        actor->x = ((G98C460Actor *)currentActor)->x;
        actor->y = ((G98C460Actor *)currentActor)->y + 50.0f;
        actor->z = ((G98C460Actor *)currentActor)->z;
    } else {
        base = ((G98C460Actor *)currentActor)->f1D4;
        if (D_800C3E90 != 0) {
            func_151EFEB8(matrix, (s32)base + (D_80099AD8[arg5].node << 6));
            base = matrix;
        } else {
            base = (u8 *)base + (D_80099AD8[arg5].node << 6);
        }
        func_150A7960(base, (f32)D_80099AD8[arg5].x, (f32)D_80099AD8[arg5].y, (f32)D_80099AD8[arg5].z, &x, &y, &z);
        actor->x = x;
        actor->y = y;
        actor->z = z;
    }
    if (arg6 != 0.0f) {
        if (actor->y < ((G98C460Actor *)currentActor)->y + arg6) {
            actor->y = ((G98C460Actor *)currentActor)->y + arg6;
        }
    }
    actor->f160 = 0x6E;
    actor->f3B = 0xFF - (actor - (G98C460Actor *)&actors);
    if (arg5 == 0 || arg5 == 1) {
        actor->mode = 2;
        actor->f103 = 1;
    } else {
        actor->mode = 5;
        for (i = 0; i <= maxPlayerIndex; i++) {
            actor->slots[i + 1] = (s32)func_1515D480(1);
        }
        if (actor->slots[i] != 0) {
            ((u8 *)actor)[0x301] = 1;
        }
        actor->f314 = func_1515D440();
        switch (arg5) {
        case 2:
            anim = 0x2A;
            actor->f103 = 1;
            actor->fB8 = 260.0f;
            break;
        case 18:
            anim = 0x22;
            actor->f103 = 1;
            actor->fB8 = 260.0f;
            break;
        case 11:
            anim = 0x6D;
            break;
        case 12:
            anim = 0x6B;
            break;
        case 3:
            anim = 0x39;
            break;
        case 6:
            anim = 0x51;
            break;
        case 15:
            anim = 0x93;
            break;
        case 17:
            anim = 0x39;
            break;
        default:
            anim = 0x50;
            break;
        }
        func_15083568((s32)actor, anim, 1.0f, 0);
    }
    angle = (s32)(arg0 * D_80099C90) - 0x4000;
    if (D_800BE616 != 0 && !(arg9 & 1) && arg5 != 5 && arg5 != 9 && arg5 != 10 && arg5 != 4) {
        heading = func_1505A630(arg1, arg2, 0);
        other = func_1505DADC(actor, &heading, (u8)(heading >> 8), 0xFF, 0x14);
        if (other != 0xFF) {
            target = &((G98C460Actor *)&actors)[other];
            ty = target->y;
            dist = func_1505A6F8(currentActor, target);
            angle = heading;
            if (arg5 == 2 || arg5 == 18) {
                ty -= 30.0f;
            }
            arg2 = (ty - ((G98C460Actor *)currentActor)->y) / (dist / arg1);
            arg3 = 0.0f;
        }
    }
    if (arg9 & 2) {
        angle = func_1505A630(D_800CC2E4 - actor->x, actor->z - D_800CC2EC, 0);
    }
    if (arg9 & 4) {
        arg2 = ((D_800CC2E8 + 60.0f) - actor->y) / (func_1505A6F8(actor, &actors) / arg1);
    }
    if (arg9 & 8) {
        angle = angle + func_150ADA20() % 0x1200 - 0x900;
    }
    if (arg9 & 0x10) {
        rec = &((G98C460Actor *)&actors)[((G98C460Actor *)currentActor)->f222];
        func_1505A184(rec->f76, rec->speed * 4.0f, 0.0f, &ox, &oz, &oy);
        tx = rec->x + ox;
        tz = rec->z + oz;
        ty2 = rec->y + 30.0f + rec->vy * 4.0f;
        dx = tx - actor->x;
        dy = ty2 - actor->y;
        dz = tz - actor->z;
        pitch = func_150484A0(dy, sqrtf(dx * dx + dz * dz)) * D_80099C94;
        angle = func_1505A630(dx, -dz, 0);
        func_1505A184((s32)pitch & 0xFFFF, arg1, 0.0f, &arg1, &arg2, &oy2);
        arg2 = -arg2;
    }
    actor->f7A = angle;
    actor->f76 = angle;
    actor->heading = (f32)(s16)(angle + 0x4000) * 0.0054931640625f;
    actor->vz = arg3;
    actor->vy = arg2;
    actor->speed = arg1;
    actor->f81 = 0;
    actor->f7F = 0;
    actor->f80 = 0xFF;
    actor->f83 = arg4;
    if (arg9 & 0x20) {
        other = ((G98C460Actor *)currentActor)->f222;
        actor->f80 = other;
        actor->f126 = other;
    }
    actor->f82 = 0x26;
    if (arg10 == 0) {
        actor->fD0 = D_80099AC4[arg5] + 1;
    }
    actor->f28 = 100.0f;
    actor->f114 = 255.0f;
    actor->fE4 = 5;
    actor->fE6 = 5;
    actor->fEC = 1.0f;
    actor->fF0 = 1.0f;
    actor->fDC = 1.0f;
    actor->fE0 = 1.0f;
    actor->f124 = currentActorIndex + 1;
    actor->f122 = 0x11;
    actor->f232 = 0;
    actor->f125 = 0xFF;
    actor->fF8 = 0x100E;
    if (arg10 != 0) {
        actor->fF8 |= 0x8000;
        actor->f31C = func_10003C40(0x1C0, 1, 0, 0);
        func_100226F0(actor->f31C, 0x1C0);
        actor->f103 = 1;
    }
    actor->f14C = arg7;
    actor->f150 = arg7;
    actor->f66 = ((G98C460Actor *)currentActor)->f66 & 0xC;
    actor->f284 = arg10;
    actor->f278 = arg5;
    if (arg5 == 2 || arg5 == 18) {
        actor->f282 = 0x3C;
    }
    switch (arg5) {
    case 1:
        func_1506AC8C(actor, 1, 0);
        func_1514EC1C((s32)func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
        break;
    case 15:
        func_1506AC8C(actor, 0xD, 0);
        break;
    case 13:
        func_10010154(0x237, (u8 *)actor, 0x7530, 0x1F4, 0x7D0);
    case 5:
    case 9:
    case 10:
        func_1506AC8C(actor, 0xC, 0);
        break;
    case 0:
        func_1506AC8C(actor, 8, 0);
        func_1514EC1C((s32)func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
        break;
    }
    return (u8 *)actor;
}
