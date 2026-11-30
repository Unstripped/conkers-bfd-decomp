// func_1508F0D4 (src/game/game_BC510.c): stage 6: full=27 text=9 reloc=18 shape=18 (same insn count, frame 0x48); only text diff: the D_800D2457 copy (split CSE piece: move/beq/slt/lbu/subu, 5 sites) gets a0 where the target has a1; relocs = own literals (0.85f DD04, -0.1f DD08, 0.01f DD0C, 0.1f DD10, 0.03f DD14+DD18 from one 0.03f in a 6-trip loop uopt unrolls 2+4) and D_800D2414 spelled D_800D2410[1]. Levers: decl order i,j,lifetime,speed,count,node,link (frame/spill homes); 'lifetime = b4; lifetime -= frameTicks;' with <=0 arm first; speed reused in fade loop (f0); fade loop index j; while (D_800CC49A != D_800D2457). Next: why a0 is forbidden for the D_800D2457 piece (trace in .scratch/D5F/trF0_5.txt)
typedef struct GameBC510Node {
    u8 pad0[0x80];
    struct GameBC510Node *next;
    f32 field84[3];
    f32 field90[3];
    f32 field9C[3];
    f32 fieldA8[3];
    u8 fieldB4;
    u8 padB5[3];
} GameBC510Node;

extern u8 D_800D2456;
extern GameBC510Node *D_800D245C;
extern f32 D_800D2890[];
void func_100043B4(void *, s32);
void func_10010F30(s32, s32, s32, s32, s32);
void func_1508F7BC(void);
void func_1508F9C4(void);
extern u8 D_800D2457;
extern u8 D_800CC49A;
extern s32 D_800D2444;
extern s16 D_8009DCB4;
extern s16 D_8009DCBA;
extern f32 D_800D2428;
extern f32 D_800D2410[];
extern f32 D_800D2438[];
extern s32 frameTicks;

void func_1508F0D4(void) {
    s32 i;
    s32 j;
    s32 lifetime;
    f32 speed;
    s32 count;
    GameBC510Node *node;
    GameBC510Node **link;

    link = &D_800D245C;
    node = D_800D245C;
    while (node != NULL) {
        node->field90[1] -= 5.0f;
        node->field84[0] += node->field90[0];
        node->field84[1] += node->field90[1];
        node->field84[2] += node->field90[2];
        node->field9C[0] += node->fieldA8[0];
        node->field9C[1] += node->fieldA8[1];
        node->field9C[2] += node->fieldA8[2];
        lifetime = node->fieldB4;
        lifetime -= frameTicks;
        if (lifetime <= 0) {
            *link = node->next;
            func_100043B4(node, 3);
        } else {
            node->fieldB4 = lifetime;
            link = &node->next;
        }
        node = node->next;
    }
    if (D_800CC49A < D_800D2457) {
        D_800D2444 = 240;
        while (D_800CC49A != D_800D2457) {
            D_800D2457--;
            if (D_800D2428 == (f32)D_8009DCBA) {
                func_1508F7BC();
            }
        }
        func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
    } else if (D_800D2457 < D_800CC49A) {
        D_800D2444 = 240;
        while (D_800CC49A != D_800D2457) {
            D_800D2457++;
            if (D_800D2428 == (f32)D_8009DCBA) {
                func_1508F9C4();
            }
        }
    }
    if (D_800D2444 != 0) {
        if (D_800D2428 == (f32)D_8009DCBA) {
            D_800D2444 -= frameTicks;
            if (D_800D2444 <= 0) {
                D_800D2444 = 0;
            }
            for (i = 0; i < 3; i += 2) {
                for (j = 0; j < frameTicks; j++) {
                    D_800D2890[i] += D_800D2438[i] * -0.1f;
                    D_800D2890[i] *= 0.85f;
                    D_800D2438[i] += D_800D2890[i] * frameTicks;
                }
            }
        } else if (D_800D2457 < D_800D2456) {
            count = D_800D2456 - D_800D2457;
            D_800D2428 += 50.0f * frameTicks;
            if ((f32)D_8009DCBA <= D_800D2428) {
                D_800D2428 = (f32)D_8009DCBA;
                for (j = 0; j < count; j++) {
                    func_1508F7BC();
                }
                func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
            }
        } else {
            count = D_800D2457 - D_800D2456;
            D_800D2428 += 50.0f * frameTicks;
            if ((f32)D_8009DCBA <= D_800D2428) {
                D_800D2428 = (f32)D_8009DCBA;
                for (j = 0; j < count; j++) {
                    func_1508F9C4();
                }
            }
        }
    } else if (D_800D2428 != (f32)D_8009DCB4) {
        speed = ((f32)D_8009DCBA - D_800D2428) * 0.1f;
        if (speed < 0.01f) {
            speed = 0.01f;
        }
        D_800D2428 -= speed * frameTicks;
        if (D_800D2428 < (f32)D_8009DCB4) {
            D_800D2428 = (f32)D_8009DCB4;
        }
    }
    for (j = 0; j < 6; j++) {
        if (D_800D2410[j] != 1.0f) {
            speed = frameTicks * 0.03f;
            D_800D2410[j] += speed;
            if (D_800D2410[j] > 1.0f) {
                D_800D2410[j] = 1.0f;
            }
        }
    }
}
