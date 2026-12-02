// func_1512DD50 (src/game/game_15B200.c): stage 3: full=51 text=52 reloc=0 shape=33; frame 0x48, vector (Vec3f) at 0x20, post-call v0/v1 camera/setup pointers and 'inv * vector.x' operand order match; first half differs: target keeps x,y in f16/f18 and z uncoloured at 0x40 (7 FP values in 6 regs: dist f2 -> a f2 via mov.s, E=f720*dist in f0 -> c), every tried C (x/y/z vars, dist/a CSE, arrays, d after a store) colours all in one block and spills 2 or none; z home 0x40 = second declared word (camera first). D7G 2026-12-01
f32 func_150AD930(f32 *);

void func_1512DD50(u8 *arg0) {
    u8 *camera;
    f32 z;
    f32 dist;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    Vec3f vector;
    f32 inv;
    u8 *setup;

    camera = arg0 + 0x870;
    setup = arg0 + 0x6FC;
    z = *(s16 *)(setup + 0x14);
    dist = *(s16 *)(setup + 0x16);
    a = *(f32 *)(setup + 0x24) * dist;
    b = *(f32 *)(setup + 0x28) * dist;
    c = *(f32 *)(setup + 0x2C) * a;
    d = -a * *(f32 *)(setup + 0x30);
    *(f32 *)(camera + 8) = (f32)*(s16 *)(setup + 0x12) - b;
    *(f32 *)(camera + 4) = (f32)*(s16 *)(setup + 0x10) - c;
    *(f32 *)(camera + 0xC) = z - d;
    vector.x = 2.0f * c;
    vector.y = 2.0f * b;
    vector.z = 2.0f * d;
    inv = 1.0f / func_150AD930(&vector.x);
    *(f32 *)(camera + 0x1C) = inv;
    *(f32 *)(camera + 0x10) = inv * vector.x;
    *(f32 *)(camera + 0x14) = inv * vector.y;
    *(f32 *)(camera + 0x18) = inv * vector.z;
    *(f32 *)(camera + 0x20) = *(u32 *)(setup + 0x20);
    *(f32 *)(camera + 0x24) = *(u32 *)(setup + 8);
    *(u8 *)camera = *(s32 *)(setup + 0x1C);
    *(f32 *)(camera + 0x28) = 0.0f;
    *(f32 *)(camera + 0x2C) = 0.0f;
}
