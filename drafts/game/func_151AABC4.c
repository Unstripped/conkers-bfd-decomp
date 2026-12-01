// func_151AABC4 (src/game/game_1D6E80.c): stage 6: full=2 text=2 reloc=0 shape=2; registers/frame exact. Conker body reordered (struct copy first, value2C/2E before alpha, color store before value40/44/46) plus packet declared in a nested { } scope after func_151DBCBC (as1 .bgnb barrier keeps addiu a1,sp,0x34 before the copy source). Remaining: sh t6,0x5a(sp) (value2E=3) scheduled one slot early (before lui at,%hi(D_800A8FDC) instead of after). as1probe scan: 0 single edits improve; line joins/chains of value2C/value2E tried; .loc pair-deletion search not finished.
typedef struct Game1D6E80ImpactPacket {
    s16 type;
    s16 alpha;
    s16 angle;
    s16 variant;
    Vec3f position;
    f32 scale;
    f32 value18;
    f32 value1C;
    f32 value20;
    f32 value24;
    f32 value28;
    s16 value2C;
    s16 value2E;
    s16 value30;
    s16 value32;
    s16 value34;
    s16 value36;
    s16 value38;
    s16 value3A;
    u8 color;
    u8 pad3D[3];
    f32 value40;
    s16 value44;
    s16 value46;
    s32 value48;
} Game1D6E80ImpactPacket;

typedef struct Game1D6E80ImpactHit {
    f32 height;
    u8 geometry[0x20];
} Game1D6E80ImpactHit;

void particleBurstEmit(s16 *, void *, s32, s32, s32);
u8 func_151D8E20(void);
s32 func_1504697C(void *, u16, f32, void *);
void collisionHitFromState(void *, void *);
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
extern u8 D_800A8F70[];
extern f32 D_800A8FCC;
extern f32 D_800A8FD0;
extern f32 D_800A8FD4;
extern f32 D_800A8FD8;
extern f32 D_800A8FDC;

void func_151AABC4(u8 *arg0, s32 arg1) {
    Vec3f joint;
    Game1D6E80ImpactHit hit;
    f32 height;
    Vec3f query;
    u8 color;
    Vec3f position;

    if (arg0 != 0 && *(s32 *)(arg0 + 0x1D4) != 0) {
        color = func_151D8E20();
        matrixGetTranslation(*(s32 *)(arg0 + 0x1D4), D_800A8F70[(u8)arg1], &joint);
        collisionHitFromState(&hit, arg0);
        query.x = joint.x;
        height = joint.y + 50.0f;
        query.y = height;
        query.z = joint.z;
        if (func_1504697C(&query, 0, height - 100.0f, &hit) != 0) {
            position.x = joint.x;
            position.y = hit.height;
            position.z = joint.z;
            func_151DBCBC(color, 40.0f, 150, (s32)hit.geometry, &position.x, 255, 1);
            {
                Game1D6E80ImpactPacket packet;

                packet.position = position;
                packet.value2C = 3;
                packet.value2E = 3;
                packet.scale = 2.5f;
                packet.alpha = 255;
                packet.angle = -64;
                packet.variant = 26;
                packet.type = 0;
                packet.value30 = 3;
                packet.value32 = 1;
                packet.value34 = 30;
                packet.value36 = 20;
                packet.value38 = 155;
                packet.value3A = 100;
                packet.value18 = D_800A8FCC;
                packet.value1C = D_800A8FD0;
                packet.value20 = D_800A8FD4;
                packet.value24 = D_800A8FD8;
                packet.value28 = D_800A8FDC;
                packet.color = color;
                packet.value40 = 0.0f;
                packet.value44 = 16;
                packet.value46 = 15;
                packet.value48 = 0;
                particleBurstEmit(&packet.type, &packet.position, (s32)&hit, 255, 1);
            }
        }
    }
}
