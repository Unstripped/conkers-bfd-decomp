// func_1505528C (src/game/game_80B80.c): from .scratch/D9AB/func_1505528C_best.c
f32 func_150484A0(f32, f32);
s32 func_15081574(s32, f32, f32, void **, s32, s32);
s32 func_1505C7D8(u8 *, s32);
void func_15059C84(void *);
void func_1505A770(void *);
void func_15058898(u8 *, s32);
void actorResolveGroundContact(u8 *, f32);
void func_1514AD9C(Vec3f *, s32, s32);
void func_1506E5FC(void);
void func_10010630(u16, void *, s32, s32, s32);
void func_151DCDE0(f32 *, s32, s32);
void func_1503192C(u8 *, s32, s32, s32);
void func_1512D748(void *, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_10010A3C(void *);
extern s32 commandArg;
extern struct108 *cameras;
extern f32 D_80099408;
extern f32 D_8009940C;
extern f32 D_80099410;
extern f32 D_80099414;

#define SQ(v) ((v) * (v))

void func_1505528C(u8 *actor) {
    f32 x;
    f32 y;
    f32 z;
    f32 dist;
    s32 type;
    f32 offset;
    s32 hit;
    s32 alpha;
    void *target;
    f32 curY;
    s32 pad[2];
    f32 pos[3];

    type = *(u16 *)(actor + 0x278);
    hit = 0;
    offset = 0.0f;
    switch (type) {
        case 0x1F:
            *(f32 *)(actor + 0xB8) += *(f32 *)(actor + 0x3C) * (f32) frameTicks;
            if (*(s32 *)(actor + 0x2E4) == 1) {
                func_10010344(0x230, actor, 0x7D00, 0x1F4, 0x9C4);
                *(s32 *)(actor + 0x2E4) = 0;
            }
            break;
        case 0x42: {
            s32 count;

            offset = 25.0f;
            if (*(f32 *)(actor + 0x24) && ((*(f32 *)(actor + 0x20) > 0.0f) || (*(f32 *)(actor + 0x28) > offset))) {
                *(f32 *)(actor + 0xB8) = -func_150484A0(*(f32 *)(actor + 0x20), *(f32 *)(actor + 0x3C)) * D_80099408;
            }
            count = func_15081574((s32) actor, 40.0f, 10.0f, &target, 0xF, 0x53);
            if (count != 0) {
                func_15055260(actor, target, count - 1);
                actorDestroy(actor, 1);
                return;
            }
            break;
        }
        case 0x4E:
            offset = 25.0f;
            if (*(f32 *)(actor + 0x28) > offset) {
                *(f32 *)(actor + 0xB8) += (f32) (frameTicks * 3);
            }
            break;
        case 0x35:
            *(f32 *)(actor + 0xB8) += (f32) (frameTicks * 16);
            break;
        case 0x88:
            *(f32 *)(actor + 0xB8) = -func_150484A0(*(f32 *)(actor + 0x20), *(f32 *)(actor + 0x3C)) * D_8009940C;
            actor[0xD0] = 0x10;
            if (func_1505C7D8(actor, currentActorIndex) != 0) {
                actorDestroy(actor, 1);
                return;
            }
            break;
    }
    func_15059C84(actor);
    actor[0x104] = 1;
    func_1505A770(actor);
    x = *(f32 *)(actor + 0x14);
    y = *(f32 *)(actor + 0x18);
    z = *(f32 *)(actor + 0x1C);
    func_15058898(actor, *(s32 *)(actor + 0x30));
    if ((D_80099410 != *(f32 *)(actor + 0x118)) && (*(f32 *)(actor + 0x18) <= *(f32 *)(actor + 0x118)) && (*(f32 *)(actor + 0x118) <= *(f32 *)(actor + 0x30))) {
        *(f32 *)(actor + 0x3C) *= D_80099414;
        *(s32 *)(actor + 0x2E4) = 2;
        *(f32 *)(actor + 0x24) = 0.0f;
        *(f32 *)(actor + 0x20) = -3.0f;
    } else if ((x != *(f32 *)(actor + 0x14)) || (y != *(f32 *)(actor + 0x18)) || (z != *(f32 *)(actor + 0x1C))) {
        hit = 1;
        if ((type == 0x1F) && (*(s32 *)(actor + 0x2E4) != 2)) {
            func_10010344((randomU32() % 5 + 0x3A4) & 0xFFFF, actor, 0x7D00, 0x1F4, 0x9C4);
        }
    }
    actorResolveGroundContact(actor, *(f32 *)(actor + 0x180));
    if (*(f32 *)(actor + 0x28) <= offset) {
        actor[0x7F]++;
        hit |= 2;
        if ((*(s32 *)(actor + 0x184) & 0x1F) == 0xE) {
            func_1514AD9C((Vec3f *) (actor + 0x14), 0xFF, 0);
            actorDestroy(actor, 1);
            return;
        }
        if (type == 0x42) {
            f32 ratio;

            commandArg = 0xFF0100B0;
            if (*(f32 *)(actor + 0x24)) {
                func_1506E5FC();
            }
            *(f32 *)(actor + 0x24) = 0.0f;
            *(f32 *)(actor + 0x20) = 0.0f;
            *(f32 *)(actor + 0x3C) = 0.0f;
            curY = *(f32 *)(actor + 0x18);
            ratio = curY - *(f32 *)(actor + 0x30);
            *(f32 *)(actor + 0x18) = *(f32 *)(actor + 0x180) + offset;
            if (ratio) {
                ratio = (*(f32 *)(actor + 0x18) - *(f32 *)(actor + 0x30)) / ratio;
            } else {
                ratio = 0.0f;
            }
            *(f32 *)(actor + 0x14) = (*(f32 *)(actor + 0x14) - *(f32 *)(actor + 0x2C)) * ratio + *(f32 *)(actor + 0x2C);
            *(f32 *)(actor + 0x1C) = (*(f32 *)(actor + 0x1C) - *(f32 *)(actor + 0x34)) * ratio + *(f32 *)(actor + 0x34);
        } else if (*(f32 *)(actor + 0x18) < *(f32 *)(actor + 0x118)) {
            *(f32 *)(actor + 0x24) = 0.0f;
            *(f32 *)(actor + 0x20) = 0.0f;
            *(f32 *)(actor + 0x3C) = 0.0f;
        } else if ((*(f32 *)(actor + 0x20) > 5.0f) && (type == 0x1F) && (*(s32 *)(actor + 0x2E4) != 2)) {
            func_10010344(0x39E, actor, 0x7D00, 0x1F4, 0x9C4);
            *(s32 *)(actor + 0x2E4) = 2;
        }
    }
    *(f32 *)(actor + 0x40) = (f32) (*(u16 *)(actor + 0x76) + 0x4000) * 0.005493164f;
    if ((hit != 0) && (type == 0x35)) {
        func_10010630(0x360, actor, 0x4E20, 0x1F4, 0x9C4);
        if (*(f32 *)(actor + 0x118) < *(f32 *)(actor + 0x18)) {
            pos[0] = *(f32 *)(actor + 0x14);
            pos[1] = *(f32 *)(actor + 0x18) + 20.0f;
            pos[2] = *(f32 *)(actor + 0x1C);
            func_151DCDE0(pos, 0xFF, 1);
        }
        actorDestroy(actor, 1);
        return;
    }
    if ((--actor[0x83] == 0) || (actor[0x7F] >= 0x1F)) {
        actorDestroy(actor, 1);
        return;
    }
    if (actor[0x83] < 10) {
        alpha = (actor[0x83] * 255) / 10;
    } else if (actor[0x7F] >= 21) {
        alpha = ((30 - actor[0x7F]) * 255) / 10;
    } else {
        alpha = 255;
    }
    func_1503192C(actor, type, alpha, 0);
    if (type == 0x1F) {
        dist = SQ(cameras->z_position - *(f32 *)(actor + 0x1C)) + (SQ(cameras->y_position - *(f32 *)(actor + 0x18)) + SQ(cameras->x_position - *(f32 *)(actor + 0x14)));
        if (dist < 900.0f) {
            func_1512D748(cameras, 8, 0);
            func_10010F88(0x2E1, 0x6D60, 0, 0, 0, *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18), *(f32 *)(actor + 0x1C), 500, 1000);
            func_10010A3C(actor);
            actorDestroy(actor, 1);
        }
    }
}
