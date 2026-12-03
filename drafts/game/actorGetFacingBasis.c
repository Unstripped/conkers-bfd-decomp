// actorGetFacingBasis (src/game/game_16EE20.c): stage 4: full=56 text=53 reloc=0 shape=7 (from 65/63/0/17); frame 0x40, 141 insns. D8AC levers: (1) a separate 'u8 kind = arg0->kind;' (not the s16 pitchUnits) gives the target's 'bnel t1(0x96),v1' operand order; (2) a block scope opened right after 'pitch = ...;' declaring yawRadians/pitchRadians (same slots 0x24/0x20) moves the 2000.0f 'lui a1' into the entry block as in the target (only together with volatile pitch; with plain pitch + do{}while(0) after the assignment it also lands at entry, full=42 but 140 insns). Remaining (rule): target pitch is a uopt candidate coloured f2 whose live range is split between its definition node and its use node (swc1 f2,0x38 / lwc1 f2,0x38, one reload feeding mfc1 a2 and the mul) - every spelling tried forwards it (plain/array/(f32*)& store/nested assignment) or reloads per use (volatile); a node boundary alone (do{}while(0), if(0){}, label) does not split it. FP temp names after that block follow from it. shiftedPitch/radius still volatile (FAKE) to stay out of f20. Permuter 600 s -j 2 from the draft: best 1277 is a semantic change (passes pitchRadians), no usable hint.
typedef struct {
    u8 pad0[0x12];
    s16 rotation;
    u8 pad14[0x69];
    u8 active;
    u8 pad7E[2];
    s16 yaw;
    s16 pitch;
} Game145740Node;

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x75];
    u16 yaw;
    u8 pad7C[0x155];
    s8 pitch;
    u8 pad1D2[0x14A];
    Game145740Node *node;
} Game145740Actor;

void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
extern f32 D_800A56B4;
extern f32 D_800A56B8;

void actorGetFacingBasis(Game145740Actor *arg0, Vec3f *arg1,
                   Vec3f *arg2, Vec3f *arg3, f32 arg4) {
    s16 yaw;
    volatile f32 pitch; // FAKE: target stores pitch and reloads it once (uopt split range f2); volatile gives a load per use
    volatile f32 shiftedPitch; // FAKE: keeps it out of f20
    volatile f32 radius; // FAKE: keeps it out of f20
    u8 kind;
    s16 pitchUnits;
    Game145740Node *node;

    kind = arg0->kind;
    if (kind == 0x96 && (node = arg0->node)->active != 0) {
        yaw = arg0->yaw + node->yaw;
    } else {
        node = arg0->node;
        if (node != 0) {
            yaw = arg0->yaw - node->rotation;
        } else {
            yaw = arg0->yaw;
        }
    }
    if (kind == 0x96 && node->active != 0) {
        pitchUnits = node->pitch + 0x400;
    } else {
        pitchUnits = arg0->pitch * 200;
    }
    pitch = pitchUnits * 0.0054931640625f;
    {
        f32 yawRadians;
        f32 pitchRadians;

        pitchRadians = pitch * D_800A56B4;
        func_1505A184(yaw, 2000.0f, pitch, &arg1->x, &arg1->z, &arg1->y);
        if (arg2 != 0) {
            arg2->y = func_15047C00(pitchRadians) * 1000.0f;
            radius = func_15047D60(pitchRadians) * 1000.0f;
            yawRadians = yaw * D_800A56B8;
            arg2->x = func_15047C00(yawRadians) * radius;
            arg2->z = func_15047D60(yawRadians) * -radius;
            if (arg3 != 0) {
                shiftedPitch = pitchRadians + arg4;
                arg3->y = func_15047C00(shiftedPitch) * 1000.0f;
                radius = func_15047D60(shiftedPitch) * 1000.0f;
                arg3->x = func_15047C00(yawRadians) * radius;
                arg3->z = func_15047D60(yawRadians) * -radius;
            }
        }
    }
}
