// func_151B03B8 (src/game/game_1DD500.c): stage 3: full=215 text=234 reloc=8 shape=153 (438 vs 428 lines; frame 0x198 vs 0x178; saves s0-s8/f20-f30 vs s0-s5/f20-f26). D8BL (base f6e652df): draft adapted to current names (collisionHitFromState, particleBurstEmit, randomU32, randomUnitFloat, yawRadiusToXZOffset, collisionFindGround, particleSplatSpawn). The earlier full=343 came from implicit declarations: collisionFindGround and particleSplatSpawn are declared in game_1DD500.c only below this function (line ~533: `s32 collisionFindGround(f32 *, u16, f32, void *); void particleSplatSpawn(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);`), so the draft's calls were K&R implicit (float args promoted to double); declaring those exact prototypes above the function gives 343->215 (the stored D3T lever particleSplatSpawn(u8,f32,u8,s32,f32*,s16,u8,u8,u8,u8,s32) conflicts with the file's later declaration, which func_151B118C uses; test it only by changing both). Remaining (uopt -l5; loopdepth 1 = outside, 2 = the while body): single-use loop constants and sp-address constants win callee-saved registers (FP consts in f24-f30, two int consts in s7/fp) where the target hoists only 100.0f (fs3 outside, fs1 in the arms) and 155.0f (fs2) and &spot (s2); next: compare each constant's adjsave/blocks against the target's choice (the target reloads 110/4.5/15/10/500 and D_800AA2CC/D_800AA2D0 per iteration and keeps only constants used in both arms).
typedef struct D8BLBurstActor {
    u8 pad0[0x14];
    Vec3f position;
} D8BLBurstActor;

s32 collisionFindGround(f32 *, u16, f32, void *);
s32 collisionFindGround(f32 *, u16, f32, void *);
void particleSplatSpawn(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
s32 func_1504697C(Vec3f *, u16, f32, Game71820Hit *);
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
void func_151B03B8(D8BLBurstActor *actor, u8 arg1, s32 arg2) {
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
        collisionHitFromState(&hit, actor);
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
        particleBurstEmit(&packet.field00, packet.position, (s32)&hit, 0xFF, 1);
        count = (randomU32() % 6U) + 12;
        ground.object = 0;
        ground.flags = 0;
        ground.active = 0;
        ground.field20 = 0;
        ground.height = D_800AA2C8;
        ray.y = actor->position.y + 100.0f;
        while (count != 0) {
            yawRadiusToXZOffset((s16)(randomU32() & 0xFF), (randomUnitFloat() * 100.0f) + 110.0f, &spot.x, &spot.z);
            spot.x += actor->position.x;
            ray.x = spot.x;
            spot.z += actor->position.z;
            ray.z = spot.z;
            if (collisionFindGround(&ray.x, 0, actor->position.y - 500.0f, &ground) == 0 || ground.active == 3) {
                return;
            }
            spot.y = ground.height + 10.0f;
            if (randomU32() & 1) {
                scale = randomUnitFloat();
                particleSplatSpawn(0, (scale * 4.5f) + 15.0f, (u32)((randomUnitFloat() * 100.0f) + 155.0f) & 0xFF,
                              (s32)ground.points, &spot.x, 100, 0, 1, 0, arg1, arg2);
            } else {
                scale = randomUnitFloat();
                func_151DAB58(0, (scale * D_800AA2CC) + D_800AA2D0, (u32)((randomUnitFloat() * 100.0f) + 155.0f),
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
        func_15136698(((randomUnitFloat() * 40.0f) + 120.0f) * D_800AA2D8,
                      ((randomUnitFloat() * 123.0f) + 123.0f) * D_800AA2DC,
                      (randomU32() % 101U) + 0x9B, (randomU32() % 101U) + 0x64,
                      (randomU32() % 56U) + 0x46, (s32)ground2.points, &center, 0, 1, arg1, arg2);
    }
}
