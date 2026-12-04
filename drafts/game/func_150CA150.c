// func_150CA150 (src/game/game_F5D80.c): stage 6: full=6 text=0 reloc=6 shape=6; text-identical, reloc-only = own literals 21.800001f/43.2f/8e-05f at D_800A05A0/A4/A8 (object .rodata 41AE6667 422CCCCD 38A7C5AC + 4 pad: split range off 0 size 0xC at 0x800A05A0). Needs func_1513C5B0 params void * (definition in game_169510.c retyped void * with (s32) casts into func_1513C350: TEXT OK; callers game_2062D0/game_3C740 passing &packet: OK). One FAKE typedef block barrier (.bgnb after the coloured literal load). Copy .scratch/D9AB/game_F5D80.c (base a95983a0).
typedef struct D9ABRadialDesc {
    Vec3f position;
    u8 flags;
    s8 checkCallback;
    u8 pad0E[2];
    f32 speed;
    s32 count;
    s16 remaining;
    s16 growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 pad22[2];
    f32 shrinkRate;
    f32 emissionRate;
    s8 emitCallback;
    s8 updateCallback;
    u8 pad2E[2];
    f32 size;
    f32 radius;
    f32 spacing;
    s16 duration;
    u8 pad3E[2];
} D9ABRadialDesc;

typedef struct D9ABQuad {
    s32 flags;
    s16 texture;
    s8 kind;
    u8 pad07;
    s32 field08;
    s32 field0C;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[0x14];
} D9ABQuad;

typedef struct D9ABVertexColor {
    s16 r;
    s16 g;
    s16 b;
    s16 a;
    s16 pad;
} D9ABVertexColor;

void collisionHitFromState(Game71820Hit *, void *);
s32 collisionFindGround(Vec3f *, u16, f32, Game71820Hit *);
void func_1512D748(void *, s32, s32);
void func_15193CA0(struct127 *, u8, u8, s32);
void func_151942B0(s32, s32, s32);
void *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void func_150CA930(f32 *);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
extern s32 D_800BE9E8;
extern u16 actorMatrixCapacity;

void func_150CA150(u8 *actor) {
    Vec3f pos;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    Game71820Hit hit;
    u8 grounded;
    D9ABRadialDesc desc;
    D9ABQuad quad;
    u32 *cursor;
    u32 *end;
    f32 size;
    u8 angle;
    f32 sinB;
    f32 sinA;
    u32 checksum;
    f32 width;
    D9ABVertexColor colors[4];
    s16 count;
    u8 color[3];

    grounded = 0;
    if (actor != NULL) {
        collisionHitFromState(&hit, actor);
        func_1512D748(&cameras[D_800BE9E8], 7, 1);
        pos.x = *(f32 *)(actor + 0x14);
        pos.y = *(f32 *)(actor + 0x18) + 100.0f;
        pos.z = *(f32 *)(actor + 0x1C);
        if (collisionFindGround(&pos, 0, *(f32 *)(actor + 0x18) - 300.0f, &hit) != 0) {
            grounded = 1;
            pos.y = hit.height;
        } else {
            pos.y = *(f32 *)(actor + 0x180);
        }
        end = (u32 *)func_151942B0;
        cursor = (u32 *)func_15193CA0;
        checksum = 0;
        for (; cursor < end; cursor++) {
            checksum ^= ~*cursor;
        }
        if (checksum != 0x79844C6B) {
            actorMatrixCapacity = 0;
        }
        func_150CCD90(pos.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
        func_151D5404(&pos, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
        {
            typedef s32 D9ABDescScope; // FAKE: storage-free block declaration; its .bgnb is the as1 block boundary after the desc literal load
            desc.position = pos;
            desc.flags = 1;
            desc.checkCallback = -1;
            desc.speed = 43.2f;
            desc.count = 13;
            desc.remaining = 101;
            desc.growUntil = 88;
            desc.growRate = 21.800001f / (desc.remaining - desc.growUntil);
            desc.shrinkFrom = 19;
            desc.shrinkRate = 21.800001f / desc.shrinkFrom;
            desc.emissionRate = 8e-05f;
            desc.emitCallback = 1;
            desc.updateCallback = 0;
            func_150C88D0((GameF5D80RadialDesc *)&desc, 0, 0xFF, 1);
            if (grounded) {
                angle = -0x40 - (*(u16 *)(actor + 0x7A) >> 8);
                sinA = byteAngleSin(angle);
                sinB = byteAngleSin(angle - 0x40);
                size = width = (randomUnitFloat() * 96.0f + 352.0f) * 0.5f;
                quad.flags = 0x701;
                randomU32(); /* result unused */
                quad.texture = 0x408;
                quad.field08 = 0;
                quad.field0C = 0;
                quad.field10 = randomU32() % 41U + 180;
                quad.field11 = 0xFF;
                quad.field12 = 0xFF;
                quad.field13 = 0xFF;
                quad.field14 = 0xFF;
                quad.field15 = 0xFF;
                quad.field18 = 0x260001;
                quad.field16 = 0;
                quad.field17 = 6;
                colors[0].r = r;
                colors[0].g = g;
                colors[0].b = b;
                colors[0].a = 0xFF;
                colors[0].pad = 0;
                colors[1].r = r;
                colors[1].g = g;
                colors[1].b = b;
                colors[1].a = 0xFF;
                colors[1].pad = 0;
                colors[2].r = r;
                colors[2].g = g;
                colors[2].b = b;
                colors[2].a = 0xFF;
                colors[2].pad = 0;
                colors[3].r = r;
                colors[3].g = g;
                colors[3].b = b;
                colors[3].a = 0xFF;
                colors[3].pad = 0;
                quad.kind = 0x51;
                func_1513C5B0(&quad, colors, 0xC, 0, size * sinA + pos.x - size * sinB, pos.y + 10.0f, size * sinA + pos.z + size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                quad.kind = 0x52;
                func_1513C5B0(&quad, colors, 0xC, 0, size * sinA + pos.x - -1.0f * size * sinB, pos.y + 10.0f, -1.0f * size * sinA + pos.z + size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                quad.kind = 0x53;
                func_1513C5B0(&quad, colors, 0xC, 0, -1.0f * size * sinA + pos.x - size * sinB, pos.y + 10.0f, size * sinA + pos.z + -1.0f * size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                quad.kind = 0x54;
                func_1513C5B0(&quad, colors, 0xC, 0, -1.0f * size * sinA + pos.x - -1.0f * size * sinB, pos.y + 10.0f, -1.0f * size * sinA + pos.z + -1.0f * size * sinB, width, width, angle, 0, 0, 0xFF, 0);
                func_150CA930(&pos.x);
                count = randomU32() % 21U + 10;
                color[0] = r;
                color[1] = g;
                color[2] = b;
                func_1514C678(pos.x, pos.y, pos.z, randomUnitFloat() * 81.0f + 150.0f, 0, 0xFF, count, 0x14, 0, 0.0f, (s32)color, 0xFF);
            }
        }
    }
}
