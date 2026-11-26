// func_1519897C (src/game/effects/characterflamethrower.c): stage 3: full=65 text=65 reloc=0 shape=19 (FxCfSmall2 rework; was full=97): frame 0xD0 vs 0xC8, every stack offset +4/+8. Instruction stream otherwise equal (185 insns; FP regs radius f0/dx f2/dy f12/dz f14; hoisted s3=&position s4=36 s5=5 s6=&D_800DDE80 s7=9 s8=4). Left: (1) layout: target = 20 declared words + 2 spilltemps, mine 20 + 3 (dx/dy/dz usub expr candidates are 3 coloured isops); (2) points needs a stack home (one-element array here = FAKE; a plain local wins s3 at adjsave 166.83 vs the constants 166.67; volatile also works but reloads the address); (3) entry order: target loads arg0->points and arg0->state back to back before the lui/lwr; control is a1 in target, v0 here. Needed to get here: prototype func_15183ACC(u8) (u8 param removes the hoisted-5 reuse so the call arg is li a0,5), radius assigned before dx/dy/dz (f0), no dx/dy/dz reassign after the call (cast node fields straight into func_1510F8D8 args), position copy as one struct statement, unused point local as pad.
typedef struct CharacterFlamethrowerGroups {
    u8 ids[3];
} CharacterFlamethrowerGroups;

extern CharacterFlamethrowerGroups D_8008F8A0;
extern u8 D_800DCE50[];
extern s8 D_800DD190;
extern void *D_800DD198[];
extern u8 D_800DDE80[];
void func_15183ACC(u8);
s32 func_1510F8D8(s32, s32, s32, s32 *);

typedef struct FxCfSmall2Point {
    Vec3f position;
    u8 padC[0xC];
    f32 radius;
    u8 pad1C[8];
} FxCfSmall2Point;

s32 func_1519897C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerIdentity *owner;
    FxCfSmall2Point *points[1]; // FAKE: one-element array keeps points in its stack home (a plain local would win an s-register ahead of the hoisted constants)
    void *control;
    void *node;
    void **slot;
    s32 index;
    s32 depth;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;
    FxCfSmall2Point *point; // FAKE: unused local, pads the frame by one word to reach the target's local layout
    CharacterFlamethrowerGroups groups;
    Vec3f position;
    u8 *group;

    points[0] = arg0->points;
    groups = D_8008F8A0;
    owner = arg0->state->identity;
    control = *(void **)((u8 *)owner + 0x31C);
    if (control == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)control + 0x58) != 1) {
        *(u16 *)((u8 *)owner + 0x2F8) &= 0xFEFF;
        return 0;
    }
    group = groups.ids;
    do {
        control = *(void **)(D_800DCE50 + *group * 4);
        node = control;
        if (control != 0) {
            index = arg0->point_end;
            depth = D_800DD190 + 1;
            D_800DD190 = depth;
            if (control != 0) {
                slot = &D_800DD198[(s8)depth];
                do {
                    *slot = *(void **)((u8 *)node + 8);
                    x = *(f32 *)((u8 *)node + 0x98);
                    y = *(f32 *)((u8 *)node + 0x9C);
                    z = *(f32 *)((u8 *)node + 0xA0);
                    if (index != arg0->point_index) {
                        do {
                            index--;
                            if (index < 0) {
                                index = arg0->point_capacity - 1;
                            }
                            position = points[0][index].position;
                            radius = points[0][index].radius;
                            dx = position.x - x;
                            dy = position.y - y;
                            dz = position.z - z;
                            if (dx * dx + dy * dy + dz * dz < radius * radius + 900.0f) {
                                func_15183ACC(5);
                                func_15168B10((s32)node, 0x18);
                                *(s8 *)((u8 *)node + 0xED) = 5;
                                *(s32 *)((u8 *)node + 0x94) = *(s32 *)(D_800DDE80 + 0x6C);
                                *(s16 *)((u8 *)node + 0x92) = 9;
                                *(f32 *)((u8 *)node + 0xB8) = 40.0f;
                                *(f32 *)((u8 *)node + 0xA8) = 40.0f;
                                *(f32 *)((u8 *)node + 0xB4) = 0.0f;
                                depth = func_1510F8D8((s32) * (f32 *)((u8 *)node + 0x98), (s32) * (f32 *)((u8 *)node + 0x9C), (s32) * (f32 *)((u8 *)node + 0xA0), 0);
                                *(s8 *)((u8 *)node + 0x91) = 4;
                                *(f32 *)((u8 *)node + 0xC8) = (f32)depth;
                            }
                        } while (index != arg0->point_index);
                        slot = &D_800DD198[D_800DD190];
                    }
                    node = *slot;
                } while (node != 0);
            }
            D_800DD190--;
        }
        group++;
    } while (group != groups.ids + 3);
    return 1;
}
