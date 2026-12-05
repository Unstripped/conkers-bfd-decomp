// func_1516DB90 (src/game/game_19A8B0.c): stage 3: full=732 text=729 reloc=14 shape=295; frame 0x188 and callee-saved set match, control flow matches (58 branches, 24 jals), 785 vs 762 insns: the 0x32C stride/&actors and the D_800A6E30 base/14 are never coloured into saved regs (target: s4/s1 hoisted to the for preheader and reloaded after the transform-1 call and after func_1516D4E8; s2/s3 across the jitter call), so ugen emits sll/subu chains; their split pieces are -ve save (uopt_trace -l 5: 812 piece [latch..null-check] has 1 use and does not grow into the D_800A6E30 blocks); velocityXLow takes fp where the target keeps it in its home (s1 piece in the 0x2F block only). Tried: u8 pointer sum, cast subscript, pointer-to-array subscript, 2D s16 table, emitter vs arg0 copy, xLow volatile (constants still uncoloured), jitter call removed (still uncoloured).
typedef struct D10TEmitterOffset {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
    s16 jitter;
} D10TEmitterOffset;

extern D10TEmitterOffset D_800A6E30[];
extern u8 actors[];
void matrixTransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15170034(s32, f32 *, f32 *, f32 *);

void func_1516DB90(Game19A8B0Emitter *arg0) {
    Game19A8B0Emitter *emitter;
    s32 i;
    s16 posX;
    s16 posY;
    s32 velocityY;
    u8 *bytes;
    s32 packed;
    s32 velocityXHigh;
    s32 velocityXLow;
    s32 velocityZHigh;
    s32 velocityZLow;
    s16 posZ;
    s16 scaleX;
    s16 scaleY;
    u8 angle;
    f32 scale;
    f32 spread;
    f32 sine;
    u32 range;
    s32 pad[2];
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 vx;
    f32 vy;
    f32 vz;
    s32 pad2[4];
    s16 pad3;
    u8 roll;
    s32 threshold;
    s32 timer;
    s32 alternate;
    s32 accum;

    emitter = arg0;
    bytes = (u8 *)&packed;
    if (arg0->pad0[0] == 0x11) {
        alternate = 0;
    } else {
        alternate = 1;
    }
    accum = arg0->data[0x1E];
    accum -= frameTicks;
    while (accum < 0) {
        if (arg0->data[0x1D] != 0) {
            accum += arg0->data[0x1D];
        } else {
            accum = 0;
        }
        for (i = 0; i < emitter->data[0x20]; i++) {
            if (arg0->data[0x1F] != 0) {
                roll = randomU32();
                if (arg0->flags & 4) {
                    threshold = arg0->data[0x1F];
                    threshold = arg0->timer * threshold / arg0->data[0x18];
                } else {
                    threshold = arg0->data[0x1F];
                }
            }
            if (arg0->data[0x1F] == 0 || roll < threshold) {
                if (arg0->data[0x1B] == 0xFF) {
                    if (arg0->flags & 0x10) {
                        s16 *source = (s16 *)((arg0->x << 16) | (u16)arg0->y);

                        posX = source[0];
                        posY = source[1] + arg0->z;
                        posZ = source[2];
                    } else if (arg0->flags & 0x20) {
                        f32 *source = (f32 *)((arg0->x << 16) | (u16)arg0->y);

                        posX = source[0];
                        posY = source[1] + arg0->z;
                        posZ = source[2];
                    } else {
                        posX = arg0->x;
                        posY = arg0->y;
                        posZ = arg0->z;
                    }
                } else {
                    if (((struct127 *)actors + arg0->data[0x1B])->matrices == NULL) {
                        continue;
                    }
                    x0 = D_800A6E30[arg0->x].x0;
                    y0 = D_800A6E30[arg0->x].y0;
                    z0 = D_800A6E30[arg0->x].z0;
                    x1 = D_800A6E30[arg0->x].x1;
                    y1 = D_800A6E30[arg0->x].y1;
                    z1 = D_800A6E30[arg0->x].z1;
                    if (D_800A6E30[arg0->x].jitter != 0) {
                        z1 += randomU32() & D_800A6E30[arg0->x].jitter;
                    }
                    matrixTransformPoint((u8 *)((struct127 *)actors + arg0->data[0x1B])->matrices + (arg0->data[0x23] << 6),
                        x0, y0, z0, &x0, &y0, &z0);
                    matrixTransformPoint((u8 *)((struct127 *)actors + arg0->data[0x1B])->matrices + (arg0->data[0x23] << 6),
                        x1, y1, z1, &x1, &y1, &z1);
                    vx = (x1 - x0) * 8.0f;
                    vy = (y1 - y0) * 8.0f;
                    velocityY = vy;
                    vz = (z1 - z0) * 8.0f;
                    angle = 0x40 - ((struct127 *)actors + arg0->data[0x1B])->movingAngle;
                    vx -= ((struct127 *)actors + arg0->data[0x1B])->xz_velocity * func_15048A40(angle) * 64.0f;
                    vz -= ((struct127 *)actors + arg0->data[0x1B])->xz_velocity * func_150489B0(angle) * 64.0f;
                    packed = vx;
                    velocityXHigh = bytes[2];
                    velocityXLow = bytes[3];
                    packed = vz;
                    velocityZHigh = bytes[2];
                    velocityZLow = bytes[3];
                    posX = x0;
                    posY = y0;
                    posZ = z0;
                }
                if (arg0->flags & 8) {
                    func_15170034(arg0->flags, &vx, &vy, &vz);
                    scale = arg0->data[0x21] << 4;
                    spread = (u32)arg0->data[0x22];
                    posY = posY + spread * vy;
                    vy *= scale;
                    velocityY = vy;
                    randomU32();
                    posX = posX + vx * spread;
                    posZ = posZ + vz * spread;
                    vx *= scale;
                    vz *= scale;
                    packed = vx;
                    velocityXHigh = bytes[2];
                    velocityXLow = bytes[3];
                    packed = vz;
                    velocityZHigh = bytes[2];
                    velocityZLow = bytes[3];
                }
                if (arg0->data[0x19] != 0) {
                    angle = randomU32();
                    spread = func_15048A40(angle);
                    sine = func_150489B0(angle);
                    scale = ((randomU32() & 0xFFFF) * arg0->data[0x19]) * (1.0f / 65536);
                    posX = posX + scale * spread;
                    posZ = posZ + scale * sine;
                }
                if (arg0->data[0x1A] != 0) {
                    spread = func_15048A40(randomU32());
                    scale = ((randomU32() & 0xFFFF) * arg0->data[0x1A]) * (1.0f / 65536);
                    posY += (s32)(scale * spread);
                }
                scaleX = arg0->scaleX;
                scaleY = arg0->scaleY;
                if (arg0->scaleTargetX != 0) {
                    range = randomU32() % arg0->scaleTargetX;
                } else {
                    range = 0;
                }
                if (arg0->flags & 1) {
                    scaleX += range;
                    scaleY += range;
                } else {
                    scaleX += range;
                    if (arg0->scaleTargetY != 0) {
                        scaleY += randomU32() % arg0->scaleTargetY;
                    }
                }
                if (!(arg0->flags & 8) && !(arg0->flags & 0x80)) {
                    velocityY = arg0->angle;
                    if (arg0->spread != 0) {
                        velocityY += randomU32() % arg0->spread;
                    }
                    velocityXHigh = arg0->data[0xA];
                    if (arg0->data[0x14] != 0) {
                        velocityXHigh += randomU32() % arg0->data[0x14];
                        if (velocityXHigh >= 0x100) {
                            velocityXHigh = 0xFF;
                        }
                    }
                    velocityXLow = arg0->data[0xB];
                    if (arg0->data[0x15] != 0) {
                        velocityXLow += randomU32() % arg0->data[0x15];
                        if (velocityXLow >= 0x100) {
                            velocityXLow = 0xFF;
                        }
                    }
                    velocityZHigh = arg0->data[0xC];
                    if (arg0->data[0x16] != 0) {
                        velocityZHigh += randomU32() % arg0->data[0x16];
                        if (velocityZHigh >= 0x100) {
                            velocityZHigh = 0xFF;
                        }
                    }
                    velocityZLow = arg0->data[0xD];
                    if (arg0->data[0x17] != 0) {
                        velocityZLow += randomU32() % arg0->data[0x17];
                        if (velocityZLow >= 0x100) {
                            velocityZLow = 0xFF;
                        }
                    }
                }
                func_1516D4E8(posX, posY, posZ, arg0->data[0], arg0->data[1], arg0->data[2], arg0->data[3],
                    arg0->data[4], arg0->data[5], arg0->data[6], arg0->data[7], arg0->data[8],
                    arg0->data[9], velocityXHigh, velocityXLow, velocityZHigh, velocityZLow, arg0->data[0xE],
                    arg0->data[0xF], arg0->data[0x10], arg0->data[0x11], arg0->data[0x12],
                    arg0->data[0x13], scaleX, scaleY, arg0->data[0x1C], velocityY, alternate,
                    arg0->data[0x24], arg0->pad0[0xC], arg0->pad0[1]);
            }
        }
    }
    arg0->data[0x1E] = accum;
    timer = arg0->timer;
    if (timer != 0xFFFF) {
        timer -= frameTicks;
        if (timer > 0) {
            arg0->timer = timer;
        } else {
            effectNodeDestroy(arg0);
        }
    }
}
