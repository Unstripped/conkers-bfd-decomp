// func_151B03B8 (src/game/game_1DD500.c): stage 3: full=343 text=245 reloc=8 shape=153 (n=438 vs 428, frame 0x198 vs 0x178, saves s0-s8/f20-f30 vs s0-s5/f20-f26); draft unchanged by D3T. LEVER kept: func_151D9B8C(u8,f32,u8,s32,f32*,s16,u8,u8,u8,u8,s32). D3T trace (-l 5, lever applied): 39 CFG nodes, loop body nodes loopdepth 2 (nodes 12-13 inside the loop at depth 1 = early-return blocks), single-use loop constants coloured into f22-f28 with adjsave 2.0. Next: compare node count / firstUseCost (curstaticno*0.25, clamp 4..60) against target, and look for a prototype mismatch on the loop callees (func_15143874, func_15046C80) as in func_1507EFD0 (callee declared with an extra param).
typedef struct D3PBurstActor {
    u8 pad0[0x14];
    Vec3f position;
} D3PBurstActor;

s32 func_15046C80(f32 *, u16, f32, void *);
s32 func_1504697C(Vec3f *, u16, f32, Game71820Hit *);
void func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void *func_15136698(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
extern f32 D_800AA2B4;
extern f32 D_800AA2B8;
extern f32 D_800AA2BC;
extern f32 D_800AA2C0;
extern f32 D_800AA2C4;
extern f32 D_800AA2C8;
extern f32 D_800AA2CC;
extern f32 D_800AA2D0;
extern f32 D_800AA2D4;
extern f32 D_800AA2D8;
extern f32 D_800AA2DC;
void func_151B03B8(D3PBurstActor *actor, u8 arg1, s32 arg2) {
    Game1DD500Impact packet;
    Game1DD500Hit hit;
    s32 count;
    Game71820Hit ground;
    Vec3f ray;
    Vec3f spot;
    Vec3f center;
    Game71820Hit ground2;
    Vec3f ray2;
    f32 scale;

    if (actor != NULL) {
        func_1504715C(&hit, actor);
        packet.position[0] = actor->position.x;
        packet.position[1] = actor->position.y;
        packet.position[2] = actor->position.z;
        packet.field2C = 0xA;
        packet.field2E = 0;
        packet.field00 = 0;
        packet.field14 = D_800AA2B4;
        packet.field02 = 0xFF;
        packet.field04 = -0x3F;
        packet.field06 = 0x2D;
        packet.field30 = 3;
        packet.field32 = 2;
        packet.field34 = 0x28;
        packet.field36 = 0x14;
        packet.field38 = 0x9B;
        packet.field3A = 0x64;
        packet.field18 = D_800AA2B8;
        packet.field1C = D_800AA2BC;
        packet.field20 = D_800AA2C0;
        packet.field24 = 18.0f;
        packet.field28 = D_800AA2C4;
        packet.field40 = 0.5f;
        packet.field3C = 0;
        packet.field44 = 0x10;
        packet.field46 = 0xF;
        packet.field48 = 0;
        func_15153F18(&packet.field00, packet.position, (s32)&hit, 0xFF, 1);
        count = (func_150ADA20() % 6U) + 12;
        ground.object = 0;
        ground.flags = 0;
        ground.active = 0;
        ground.field20 = 0;
        ground.height = D_800AA2C8;
        ray.y = actor->position.y + 100.0f;
        while (count != 0) {
            func_15143874((s16)(func_150ADA20() & 0xFF), (func_150ADA68() * 100.0f) + 110.0f, &spot.x, &spot.z);
            spot.x += actor->position.x;
            ray.x = spot.x;
            spot.z += actor->position.z;
            ray.z = spot.z;
            if (func_15046C80(&ray.x, 0, actor->position.y - 500.0f, &ground) == 0 || ground.active == 3) {
                return;
            }
            spot.y = ground.height + 10.0f;
            if (func_150ADA20() & 1) {
                scale = func_150ADA68();
                func_151D9B8C(0, (scale * 4.5f) + 15.0f, (u32)((func_150ADA68() * 100.0f) + 155.0f) & 0xFF,
                              (s32)ground.points, &spot.x, 100, 0, 1, 0, arg1, arg2);
            } else {
                scale = func_150ADA68();
                func_151DAB58(0, (scale * D_800AA2CC) + D_800AA2D0, (u32)((func_150ADA68() * 100.0f) + 155.0f),
                              &spot.x, 1, arg1, arg2);
            }
            count--;
        }
        center.x = actor->position.x;
        center.y = actor->position.y;
        center.z = actor->position.z;
        ground2.field20 = 0;
        ground2.active = 0;
        ground2.flags = 0;
        ground2.object = 0;
        ground2.height = D_800AA2D4;
        ray2.x = center.x;
        ray2.y = center.y + 100.0f;
        ray2.z = center.z;
        if (func_1504697C(&ray2, 0, center.y - 500.0f, &ground2) == 0 || ground2.active == 3) {
            return;
        }
        center.y = ground2.height + 10.0f;
        func_15136698(((func_150ADA68() * 40.0f) + 120.0f) * D_800AA2D8,
                      ((func_150ADA68() * 123.0f) + 123.0f) * D_800AA2DC,
                      (func_150ADA20() % 101U) + 0x9B, (func_150ADA20() % 101U) + 0x64,
                      (func_150ADA20() % 56U) + 0x46, (s32)ground2.points, &center, 0, 1, arg1, arg2);
    }
}
