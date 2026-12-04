// func_150CBF80 (src/game/game_F9430.c): stage 6: full=2 text=0 reloc=2 shape=2; TEXT-MATCHED in D9Q copy with literals 13.900001f (D_800A06C4) and 70.6f (D_800A06C8); object .rodata 415e6667 428d3333 + file pool; lead places split (0,8)@0x800A06C4, (8,0xC)@0x800A06D0
void collisionHitFromState(Game71820Hit *, void *);
void matrixTransformOffset(f32 *, f32 *, s32);
s32 collisionFindGround(f32 *, u16, f32, Game71820Hit *);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
void *func_1513D668(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
f32 randomUnitFloat(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void func_151D5404(void *, f32, f32, f32, s16, s16, s32, s32);

/* Splash type record, D_800A0640[type]. */
typedef struct D9QSplashType {
    u8 field0;       /* 0x00: packet.field0 */
    u8 joint;        /* 0x01: actor matrix index */
    u8 pad2[2];
    f32 offset[3];   /* 0x04 */
    u8 field10;      /* 0x10 */
    u8 field11;      /* 0x11 */
    s16 field12;     /* 0x12 */
    s16 field14;     /* 0x14 */
    u8 pad16[2];
    f32 size;        /* 0x18 */
    f32 sizeRange;   /* 0x1C */
    f32 scale;       /* 0x20 */
    f32 scaleRange;  /* 0x24 */
    s16 angle;       /* 0x28 */
    u8 pad2A[2];
} D9QSplashType;

typedef struct D9QSpray {
    u8 field0;
    u8 pad1;
    s16 kind;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 size0;
    f32 size1;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[0x10];
} D9QSpray;

typedef struct D9QSprayTail {
    s16 duration;
    f32 scale;
} D9QSprayTail;

/* Copied into the radial effect by func_150C88D0 (0x30 bytes). */
typedef struct D9QRadialDesc {
    Vec3f position;      /* 0x00 */
    u8 flags;            /* 0x0C */
    s8 checkCallback;    /* 0x0D */
    u8 padE[2];
    f32 speed;           /* 0x10 */
    s32 count;           /* 0x14 */
    s16 remaining;       /* 0x18 */
    s16 growUntil;       /* 0x1A */
    f32 growRate;        /* 0x1C */
    s16 shrinkFrom;      /* 0x20 */
    u8 pad22[2];
    f32 shrinkRate;      /* 0x24 */
    f32 emissionRate;    /* 0x28 */
    s8 emitCallback;     /* 0x2C */
    s8 updateCallback;   /* 0x2D */
    u8 pad2E[2];
} D9QRadialDesc;

void *func_150C88D0(D9QRadialDesc *, s32, u8, s32);
extern D9QSplashType D_800A0640[];

void func_150CBF80(struct127 *actor, u8 type, s32 arg2, u8 arg3) {
    Vec3f pos;
    D9QSplashType *entry;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    Game71820Hit hit;

    if (actor == NULL || actor->matrices == NULL) {
        return;
    }
    collisionHitFromState(&hit, actor);
    entry = &D_800A0640[type];
    matrixTransformOffset(entry->offset, &pos.x, (s32)actor->matrices + (entry->joint << 6));
    {
        Vec3f probe;
        D9QSprayTail tail;
        D9QSpray packet;

        probe.x = pos.x;
        probe.y = pos.y + 200.0f;
        probe.z = pos.z;
        if (collisionFindGround(&probe.x, 0, pos.y - 2000.0f, &hit) != 0) {
            pos.y = hit.height;
        } else {
            return;
        }
        func_150CCD90(pos.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
        {
            void *result;
            s16 colors[4][5];
            s16 count;

            colors[0][0] = r;
            colors[0][1] = g;
            colors[0][2] = b;
            colors[0][3] = 0xFF;
            colors[0][4] = 0;
            colors[1][0] = r;
            colors[1][1] = g;
            colors[1][2] = b;
            colors[1][3] = 0xFF;
            colors[1][4] = 0;
            colors[2][0] = r;
            colors[2][1] = g;
            colors[2][2] = b;
            colors[2][3] = 0xFF;
            colors[2][4] = 0;
            colors[3][0] = r;
            colors[3][1] = g;
            colors[3][2] = b;
            colors[3][3] = 0xFF;
            colors[3][4] = 0;
            packet.field0 = entry->field0;
            packet.kind = 0x2601;
            packet.duration = (randomU32() % 51U) + 0x84;
            packet.field8 = 0;
            packet.fieldC = 0;
            packet.color[0] = 0xFF;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.size0 = packet.size1 = (randomUnitFloat() * entry->sizeRange) + entry->size;
            packet.scale[0] = 1.0f;
            packet.scale[1] = 1.0f;
            packet.scale[2] = 1.0f;
            packet.position[0] = pos.x;
            packet.rotation[0] = 0.0f;
            packet.rotation[1] = 0.0f;
            packet.rotation[2] = 0.0f;
            packet.position[1] = pos.y + 10.0f;
            packet.position[2] = pos.z;
            packet.flags = 0x1C0001;
            packet.field44 = (randomU32() % (entry->field11 + 1)) + entry->field10;
            packet.field45 = 0xFF;
            packet.field46 = 0;
            packet.field47 = 6;
            tail.duration = packet.duration - (randomU32() % (entry->field14 + 1)) - entry->field12;
            tail.scale = ((randomUnitFloat() * entry->scaleRange) + entry->scale) * packet.size0;
            result = func_1513D668((s32)&packet, (s32)colors, 0, 0x18, 0, 0, (actor->unk7A >> 8) + entry->angle, 500.0f,
                                   500.0f, 0, (s32)hit.points, 1, 8, arg3, arg2);
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0x128, &tail, 8);
            }
            count = (randomU32() % 1U) + 0x29;
            func_1514C678(pos.x, pos.y, pos.z, (randomUnitFloat() * 50.0f) + 80.0f, 0, 0xFF, count, 0x11, 0, 0.0f, 0,
                          arg3);
            {
                D9QRadialDesc desc;
                s32 pad[2];

                desc.position = pos;
                desc.flags = 1;
                desc.checkCallback = -1;
                desc.speed = 70.6f;
                desc.count = 0xC;
                desc.remaining = 0x28;
                desc.growUntil = 0x1E;
                desc.growRate = 13.900001f / (desc.remaining - desc.growUntil);
                desc.shrinkFrom = 0x19;
                desc.shrinkRate = 13.900001f / desc.shrinkFrom;
                desc.emissionRate = 0.0f;
                desc.emitCallback = -1;
                desc.updateCallback = -1;
                func_150C88D0(&desc, 0, 0xFF, 1);
            }
            {
                u8 rgb[3];

                count = (randomU32() % 14U) + 0xF;
                rgb[0] = r;
                rgb[1] = g;
                rgb[2] = b;
                func_1514C678(pos.x, pos.y, pos.z, (randomUnitFloat() * 70.0f) + 70.0f, 0, 0xFF, count, 0x12, 0, 0.0f, (s32)rgb,
                              arg3);
            }
            func_151D5404(&pos, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
        }
    }
}
