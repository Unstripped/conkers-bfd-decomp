// func_1516AA70 (src/game/game_197F20.c): stage 6: full=114 text=112 reloc=2 shape=2; instruction stream identical modulo ugen ring temps: from case 0x20's first andi the target's ring is one register ahead (andi t3 vs t2) and every later scratch register follows (case 0x80 lw t4 vs t9). Found: int-literal 4 in case 8 keeps div.s; holdTime before state=0x20; rgb[2]=rgb[1]=rgb[0] chain in 0x80; case 0x20 block local gives b;nop; function-scope first local (flags) reproduces slots. Tried without effect on the ring: case-0x20 locals at function scope, skip==0, (flags&0x4000)!=0, flags local at case head
typedef struct D10XTextConfig {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ u8 lineCount;
    /* 0x09 */ u8 actorIndex;
    /* 0x0A */ u8 padA[0x1C];
    /* 0x26 */ u16 holdTime;
    /* 0x28 */ u8 pad28[3];
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ void (*callback)(struct D10XTextConfig *, s32, s32);
} D10XTextConfig;

typedef struct D10XTextBox {
    /* 0x00 */ u8 pad0[0xD];
    /* 0x0D */ u8 textBank;
    /* 0x0E */ u8 visible;
    /* 0x0F */ u8 padF;
    /* 0x10 */ D10XTextConfig *config;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 state;
    /* 0x16 */ s16 timer;
    /* 0x18 */ s16 fade;
    /* 0x1A */ u8 alpha;
    /* 0x1B */ u8 rgb[3];
    /* 0x1E */ u8 rgbIndex;
    /* 0x1F */ u8 pad1F;
    /* 0x20 */ s8 line;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ u8 *text;
    /* 0x28 */ f32 scale;
    /* 0x2C */ f32 scaleRate;
    /* 0x30 */ f32 halfWidth;
    /* 0x34 */ f32 halfHeight;
    /* 0x38 */ u8 pad38[8];
    /* 0x40 */ f32 outX;
    /* 0x44 */ f32 outY;
    /* 0x48 */ u8 pad48[0x14];
    /* 0x5C */ f32 x;
    /* 0x60 */ f32 y;
    /* 0x64 */ u8 pad64[0xC];
    /* 0x70 */ f32 unk70;
} D10XTextBox;

typedef struct D10XCameraState {
    /* 0x000 */ u8 pad0[0x6CC];
    /* 0x6CC */ s16 unk6CC;
} D10XCameraState;

struct Game197F20Camera;
extern struct108 *cameras;
extern u8 D_800C35EA;
extern u8 D_800BE9A0;
extern f32 frameDelta;
extern f32 D_800A6D58;
extern u16 playerButtonsPressed[];
extern u8 dialogueSoundCodeIndex;
extern u8 D_800CC4B3[];
u8 *func_1516C878(void *, s32, s16);
void func_150428D4(void *, s32 *, s32 *, s32 *);
void func_1516CC58(struct Game197F20Camera *);
s32 func_151F2CDC(void);

void func_1516AA70(D10XTextBox *box) {
    s32 flags;
    D10XCameraState *camera;
    s32 width;
    s32 height;
    s32 depth;
    s32 skip;

    camera = (D10XCameraState *)cameras;
    skip = box->config->flags & 0x400;
    if (box->config->unk2B != 0 && D_800C35EA != 1) {
        box->config->lineCount = 0;
        effectNodeDestroy(box);
        return;
    }
    box->outX = box->x;
    box->outY = box->y;
    switch (box->state) {
        case 1:
            box->timer = 0;
            box->fade = 0;
            if (skip) {
                box->scaleRate = 1.0f;
            } else {
                box->scaleRate = D_800A6D58;
            }
            if (box->config->flags & 2) {
                box->rgb[0] = box->rgb[1] = box->rgb[2] = 0;
                box->rgbIndex = 2;
                box->timer = 4;
                box->fade = 10;
                box->state = 8;
                box->scale = 1.0f;
                func_1516CC58((struct Game197F20Camera *)box);
                box->visible = 1;
                box->unk70 = box->x;
            } else {
                box->state = 2;
            }
            box->halfWidth = 1.0f;
            box->halfHeight = 1.0f;
            box->alpha = 0;
            break;
        case 2:
            func_150428D4(box->text, &width, &height, &depth);
            box->halfWidth = width >> 1;
            box->halfHeight = height >> 1;
            box->scale += box->scaleRate * frameDelta;
            if (skip) {
                box->fade = 0;
            }
            if (box->scale > 0.75f && box->fade == 0) {
                box->fade = 10;
            }
            if (box->fade != 0) {
                box->fade -= D_800BE9A0;
                box->fade = (box->fade < 0) ? 0 : box->fade;
                box->alpha = (10.0f - box->fade) / 10.0f * 255.0f;
            }
            if (box->scale > 1.0f) {
                box->scale = 1.0f;
                box->state = 4;
                box->timer = 180;
            }
            box->visible = 1;
            break;
        case 4:
            if (skip) {
                box->timer = 0;
            }
            box->timer -= D_800BE9A0 * 45;
            box->timer = (box->timer < 0) ? 0 : box->timer;
            box->fade -= D_800BE9A0;
            box->fade = (box->fade < 0) ? 0 : box->fade;
            box->alpha = (10.0f - box->fade) / 10.0f * 255.0f;
            if (box->timer == 0) {
                box->state = 0x10;
            }
            break;
        case 8:
            box->timer -= D_800BE9A0;
            box->timer = (box->timer < 0) ? 0 : box->timer;
            box->rgb[box->rgbIndex] = (4 - (f32)box->timer) / 4 * 170.0f;
            if (box->timer == 0) {
                box->rgbIndex--;
                if (box->rgbIndex > 100) {
                    box->state = 0x10;
                    box->fade = 10;
                } else {
                    box->timer = 4;
                }
            }
            break;
        case 0x40:
            box->timer -= D_800BE9A0;
            box->timer = (box->timer < 0) ? 0 : box->timer;
            if (skip) {
                box->timer = 0;
            }
            box->alpha = box->timer / 10.0f * 255.0f;
            if (box->timer == 0) {
                box->line++;
                if (box->line < box->config->lineCount) {
                    box->text = func_1516C878(box->config, box->line, box->textBank);
                    box->fade = 10;
                    box->state = 0x10;
                    box->config->flags |= 0x2000;
                    if (box->config->callback != NULL) {
                        box->config->callback(box->config, box->line - 1, box->state);
                    }
                    box->config->flags &= ~0x2000;
                } else {
                    box->fade = 5;
                    box->state = 0x80;
                    box->scale = 1.0f;
                    box->scaleRate = 0.25f;
                }
            }
            if (!skip) {
                break;
            }
        case 0x10:
            func_150428D4(box->text, &width, &height, &depth);
            box->halfWidth = width >> 1;
            box->halfHeight = height >> 1;
            box->fade -= D_800BE9A0;
            box->fade = (box->fade < 0) ? 0 : box->fade;
            if (skip) {
                box->fade = 0;
            }
            box->alpha = (10.0f - box->fade) / 10.0f * 255.0f;
            if (box->fade == 0) {
                box->timer = box->config->holdTime;
                box->state = 0x20;
                box->config->flags |= 0x4000;
            }
            if (!skip) {
                break;
            }
        case 0x20: {
            s32 advance;

            advance = 0;
            if (box->config->flags & 0x4000) {
                if (box->config->callback != NULL) {
                    box->config->callback(box->config, box->line, box->state);
                }
                box->config->flags &= ~0x4000;
            }
            box->timer -= D_800BE9A0;
            box->timer = (box->timer < 0) ? 0 : box->timer;
            if ((box->config->flags & 0x10) && box->unk14 == 0) {
                if (!(box->config->flags & 0x20) || func_151F2CDC() == 0) {
                    if ((box->config->flags & 0x80) && box->config->lineCount == box->line + 1) {
                        if (playerButtonsPressed[0] & 0x4000) {
                            box->line = -1;
                            advance = 1;
                            dialogueSoundCodeIndex = 0;
                        } else if (playerButtonsPressed[0] & 0x8000) {
                            advance = 1;
                        }
                    } else if (playerButtonsPressed[0] & 0x8000) {
                        advance = 1;
                    } else if (!(box->config->flags & 0x40) && (playerButtonsPressed[0] & 0x4000)) {
                        advance = 1;
                        box->line = box->config->lineCount;
                    }
                }
            }
            flags = box->config->flags & 0xF00;
            if (flags & 0x100) {
                box->config->flags &= ~0x100;
                advance = 1;
                flags = box->config->flags & 0xF00;
            }
            if (!(flags & 0x200) && advance) {
                box->timer = 10;
                box->state = 0x40;
            }
        } break;
        case 0x80:
            if (box->config->flags & 2) {
                box->fade -= D_800BE9A0;
                box->fade = (box->fade < 0) ? 0 : box->fade;
                box->rgb[2] = box->rgb[1] = box->rgb[0] = box->fade / 5.0f * 85.0f;
            } else {
                box->scale -= box->scaleRate * frameDelta;
            }
            if (box->scale < 0.0f || box->fade == 0) {
                box->scale = 0.0f;
                box->state = 0;
                box->line = 0;
                box->config->flags |= 0x1000;
                if (box->config->callback != NULL) {
                    box->config->callback(box->config, box->line, box->state);
                }
                box->config->flags &= ~0x1000;
                D_800CC4B3[box->config->actorIndex * 0x32C] = 0;
                camera->unk6CC = 0;
                box->config->lineCount = 0;
                effectNodeDestroy(box);
            }
            break;
    }
    func_1516CC58((struct Game197F20Camera *)box);
}
