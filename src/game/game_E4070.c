#include "types.h"
#include "game_functions.h"

/* The 0x3C-byte effect payload: the descriptor the callers build and the record the effect allocator copies to node +0x10.
 * Field roles follow the effect updater and renderer in game_196DB0.c. */
typedef struct GameE4070Payload {
    /* 0x00 */ void *image;
    /* 0x04 */ void *palette;
    /* 0x08 */ union {
        struct {
            s32 targetPhase;
            s32 targetY;
            s32 cycles;
        } march;
        struct {
            s32 progress;
        } slide;
        struct {
            s16 startX;
            s16 startY;
            s32 duration;
            s16 targetX;
            s16 targetY;
        } lerp;
        struct {
            s32 start; /* (startX << 16) | (startY & 0xFFFF) */
            s32 duration;
            s32 target; /* (targetX << 16) | (targetY & 0xFFFF) */
        } lerpPacked;
    } u;
    /* 0x14 */ s16 lifetime;
    /* 0x16 */ s16 frame;
    /* 0x18 */ s16 frameStep;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ f32 x;
    /* 0x20 */ f32 y;
    /* 0x24 */ s16 scaleS;
    /* 0x26 */ s16 scaleT;
    /* 0x28 */ s16 width;
    /* 0x2A */ s16 height;
    /* 0x2C */ u16 startS;
    /* 0x2E */ u16 startT;
    /* 0x30 */ s8 callback;
    /* 0x31 */ u8 frameCount;
    /* 0x32 */ u8 red;
    /* 0x33 */ u8 green;
    /* 0x34 */ u8 blue;
    /* 0x35 */ u8 alpha;
    /* 0x36 */ u8 mode;
    /* 0x37 */ u8 material;
    /* 0x38 */ u8 blend;
    /* 0x39 */ u8 flags;
} GameE4070Payload;

/* The effect allocator reserves 0x4C bytes and copies the 0x3C-byte payload at +0x10. */
typedef struct GameE4070Effect {
    u8 header[0x10];
    GameE4070Payload payload;
} GameE4070Effect;

u8 overlayRequest;
void *D_800D9894;
GameE4070Effect *overlayNodes[10];

/*
 * Reviewed source unit: src/game/game_E4070.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150B7220
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150B6C90(void);
void func_150B6D34(void);
void func_150B6D78(void);
void func_150B7484(void);
void func_150B7560(void);
void func_150B765C(void);
void func_150B768C(void);
void func_150B77A8(void);
void func_150B791C(void);

void func_150B6BC0(s32 unused) {
    switch (overlayRequest) {
    case 1:
        func_150B6C90();
        return;
    case 2:
        func_150B6D34();
        return;
    case 4:
        func_150B6D78();
        return;
    case 5:
        func_150B7484();
        return;
    case 6:
        func_150B7560();
        return;
    case 7:
        func_150B765C();
        return;
    case 8:
        func_150B77A8();
        return;
    case 9:
        func_150B768C();
        return;
    case 10:
        func_150B791C();
    default:
        return;
    }
}
extern s32 D_800BE9E8;

void func_150B6C90(void) {
    s32 i;

    if (D_800D9894 != 0) {
        effectNodeDestroy(D_800D9894);
    }
    D_800D9894 = func_151A4FD0(0, 0, 0xFF, 0, 0, D_800BE9E8, 0, 0);
    overlayRequest = 3;
    for (i = 0; i < 10; i++) {
        overlayNodes[i] = 0;
    }
}


void func_150B6D34(void) {
    s32 i;
    GameE4070Effect *effect;

    for (i = 0; i < 3; i++) {
        effect = overlayNodes[5 + i];
        if (effect != 0) {
            effect->payload.u.march.cycles = 1;
        }
    }
    overlayRequest = 3;
}

void func_150B6D78(void) {
    s32 i;

    if (D_800D9894 != 0) {
        effectNodeDestroy(D_800D9894);
        D_800D9894 = 0;
    }
    for (i = 0; i < 10; i++) {
        if (overlayNodes[i] != 0) {
            effectNodeDestroy(overlayNodes[i]);
            overlayNodes[i] = 0;
        }
    }
    overlayRequest = 3;
}
extern s32 frameTicks;

void effectScaleSScroll(GameE4070Effect *effect) {
    effect->payload.scaleS = (s16) (effect->payload.scaleS + (frameTicks * 0x30));
    if (effect->payload.scaleS >= 0x801) {
        effect->payload.scaleS = -0xC00;
    }
}

extern u8 D_80091918;

void effectMarchUpdate(GameE4070Effect *effect) {
    f32 diff;
    s32 distance;
    s32 opacity;

    diff = 0.0f; // FAKE: numbers diff before effect->payload.y: unconstrained first-fit colouring gives diff f0, y f2, (f32)target_y f12
    if (effect->payload.u.march.cycles == 0 || effect->payload.frame != effect->payload.u.march.targetPhase ||
        ((effect->payload.y < (f32)effect->payload.u.march.targetY) ?
            (diff = -(effect->payload.y - (f32)effect->payload.u.march.targetY)) :
            (diff = effect->payload.y - (f32)effect->payload.u.march.targetY)) > (f32)(frameTicks * 3)) {
        effect->payload.y -= (f32)(frameTicks * 3);
        if (effect->payload.y <= 140.0f) {
            effect->payload.frame += 0x100;
            if (effect->payload.frame >= (effect->payload.frameCount << 8)) {
                effect->payload.frame = 0;
            }
            effect->payload.y = 200.0f - (140.0f - effect->payload.y);
        }
        if (effect->payload.y < 170.0f) {
            distance = (s32)-(effect->payload.y - 170.0f);
        } else {
            distance = (s32)(effect->payload.y - 170.0f);
        }
        opacity = 0xFF - distance * 8;
        if (opacity < 0) {
            opacity = 0;
        }
        effect->payload.alpha = opacity;
    } else {
        effect->payload.y = (f32)effect->payload.u.march.targetY;
        if (effect->payload.u.march.targetY == 170) {
            opacity = effect->payload.alpha;
            opacity += frameTicks * 8;
            if (opacity >= 0x100) {
                effect->payload.u.march.cycles++;
                if (effect->payload.u.march.cycles == 3) {
                    effect->payload.image = &D_80091918;
                    effect->payload.callback = 8;
                    effect->payload.alpha = 0xFF;
                    effect->payload.startS = 0x80;
                    effect->payload.startT = 0x10;
                    effect->payload.frame = 0;
                    effect->payload.u.march.targetPhase = 0;
                    return;
                }
                opacity = 0;
            }
            effect->payload.alpha = opacity;
        } else {
            if (effect->payload.y < 170.0f) {
                distance = (s32)-(effect->payload.y - 170.0f);
            } else {
                distance = (s32)(effect->payload.y - 170.0f);
            }
            opacity = 0xFF - distance * 9;
            if (opacity < 0) {
                opacity = 0;
            }
            effect->payload.alpha = opacity;
        }
    }
}
void effectSlideIn(GameE4070Effect *effect) {
    s32 progress;
    s32 alpha;

    progress = effect->payload.u.slide.progress;
    if (progress == 0x1E) {
        alpha = effect->payload.alpha;
        alpha += frameTicks * 8;
        if (alpha >= 0x100) {
            alpha = 0;
        }
        effect->payload.alpha = (u8) alpha;
    }
    progress += frameTicks * 2;
    if (progress >= 0x1F) {
        progress = 0x1E;
    }
    effect->payload.u.slide.progress = progress;
    effect->payload.x = (f32) ((progress * -0x54 / 30) + 0xE6);
    effect->payload.y = (f32) ((progress * -0x32 / 30) + 0xAA);
}
void effectGrowToFull(GameE4070Effect *effect) {
    if (effect->payload.width != 0x1000) {
        effect->payload.width = (s16) (effect->payload.width + (frameTicks << 8));
        if (effect->payload.width > 0x1000) {
            effect->payload.width = 0x1000;
        }
    } else if (effect->payload.height != 0x1000) {
        effect->payload.height = (s16) (effect->payload.height + (frameTicks << 8));
        if (effect->payload.height > 0x1000) {
            effect->payload.height = 0x1000;
        }
    }
}
extern u8 D_80091924;
extern s32 viewportLayoutWidths;

void func_150B7220(s32 centerX, s32 centerY, s32 duration, s32 arg3) {
    GameE4070Payload descriptor;
    s32 extent;
    s32 y;
    s32 x;

    descriptor.image = &D_80091924;
    descriptor.u.lerpPacked.start = (centerX << 16) | (centerY & 0xFFFF);
    descriptor.width = 0x1000;
    descriptor.height = 0x1000;
    descriptor.u.lerpPacked.duration = duration;
    descriptor.lifetime = duration;
    descriptor.frameStep = 0;
    descriptor.scaleS = 0;
    descriptor.scaleT = 0;
    descriptor.startS = 0x10;
    descriptor.startT = 0x10;
    descriptor.callback = 7;
    descriptor.frameCount = 2;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    if (centerX < (viewportLayoutWidths >> 1)) {
        extent = viewportLayoutWidths - centerX;
    } else {
        extent = centerX;
    }
    x = centerX;
    y = centerY - extent;
    descriptor.u.lerpPacked.target = (x << 16) | (y & 0xFFFF);
    descriptor.flags = 0;
    descriptor.frame = 0;
    descriptor.x = x;
    descriptor.y = y;
    func_15169900(&descriptor, arg3);
    y = centerY + extent;
    descriptor.u.lerpPacked.target = (x << 16) | (y & 0xFFFF);
    descriptor.flags = 8;
    descriptor.y = y;
    func_15169900(&descriptor, arg3);
    x = centerX - extent;
    y = centerY;
    descriptor.x = x;
    descriptor.u.lerpPacked.target = (x << 16) | (y & 0xFFFF);
    descriptor.flags = 4;
    descriptor.frame = 0x100;
    descriptor.y = y;
    func_15169900(&descriptor, arg3);
    x = centerX + extent;
    descriptor.u.lerpPacked.target = (x << 16) | (y & 0xFFFF);
    descriptor.flags = 0;
    descriptor.x = x;
    func_15169900(&descriptor, arg3);
}
void effectLerpPosition(GameE4070Effect *effect) {
    s16 target_y;
    s16 target_x;
    s16 scale;
    s16 start_y;
    s32 divisor;
    s16 start_x;
    s32 fraction;

    start_x = effect->payload.u.lerp.startX;
    start_y = effect->payload.u.lerp.startY;
    target_x = effect->payload.u.lerp.targetX;
    target_y = effect->payload.u.lerp.targetY;
    divisor = effect->payload.u.lerp.duration;
    scale = effect->payload.lifetime;
    fraction = (scale * 0x10000) / divisor;
    effect->payload.x = (f32) ((((target_x - start_x) * fraction) >> 0x10) + start_x);
    effect->payload.y = (f32) ((((target_y - start_y) * fraction) >> 0x10) + start_y);
}


extern u8 D_800918DC;

void func_150B7484(void) {
    GameE4070Payload descriptor;

    descriptor.frameCount = 1;
    descriptor.startS = 0x58;
    descriptor.x = 60.0f;
    descriptor.y = 60.0f;
    descriptor.lifetime = 0;
    descriptor.frame = 0;
    descriptor.frameStep = 0;
    descriptor.startT = 0x58;
    descriptor.callback = 6;
    descriptor.image = &D_800918DC;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.scaleS = 0;
    descriptor.scaleT = 0;
    descriptor.flags = 0;
    descriptor.mode = 7;
    descriptor.material = 0x15;
    descriptor.blend = 1;
    descriptor.width = 0x51;
    descriptor.height = 0x51;
    if (overlayNodes[0] != 0) {
        effectNodeDestroy(overlayNodes[0]);
    }
    overlayNodes[0] = func_15169968(&descriptor);
    overlayRequest = 3;
}
void func_150B7560(void) {
    GameE4070Payload descriptor;

    if (overlayNodes[0] != 0) {
        effectNodeDestroy(overlayNodes[0]);
        overlayNodes[0] = 0;
    }
    descriptor.frameStep = 0x4D;
    descriptor.frameCount = 0xF;
    descriptor.lifetime = 0;
    descriptor.frame = 0;
    descriptor.startS = 0x58;
    descriptor.startT = 0x58;
    descriptor.callback = 0;
    descriptor.image = &D_800918DC;
    descriptor.scaleS = 0;
    descriptor.scaleT = 0;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    descriptor.blend = 1;
    descriptor.flags = 0;
    descriptor.width = 0x1000;
    descriptor.height = 0x1000;
    descriptor.x = 60.0f;
    descriptor.y = 60.0f;
    if (overlayNodes[3] != 0) {
        effectNodeDestroy(overlayNodes[3]);
    }
    overlayNodes[3] = func_15169968(&descriptor);
    overlayRequest = 3;
}
void func_150B76BC(s32 x, s32 slot);

void func_150B765C(void) {
    func_150B76BC(0x3C, 1);
    overlayRequest = 3;
}
void func_150B768C(void) {
    func_150B76BC(0xE6, 2);
    overlayRequest = 3;
}
extern u8 D_800918E8;

void func_150B76BC(s32 x, s32 slot) {
    GameE4070Payload descriptor;

    descriptor.x = x;
    descriptor.y = 170.0f;
    descriptor.frameCount = 1;
    descriptor.startS = 0x58;
    descriptor.lifetime = 0;
    descriptor.frame = 0;
    descriptor.frameStep = 0;
    descriptor.startT = 0x40;
    descriptor.callback = 6;
    descriptor.image = &D_800918E8;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.scaleS = 0;
    descriptor.scaleT = 0;
    descriptor.flags = 0;
    descriptor.mode = 7;
    descriptor.material = 0x15;
    descriptor.blend = 1;
    descriptor.width = 0x51;
    descriptor.height = 0x51;
    if (overlayNodes[slot] != 0) {
        effectNodeDestroy(overlayNodes[slot]);
    }
    overlayNodes[slot] = func_15169968(&descriptor);
}
extern u8 D_800918F4;
extern u8 D_80091900;

void func_150B77A8(void) {
    GameE4070Payload descriptor;

    if (overlayNodes[1] != 0) {
        effectNodeDestroy(overlayNodes[1]);
        overlayNodes[1] = 0;
    }
    descriptor.x = 60.0f;
    descriptor.y = 170.0f;
    descriptor.startS = 0x40;
    descriptor.startT = 0x40;
    descriptor.callback = 4;
    descriptor.image = &D_800918F4;
    descriptor.palette = &D_80091900;
    descriptor.lifetime = 0;
    descriptor.frame = 0;
    descriptor.frameStep = 0;
    descriptor.frameCount = 0;
    descriptor.scaleS = -0x800;
    descriptor.scaleT = 9;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.mode = 0xD;
    descriptor.material = 0x12;
    descriptor.blend = 2;
    descriptor.flags = 3;
    descriptor.width = 0x1000;
    descriptor.height = 0x1000;
    if (overlayNodes[4] != 0) {
        effectNodeDestroy(overlayNodes[4]);
    }
    overlayNodes[4] = func_15169968(&descriptor);
    descriptor.scaleS = 0;
    descriptor.scaleT = 0;
    descriptor.startS = 0x58;
    descriptor.startT = 0x40;
    descriptor.callback = 0;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    descriptor.image = &D_800918E8;
    descriptor.blend = 1;
    if (overlayNodes[8] != 0) {
        effectNodeDestroy(overlayNodes[8]);
    }
    overlayNodes[8] = func_15169968(&descriptor);
    overlayRequest = 3;
}
extern u8 D_8009190C;

void func_150B791C(void) {
    GameE4070Payload descriptor;

    if (overlayNodes[2] != 0) {
        effectNodeDestroy(overlayNodes[2]);
        overlayNodes[2] = 0;
    }
    descriptor.x = 230.0f;
    descriptor.frameCount = 3;
    descriptor.startS = 0x40;
    descriptor.startT = 0x10;
    descriptor.callback = 5;
    descriptor.scaleS = 0;
    descriptor.scaleT = 0;
    descriptor.lifetime = 0;
    descriptor.frame = 0;
    descriptor.frameStep = 0;
    descriptor.image = &D_8009190C;
    descriptor.y = 150.0f;
    descriptor.u.march.targetY = (s32)descriptor.y;
    descriptor.palette = 0;
    descriptor.u.march.targetPhase = 0;
    descriptor.u.march.cycles = 0;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0x80;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    descriptor.blend = 1;
    descriptor.flags = 0;
    descriptor.width = 0x1000;
    descriptor.height = 0x1000;
    if (overlayNodes[5] != 0) {
        effectNodeDestroy(overlayNodes[5]);
    }
    overlayNodes[5] = func_15169968(&descriptor);
    descriptor.frame = 0x100;
    descriptor.u.march.targetPhase = 0x100;
    descriptor.y = 170.0f;
    descriptor.u.march.targetY = (s32)descriptor.y;
    descriptor.alpha = 0xFF;
    /* Slots 6 and 7 are tested but slot 5 is destroyed (target: a0 = the slot 5 node at 0xE98 and 0xEE4). */
    if (overlayNodes[6] != 0) {
        effectNodeDestroy(overlayNodes[5]);
    }
    overlayNodes[6] = func_15169968(&descriptor);
    descriptor.frame = 0x200;
    descriptor.u.march.targetPhase = 0x200;
    descriptor.y = 190.0f;
    descriptor.u.march.targetY = (s32)descriptor.y;
    descriptor.alpha = 0x80;
    if (overlayNodes[7] != 0) {
        effectNodeDestroy(overlayNodes[5]);
    }
    overlayNodes[7] = func_15169968(&descriptor);
    descriptor.lifetime = 0;
    descriptor.frame = 0;
    descriptor.frameStep = 0;
    descriptor.frameCount = 0;
    descriptor.startS = 0x58;
    descriptor.startT = 0x40;
    descriptor.alpha = 0xFF;
    descriptor.callback = 0;
    descriptor.image = &D_800918E8;
    descriptor.x = 230.0f;
    descriptor.y = 170.0f;
    if (overlayNodes[9] != 0) {
        effectNodeDestroy(overlayNodes[9]);
    }
    overlayNodes[9] = func_15169968(&descriptor);
    overlayRequest = 3;
}
