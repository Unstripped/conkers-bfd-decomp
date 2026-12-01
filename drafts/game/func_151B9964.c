// func_151B9964 (src/game/game_1E6B40.c): stage 3: full=46 text=46 reloc=0 shape=1 (179 vs 180 insns, D6L body kept). D6Q diagnosis: uopt DOES keep 'X = ILOD; X = (s16)X' as 'str a0<-v1; str a0<-cvtl(a0)' (has_ilod blocks input substitution); the missing 'move a0,v1' is deleted by as1's block-local move forwarding (as1probe try: inserting label/bnext before the sll keeps it, loc/alias/live/noop do not) -> target has an as1 block boundary between move and sll. Natural lead: 'y = arg0->y; X = arg0->packed;' at the end of BOTH arms (no label) keeps the move at frame 0x70 (v99f q1: 181 insns, arm1 not tail-merged because its X loads directly, height stored at def). Label FAKE at the join + X reused for the randomU32 results (v99h g5/g1/g7, fdiff 610) reproduces arm1 'lw v1; b join' and the sh-in-jal-slot shape but swaps v0/v1 (y must be v0, ILOD v1). Variants: .scratch/D6Q/v99[a-h].txt
typedef struct Game1E6B40Pulse {
    u8 pad0;
    u8 kind;
    u8 pad2[0xA];
    u8 owner;
    u8 padD[7];
    s32 packed;
    s32 mode;
    u8 pad1C[4];
    s16 x, y, z;
    u8 pad26[4];
    s16 decay;
    u8 pad2C[4];
    s16 fall;
    u8 pad32[2];
    s16 scaleX, scaleZ, contact;
    u8 pad3A;
    u8 phase;
    u8 pad3C[3];
    u8 alpha;
} Game1E6B40Pulse;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15171D4C(f32, f32, f32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32);
extern s32 frameTicks;
extern f32 D_800AA584, D_800AA588, D_800AA58C;

void func_151B9964(Game1E6B40Pulse *arg0) {
    s32 target;
    s32 value;
    s32 rand1;
    s32 rand2;
    f32 decay;
    s16 height;
    s32 y;
    s32 mode;
    u8 phase;
    s32 packed;

    mode = arg0->mode;
    if (mode == 1) {
        phase = arg0->phase;
        phase = phase + frameTicks * 4 + frameTicks * 2;
        arg0->phase = phase;
        arg0->decay = arg0->decay * D_800AA584;
        decay = arg0->decay;
        arg0->scaleX = (func_15048A40(phase) + 3.0f) * decay * D_800AA588;
        arg0->scaleZ = (func_150489B0(phase) + 3.0f) * decay * D_800AA58C;
    } else {
        target = arg0->packed >> 16;
        if (target != arg0->scaleX) {
            value = arg0->scaleX - frameTicks * 4;
            if (value < target) {
                value = target;
            }
            arg0->scaleZ = value;
            arg0->scaleX = value;
        }
    }
    height = arg0->packed;
    if (height >= arg0->y) {
        arg0->contact = 0;
        if (mode == 0) {
            if ((s32)(randomU32() & 0xFF) < 0x40) {
                func_15171D4C(arg0->x, height, arg0->z, 0xA, 0, 0x13, 0.0f, 0, 0x32, 0xF, 0x100, 0,
                    arg0->owner, arg0->kind);
            }
            if ((s32)(randomU32() & 0xFF) < 0xF) {
                randomU32();
                func_10010F88(0x70, 0x1388, 0, 0, 0, arg0->x, height, arg0->z, 0x1F4, 0x7D0);
            }
        }
    } else {
        value = arg0->y - height;
        if (arg0->fall < 0 && value < 0x40) {
            arg0->alpha = value * 4;
        }
    }
}
