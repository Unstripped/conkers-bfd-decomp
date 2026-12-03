// func_150BFA7C (src/game/game_EC420.c): stage 3 (D8AU, from D2C3): full=205 text=205 reloc=0 shape=70; text 6736 vs 6720 (+4 insns). Updated callee/global names to current asm symbols (descriptorGroupRemoveByKey(u16,u16), extern s32 placedObjects). Diagnosis: the target keeps low (sh 0x5E) and top (sh 0x5A) memory-resident with uopt temps 0x30=(s16)(y0-0x50) and 0x2C=top value replacing early uses, while the final block reloads lh 0x5A/0x5E; DIAGNOSTIC only: declaring low/top volatile gives full=115 (and makes limit memory-resident, sw zero,0x50 as target) -> the open lever is what natural C keeps low/top stores (not copy-propagated). Tried (no gain): low/top spelled at every use (219), low/top from arg0->base (213-240), top = low - limit (205), volatile limit alone (209). Keep D2C3's FAKE pads padX/padY until the two unknown words (0x54, 0x48) are identified
typedef struct D8AUEvent {
    u8 type;
    u8 pad1;
    s16 duration;
    u8 field4;
    u8 field5;
    s8 field6;
    u8 pad7;
} D8AUEvent;
typedef struct D8AUChild {
    u8 pad0[0x57];
    u8 enabled;
} D8AUChild;
typedef struct D8AUActors {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x2FC];
    D8AUChild *child;
} D8AUActors;
typedef struct D8AUObj {
    f32 x;
    u8 pad4[4];
    f32 z;
    u8 padC[6];
    s16 y;
    u8 pad14[0x28];
    s32 packed;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x1E];
    u8 removed;
    u8 pad6F[4];
    u8 mode;
    u8 pad74[8];
    s32 base;
    s32 timer;
    s32 landed;
    u8 pad88[0x86];
    u8 removed2;
    u8 pad10F[0xD];
    s32 base2;
    s32 delta;
} D8AUObj;
void func_1518B6B0(f32, f32, f32, u8, s32);
void func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(s8 *, s32, u8, s32);
void func_1518CD20(void *, u8, s32);
void descriptorGroupRemoveByKey(u16, u16);
s32 func_151EF610(void);
extern D8AUActors actors;
extern u8 D_800BE9EB;
extern s32 placedObjects;

void func_150BFA7C(D8AUObj *arg0) {
    s16 low;
    s16 y0;
    s16 top;
    s32 padX; // FAKE: frame word between top and limit (target limit at sp+0x50)
    s32 limit;
    s32 step;
    s32 padY; // FAKE: frame word between step and state (target state at sp+0x44)
    s32 state;
    s32 mode;
    D8AUEvent event;

    step = 0x10;
    mode = (arg0->packed >> 16) & 0xFFFF;
    limit = 0;
    state = arg0->mode & 3;
    if (mode == 0) {
        limit = 0x82;
    } else if (mode == 2) {
        limit = 0x622;
        step = 0x30;
    }
    if (arg0->base == 0) {
        arg0->base = arg0->y | 0x80000000;
    }
    y0 = arg0->base;
    low = y0 - 0x50;
    top = (s16)(y0 - 0x50) - limit;
    if (mode == 1) {
        if (y0 - arg0->y != arg0->timer) {
            arg0->y = y0 + arg0->timer;
        }
    } else {
        if ((arg0->flags & 4) && actors.child->enabled == 1) {
            func_1518B6B0(actors.position.x, actors.position.y, actors.position.z, 0xFF, 0);
            if (state == 0) {
                func_15164F0C(3, D_800BE9EB, 0, 0xFF, 0);
                event.type = 1;
                event.duration = 0x3C;
                event.field5 = 1;
                event.field4 = 8;
                event.field6 = -1;
                func_151D8868((s8 *)&event, 0, 0xFF, 0);
            }
        }
        if (state == 3) {
            if ((s16)(y0 - 0x50) != arg0->y) {
                arg0->y = (s16)(y0 - 0x50);
            }
            if (!(arg0->flags & 4) && !(arg0->mode & 4)) {
                state = 1;
            }
        } else if (state == 0) {
            if (y0 != arg0->y) {
                arg0->y = y0;
            }
        } else if (state == 2) {
            arg0->timer += frameTicks;
            if (arg0->timer < 0) {
                arg0->x = ((f32)(func_151EF610() % 5) - 2.0f) * 0.125f;
                arg0->z = ((f32)(func_151EF610() % 5) - 2.0f) * 0.125f;
            } else {
                if (arg0->timer < 0x28) {
                    arg0->x = ((f32)(func_151EF610() % 5) - 2.0f) / 12.0f;
                    arg0->z = ((f32)(func_151EF610() % 5) - 2.0f) / 12.0f;
                } else {
                    arg0->z = 0.0f;
                    arg0->x = 0.0f;
                }
                if (arg0->y < (s16)(y0 - 0x50)) {
                    if (mode == 0) {
                        step = ((arg0->y - (s16)((s16)(y0 - 0x50) - limit) + 0x10) * step) / limit;
                        if (arg0->base2 == 0) {
                            func_1518CD20(arg0, 0xFF, 0);
                            arg0->landed = 1;
                        }
                    }
                    arg0->y = arg0->y - step;
                    arg0->delta = arg0->y - (s16)(y0 - 0x50);
                } else {
                    arg0->y = arg0->y - step;
                    arg0->landed = 0;
                }
                if ((s16)((s16)(y0 - 0x50) - limit) >= arg0->y || step == 0) {
                    arg0->y = top;
                    arg0->base += top - low;
                    arg0->base2 += top - low;
                    arg0->base |= 0x80000000;
                    arg0->timer = 0;
                    arg0->base2 |= 0x80000000;
                    arg0->delta = 0;
                    if (mode == 4 && state != 3) {
                        func_1518CD20(arg0, 0xFF, 0);
                    }
                    state = 3;
                    arg0->z = 0.0f;
                    arg0->x = 0.0f;
                    if (mode == 2) {
                        arg0->removed = 1;
                        arg0->removed2 = 1;
                        descriptorGroupRemoveByKey(2, (((s32)arg0 - placedObjects) / 160) & 0xFFFF);
                        descriptorGroupRemoveByKey(2, ((((s32)arg0 - placedObjects) + 0xA0) / 160) & 0xFFFF);
                    }
                }
            }
        } else if (state == 1) {
            arg0->y = arg0->y + 3;
            state = 1;
            if (arg0->y >= y0) {
                arg0->y = y0;
                state = 0;
            }
        }
        arg0->mode = arg0->mode & 0xFFFC;
        arg0->mode = arg0->mode | state;
    }
}
