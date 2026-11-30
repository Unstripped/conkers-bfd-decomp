// func_15081E78 (src/game/game_AEB40.c): stage 6: full=8 text=6 reloc=2 shape=8; D5A2 first pass, frame/regs/count/FP match. Needs (in copy, not applied): HitAEB40 field_56 u16 + field_58/type/field_5A u8 (lhu/lbu), extern s32 currentLevel above it, arg2 u32 (constant 2 uncoloured), sfx block-scoped in the type==1 arm (.endb after return 1), case-5 vectors block-scoped (mtc1 nop), spawn order x,y,z,pitch,yaw. Remaining: actorPlaySound(0xAA, other) a1 load scheduled at the call instead of the beq delay slot (as1probe: only live/delete/bnext edits help); D_80099AD1 reloc name (=D_80099AC4+13, uopt address compare for arg2 == 13).
typedef struct D5A2Nested {
    u8 pad0[0x1AA];
    s16 hits;
    u8 pad1AC;
    u8 alerted;
} D5A2Nested;

typedef struct D5A2Actor {
    u8 pad0[4];
    u8 model;
    u8 pad5[0xFF];
    u8 field_104;
    u8 pad105[0x1F];
    u8 field_124;
    u8 field_125;
    u8 pad126[0x26];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x76];
    u8 field_1CA;
    u8 pad1CB[0x121];
    s32 field_2EC;
    u8 pad2F0[0x2C];
    D5A2Nested *nested;
} D5A2Actor;

typedef struct D5A2Spawn {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x20];
    f32 yaw;
    u8 pad44[0x74];
    f32 pitch;
    u8 padBC[8];
    f32 roll;
    u8 padC8[0x84];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x1D8];
} D5A2Spawn;

void func_150D728C(void *, void *, void *, u8, s32);
void func_150EB484(void *, void *, void *);
void func_15104608(f32, f32, f32, s32);
void func_1506AC8C(void *, s32, s32);
void func_151D3480(void *, f32 *, void *, s32, s32, s32);
void func_15145974(void *, f32 *, f32 *);
void func_150B5C38(void *, s32, s32);
void func_150B6754(s32, s32);
void func_1507DE4C(void *);
void func_15060A9C(s32, void *);
void func_15138C80(void *, s32, s32);
void actorPlaySound(s32, void *);
void func_15137610(void *, void *, void *, void *, s32, s32);
void func_150D7120(void *, s32, s32);
s32 func_1505D024(void *, s32, u16, s32);
extern u8 D_80099AC4[];
extern f32 D_8009CC28;
extern s32 currentLevel;

s32 func_15081E78(D5A2Actor *arg0, HitAEB40 *arg1, u32 arg2) {
    s32 sound;
    f32 yaw;
    f32 pitch;
    u8 doEffect;
    D5A2Actor *other;
    s32 effect;
    s32 noFlinch;
    s32 far;

    doEffect = 1;
    if (arg0->nested != NULL) {
        arg0->nested->hits++;
    }
    if (arg1->type == 0) {
        return 0;
    }
    if (arg1->type == 1) {
        s32 sfx;

        switch (arg2) {
            case 18:
                sfx = 4;
                break;
            case 6:
                sfx = 0;
                break;
            case 2:
                sfx = 1;
                break;
            case 7:
                sfx = 5;
                break;
            case 11:
                sfx = 3;
                break;
            case 12:
                sfx = 2;
                break;
            case 13:
                sfx = -1;
                func_150D728C(arg1->surface, &arg1->hit, &arg1->end, 0xFF, 1);
                break;
            case 5:
                if (currentLevel == 14) {
                    f32 out[3];
                    f32 front[3];
                    f32 back[3];

                    front[0] = arg1->hit.x + arg1->end.x * 5.0f;
                    front[1] = arg1->hit.y + arg1->end.y * 5.0f;
                    front[2] = arg1->hit.z + arg1->end.z * 5.0f;
                    back[0] = arg1->hit.x - arg1->end.x * 5.0f;
                    back[1] = arg1->hit.y - arg1->end.y * 5.0f;
                    back[2] = arg1->hit.z - arg1->end.z * 5.0f;
                    func_150EB484(front, back, out);
                }
            case 9:
            case 10:
                sfx = -1;
                func_15104608(arg1->hit.x, arg1->hit.y, arg1->hit.z, arg0->field_124);
                func_1506AC8C(arg0, 2, 0);
                break;
            default:
                sfx = 5;
                break;
        }
        if (sfx != -1) {
            func_151D3480(&arg1->hit, &arg1->end, arg1->surface, (u8)sfx, 0xFF, 1);
        }
        return 1;
    }
    other = (D5A2Actor *)arg1->actor;
    if (arg2 == 5 || arg2 == 9 || arg2 == 10) {
        func_1506AC8C(arg0, 3, 0);
    }
    if (other->field_1CA == 0) {
        noFlinch = 1;
    } else {
        noFlinch = 0;
    }
    if ((other->field_125 != 0 || other->field_104 != 0) && noFlinch == 0) {
        return 2;
    }
    far = 0;
    sound = D_80099AC4[arg2];
    if (arg2 == 7 && currentLevel == 0x2B) {
        sound = 0x27;
    }
    func_15145974(&arg1->end, &yaw, &pitch);
    if (arg1->type == 2) {
        if (other->model == 0x94) {
            doEffect = 0;
            func_150B5C38(&arg1->hit, 0xFF, 1);
            func_150B6754(0xFF, 1);
        }
    } else if (arg1->type == 3) {
        if (multiplayerActive == 0 && (other->model == 0x9F || other->model == 0xA0) && 1000.0f < arg1->dist) {
            far = 1;
        }
        if (arg1->field_58 == 10 && (other->nested == NULL || other->nested->alerted == 0) && far == 0) {
            if (arg2 != 2 && arg2 != 18 && arg2 != 11 && arg2 != 12) {
                func_1507DE4C(other);
                if (other->nested != NULL) {
                    other->nested->alerted = 1;
                }
                if (other->model == 0x80 && arg1->field_5A == 0 && arg1->normal.y < arg1->hit.y - 5.5f) {
                    func_15060A9C((randomU32() & 7) + 0x2E3, other);
                }
                func_15138C80(other, 0xFF, 1);
                far = 0x20;
                if ((other->model == 0x9F || other->model == 0xA0) && other->field_2EC != 0) {
                    far = 0x3D;
                }
                sound = far;
                actorPlaySound(0xAA, other);
            } else {
                actorPlaySound(0x107, other);
            }
            if (arg2 != 11 && arg2 != 12 && other->field_1CA != 0) {
                other->field_1CA = 1;
            }
        } else if (other->model == 0x9F || other->model == 0xA0) {
            func_15081E0C((GameAEB40State *)other, arg1->field_58, far);
        }
        switch (arg2) {
            case 2:
                effect = 0x2A;
                break;
            case 18:
                effect = 0x22;
                break;
            case 12:
                effect = 0x6B;
                break;
            case 11:
                effect = 0x6D;
                break;
            default:
                effect = 0;
                break;
        }
        if (effect != 0 && other->field_1CA < 2) {
            D5A2Spawn spawn;

            spawn.x = arg1->hit.x;
            spawn.y = arg1->hit.y;
            spawn.z = arg1->hit.z;
            spawn.pitch = pitch;
            spawn.yaw = yaw + 180.0f;
            spawn.roll = 0.0f;
            spawn.field_14C = other->field_14C;
            spawn.field_150 = other->field_150;
            func_150335C8(&spawn, other, effect, arg1->field_56, 1, 0);
            if (arg1->field_58 == 10) {
                sound = 0x20;
            }
        }
    }
    if (doEffect) {
        func_15137610(arg1->actor, &arg1->hit, &arg1->point, &arg1->end, 0xFF, 1);
    }
    if (arg2 == 13) {
        func_150D7120(&arg1->hit, 0xFF, 1);
    }
    if (noFlinch == 0) {
        func_1505D024(other, sound | 0x80000, (yaw - 90.0f) * D_8009CC28, ((u8 *)arg0 - actors) / 0x32C);
    }
    return 2;
}
