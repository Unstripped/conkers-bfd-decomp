// func_150B6E3C (src/game/game_E4070.c): stage 6: full=27 text=27 reloc=0 shape=2; same size; int regs match after 'phase != target_phase' and 'opacity = effect->opacity; opacity += frameTicks * 8;'. Remaining: FP colouring y f0/ucvt f2/abs f12 vs target y f2/ucvt f12/abs f0 (constants then f2 vs f0) plus later t-ring shift. Unconstrained colouring in candidate-bit order (y first); tried named diff local first/last, ABS (x)<0 forms, reversed compare, comma diff: no change or worse.
extern s32 frameTicks;
/* The effect allocator reserves 0x4C bytes and copies its 0x3C-byte payload at +0x10. */
typedef struct {
    u8 unknown00[0x10];
    void *resource;
    u8 unknown14[4];
    s32 target_phase;
    s32 target_y;
    s32 cycles;
    s16 lifetime;
    s16 phase;
    u8 unknown28[4];
    f32 x;
    f32 y;
    u8 unknown34[8];
    s16 width;
    s16 height;
    s8 callback;
    u8 frame_count;
    u8 unknown42[3];
    u8 opacity;
    u8 unknown46[6];
} GameE4070Effect;

extern u8 D_80091918;

void func_150B6E3C(GameE4070Effect *effect) {
    s32 distance;
    s32 opacity;

    if (effect->cycles == 0 || effect->phase != effect->target_phase ||
        (effect->y < (f32)effect->target_y ?
            -(effect->y - (f32)effect->target_y) :
            effect->y - (f32)effect->target_y) > (f32)(frameTicks * 3)) {
        effect->y -= (f32)(frameTicks * 3);
        if (effect->y <= 140.0f) {
            effect->phase += 0x100;
            if (effect->phase >= (effect->frame_count << 8)) {
                effect->phase = 0;
            }
            effect->y = 200.0f - (140.0f - effect->y);
        }
        if (effect->y < 170.0f) {
            distance = (s32)-(effect->y - 170.0f);
        } else {
            distance = (s32)(effect->y - 170.0f);
        }
        opacity = 0xFF - distance * 8;
        if (opacity < 0) {
            opacity = 0;
        }
        effect->opacity = opacity;
    } else {
        effect->y = (f32)effect->target_y;
        if (effect->target_y == 170) {
            opacity = effect->opacity;
            opacity += frameTicks * 8;
            if (opacity >= 0x100) {
                opacity = 0;
                effect->cycles++;
                if (effect->cycles == 3) {
                    effect->resource = &D_80091918;
                    effect->callback = 8;
                    effect->opacity = 0xFF;
                    effect->width = 0x80;
                    effect->height = 0x10;
                    effect->phase = 0;
                    effect->target_phase = 0;
                    return;
                }
            }
            effect->opacity = opacity;
        } else {
            if (effect->y < 170.0f) {
                distance = (s32)-(effect->y - 170.0f);
            } else {
                distance = (s32)(effect->y - 170.0f);
            }
            opacity = 0xFF - distance * 9;
            if (opacity < 0) {
                opacity = 0;
            }
            effect->opacity = opacity;
        }
    }
}
