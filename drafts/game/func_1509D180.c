// func_1509D180 (src/game/game_CA630.c): stage 5 (n=442 vs 441, frame 0xC8/callee-saved match): full=10 text=6 reloc=4 shape=10. Per-case block locals give the exact stack layout; case 5 needs break outside its {} block; (r<<6)|0xE000|4 tail split fixes t-ring; const u8 slots[]={0} puts the init at .rodata+0 (D_8009F0D0) with jtbl at +4. Remaining: (1) case 34 target beqz+lwc1 f4,0x90 (hit.height load before the branch in ugen order; as1probe reorder of l.s before beq gives exact) vs ours beqzl+lw v0 (as1 refuses fall-through load fill here); (2) case 24 move a0,v0 must sit on the obj-assignment .loc (as1probe swap fixes; needs obj coloured to a0). Tried nested call, multi-line args, s32 obj, &&/return/else/break-first, dir.x=dir.z chains, scope barriers, PRE else-arm. Externs D_8009F1A4=-10000.0f D_8009F1A8=20000.0f; jtbl_8009F0D4 52 entries.
typedef struct D3PScriptCmd {
    s32 id;
    union {
        s32 w;
        s16 h[2];
        u8 b[4];
    } args[8];
} D3PScriptCmd;

struct Blood36C3CActor;
void func_150BD070(u8, s32);
void func_150FAD28(void);
void func_150FAA40(u8, s32);
void func_15108120(void *, u8, s32);
void func_150ECC00(void *, u8, s32);
void func_150FAD78(void);
void func_150FCFD4(u8 *, u8, s32);
void func_150E0300(void);
void func_151557FC(s32, s32, f32);
void *func_150F6DE4(void *);
s32 func_15046C80(Vec3f *, u16, f32, Game71820Hit *);
void func_151BFE84(void *, void *, void *, s32, u8, s32);
void func_15136C3C(struct Blood36C3CActor *, u8, u8, u8, u8, u8, u8, s32);
void func_151C0098(Vec3f *, void *, s32, u8, s32);
void func_150FCA30(void);
void *func_15083E90(u8);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
s32 func_150E1060(u8, u8, s32);
void func_151CD35C(s32);
void func_1000E7A0(s32, s32);
void *func_150B53D0(void *, s16, u8, s32);
void func_150BEF7C(s32);
void func_15178EFC(s32);
s32 func_150E3208(s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150E32D0(s32, s32, s32, s32, s32, f32);
s32 func_150E3414(s32, s32, s32, s32, s32, s32, s32, s32, f32);
void func_150DECC0(Vec3f *, u8, s32);
void func_150E81A8(u8, u8, s32);
void func_150E8930(void);
void func_151D26C0(s16);
s32 func_15163A60(u8, u8, s32);
void func_150D5A6C(void *, u8, s32);
void *func_1505EEF4(s32);
extern u8 actors[];
extern s8 D_800D9920;
extern f32 D_8009F1A4;
extern f32 D_8009F1A8;

s32 func_1509D180(s32 arg0, D3PScriptCmd *cmd) {
    s32 result = 0;

    switch (arg0) {
    case 51:
        func_150BD070(0xFF, 1);
        break;
    case 49:
        func_150FAD28();
        break;
    case 48:
        func_150FAA40(0xFF, 1);
        break;
    case 47: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            func_15108120(obj, 0xFF, 1);
        }
        break;
    }
    case 46: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            func_150ECC00(obj, 0xFF, 1);
        }
        break;
    }
    case 44:
        func_150FAD78();
        break;
    case 42: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            func_150FCFD4(obj, 0xFF, 1);
        }
        break;
    }
    case 43:
        func_150E0300();
        break;
    case 37:
        func_151557FC(cmd->args[0].w & 0xFFF, 0x78, cmd->args[1].w);
        break;
    case 36: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        if (obj != NULL) {
            actorAddEffect((s32)func_150F6DE4(obj), (s32)obj, 0x1B);
        }
        break;
    }
    case 34: {
        Game71820Hit hit;

        hit.height = D_8009F1A4;
        {
            Vec3f pos;

            hit.object = 0;
            hit.flags = 0;
            hit.active = 0;
            hit.field20 = 0;
            pos.x = cmd->args[0].w;
            pos.y = D_8009F1A8;
            pos.z = cmd->args[1].w;
            if (func_15046C80(&pos, 0, D_8009F1A4, &hit) != 0) {
                Vec3f dir;

                pos.y = hit.height;
                dir.x = 0.0f;
                dir.y = -1.0f;
                dir.z = 0.0f;
                func_151BFE84(hit.points, &pos, &dir, 1, 0xFF, 1);
            }
        }
        break;
    }
    case 35: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        func_15136C3C(obj, 1, 1, 1, 1, 0, 0xFF, 1);
        break;
    }
    case 33: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);
        Vec3f top;

        if (obj != NULL) {
            top.x = ((Vec3f *)((u8 *)obj + 0x14))->x;
            top.y = ((Vec3f *)((u8 *)obj + 0x14))->y + 50.0f;
            top.z = ((Vec3f *)((u8 *)obj + 0x14))->z;
            func_151C0098(&top, obj, 1, 0xFF, 1);
        }
        break;
    }
    case 27:
        func_150FCA30();
        break;
    case 24: {
        void *obj;
        const u8 slots[] = { 0 };

        obj = func_15083E90(cmd->args[0].b[3]);
        func_1518F51C(obj, slots[cmd->args[1].w], cmd->args[2].h[1], -1, -1, -1, 0, 0, 0xFF, 1);
        break;
    }
    case 20:
        func_150E1060(cmd->args[0].b[3], 0xFF, 1);
        break;
    case 18:
        func_151CD35C(cmd->args[0].w);
        break;
    case 16:
        func_1000E7A0(0x10, 0);
        func_151616D0(0x16, 0x1F, 0);
        break;
    case 0: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        func_150B53D0(obj, cmd->args[1].h[1], 0xFF, 1);
        break;
    }
    case 1:
        func_150BEF7C(cmd->args[0].w);
        return 1;
    case 2:
        D_800D9920 = 1;
        break;
    case 3:
        func_15178EFC(cmd->args[0].w);
        break;
    case 4:
        result = func_150E3208(cmd->args[0].w, cmd->args[1].w, cmd->args[2].w, cmd->args[3].w,
                               cmd->args[4].w, cmd->args[5].w, cmd->args[6].w, cmd->args[7].w);
        if (result != 0) {
            result = (result << 6) | 0xE000 | 4;
        }
        break;
    case 5: {
        void *obj = func_1505EEF4(cmd->args[3].w & 0xFFF);

        if (obj != NULL) {
            result = func_150E32D0(cmd->args[0].w, cmd->args[1].w, cmd->args[2].w, (s32)obj,
                                   cmd->args[4].w, cmd->args[6].w);
            if (result != 0) {
                result = (result << 6) | 0xE000 | 4;
            }
        }
    }
        break;
    case 6:
        result = func_150E3414(cmd->args[0].w, cmd->args[1].w, cmd->args[2].w, cmd->args[3].w,
                               cmd->args[4].w, cmd->args[5].w, (s32)actors, cmd->args[6].w,
                               cmd->args[7].w);
        if (result != 0) {
            result = (result << 6) | 0xE000 | 4;
        }
        break;
    case 7: {
        s32 id = cmd->args[0].w;
        Vec3f point;

        if (id == 999) {
            point.x = cmd->args[1].w;
            point.y = cmd->args[2].w;
            point.z = cmd->args[3].w;
            func_150DECC0(&point, 0xFF, 1);
        } else {
            func_150E81A8(id, 0xFF, 1);
        }
        break;
    }
    case 15:
        func_150E8930();
        break;
    case 19:
        func_151D26C0(cmd->args[0].h[1]);
        break;
    case 22:
        func_151616D0(0x23, 0x27, 0);
        func_151616D0(0x24, 0x27, 0);
        break;
    case 23:
        func_15163A60(cmd->args[0].b[3], 0xFF, 1);
        break;
    case 32: {
        void *obj = func_1505EEF4(cmd->args[0].w & 0xFFF);

        func_150D5A6C(obj, 0xFF, 1);
        break;
    }
    }
    return result;
}
