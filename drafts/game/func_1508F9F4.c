// func_1508F9F4 (src/game/game_BC510.c): stage 6: full=63 text=63 reloc=0 shape=12 (224 insns, frame 0x50, s0-s7 set match); indexed for over ((GameBC510Entry *)D_800D2460)[i]; value var for top/state2/case1 with split 'v = field; v -= frameTicks'; top test 'if (D_800D24C0 - frameTicks < 0)' (permuter hint) puts &actors lda in the entry block; accel copy in timer + re-read E.acceleration; case 2 x before phase with func() left of radius. Remaining: D_800D24C0 load a0 vs v0, as1 hoists case-0 'lw enabled' into the beqz slot (li at,1 moved to loop head), case 2 j/timer v0/v1 swap (j adjsave 103 > timer), accel CSE a0 vs a2, y not in a0, ring temps
typedef struct GameBC510Entry {
    s16 x;
    s16 y;
    s16 originX;
    s16 size;
    s16 radius;
    s16 timer;
    u8 acceleration;
    u8 state;
    u8 angle;
    u8 phase;
} GameBC510Entry;

extern u8 D_800D2460[][0x10];
extern s32 D_800D24C0;
extern u8 actors[];
extern s32 frameTicks;

#define D5F_ENTRY(i) (((GameBC510Entry *)D_800D2460)[i])

void func_1508F9F4(void) {
    s32 i;
    s32 timer;
    s32 enabled;
    s32 value;
    s32 duration;
    s32 j;
    s32 step;
    f32 wave;

    if (D_800D24C0 != 0) {
        value = D_800D24C0 - frameTicks;
        if (D_800D24C0 - frameTicks < 0) value = 0;
        D_800D24C0 = value;
    }
    if (actors[0xAD] != 0) {
        value = *(u16 *)(actors + 0xB2);
    } else {
        value = 0;
    }
    /* The original leaves enabled and duration unset on some paths. */
    if (value >= 0x5B) {
        duration = value / 240;
        if (duration >= 7) duration = 6;
        duration = 6 - duration;
        duration *= 9;
        if (duration == 0) enabled = 0;
    } else {
        enabled = 0;
    }
    for (i = 0; i < 6; i++) {
        if (D5F_ENTRY(i).state == 2) {
            value = D5F_ENTRY(i).timer;
            value -= frameTicks;
            if (value <= 0) {
                value = 6;
                D5F_ENTRY(i).state = 3;
            }
            D5F_ENTRY(i).timer = value;
        }
        switch (D5F_ENTRY(i).state) {
        case 0:
            if (enabled != 0 && D_800D24C0 == 0) {
                D_800D24C0 = 10;
                D5F_ENTRY(i).state = 1;
                D5F_ENTRY(i).x = 0xFC;
                D5F_ENTRY(i).y = 0x60;
                D5F_ENTRY(i).size = 0;
                D5F_ENTRY(i).acceleration = 0;
                value = randomU32();
                D5F_ENTRY(i).angle = value;
                D5F_ENTRY(i).radius = 0x500;
                D5F_ENTRY(i).originX = 0xFC - ((s32)((f32)D5F_ENTRY(i).radius * func_15048A40(value)) >> 8);
                D5F_ENTRY(i).phase = 0;
                D5F_ENTRY(i).timer = duration;
            }
            break;
        case 1:
            value = D5F_ENTRY(i).size;
            value += frameTicks * 200;
            if (value >= 0x666) {
                D5F_ENTRY(i).state = 2;
                value = 0x666;
            }
            D5F_ENTRY(i).size = value;
            break;
        case 2:
            step = frameTicks;
            timer = D5F_ENTRY(i).acceleration;
            j = 0;
            if (timer < 0x20) {
                timer += step;
                if (timer >= 0x21) timer = 0x20;
                D5F_ENTRY(i).acceleration = timer;
            }
            D5F_ENTRY(i).y -= (step * D5F_ENTRY(i).acceleration) >> 4;
            timer = D5F_ENTRY(i).size;
            if (step > 0) {
                do {
                    j++;
                    timer = (timer * 0x104) >> 8;
                } while (j < step);
            }
            D5F_ENTRY(i).size = timer;
            D5F_ENTRY(i).angle += step * 5;
            D5F_ENTRY(i).radius += step * 30;
            D5F_ENTRY(i).x = ((s32)(func_15048A40(D5F_ENTRY(i).angle) * (f32)D5F_ENTRY(i).radius) >> 8) + D5F_ENTRY(i).originX;
            D5F_ENTRY(i).phase += frameTicks * 10;
            break;
        case 3:
            if (D5F_ENTRY(i).timer == 0) D5F_ENTRY(i).state = 0;
            break;
        }
    }
}
