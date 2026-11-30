// func_15136404 (src/game/effects/blood.c): stage 6 text-identical (whole-file objdump identical except %lo addends): full=2 text=0 reloc=2 shape=2; needs (1) 5000.0f literal placement at 0x800A4618 (0x459C4000, hoisted into fs4 out of the loop, Q1656) and (2) blood.c func_151D9B8C prototype (u8, f32, s32, void *, f32 *, s32, s32, s32, s32, u8, s32) with (void *)arg5 at the two other callers (TEXT OK checked); kind is an ANSI u8 param never coloured (lbu home+3, no entry andi)
/* LEVER: both func_151D9B8C declarations in blood.c become
 * void func_151D9B8C(u8, f32, s32, void *, f32 *, s32, s32, s32, s32, u8, s32);
 * (func_151389A8/func_15139578 then pass (void *)arg5; whole-file fdiff stays TEXT OK).
 * RODATA: 5000.0f literal owns 0x800A4618 (0x459C4000), hoisted into fs4 out of the loop (Q1656). */
void func_151D9B8C(u8, f32, s32, void *, f32 *, s32, s32, s32, s32, u8, s32);
extern f32 D_800A460C;
extern f32 D_800A4610;
extern f32 D_800A4614;

void func_15136404(Blood364Actor *actor, f32 radius, u8 kind, s32 mode) {
    f32 area;
    f32 count;
    Blood364Hit hit;
    Vec3f probe;
    Vec3f output;
    u32 random;

    if (actor != NULL) {
        area = D_800A460C * radius * radius;
        count = ((randomUnitFloat() * D_800A4610) + 108.0f) * D_800A4614 * area;
        collisionHitFromState(&hit, actor);
        if (count > 1.0f) {
            do {
                random = randomU32();
                yawRadiusToXZOffset((s16)(random & 0xFF), randomUnitFloat() * radius, &probe.x, &probe.z);
                probe.x += actor->position.x;
                probe.z += actor->position.z;
                probe.y = actor->position.y + 500.0f;
                if (collisionFindGround(&probe.x, 0, actor->position.y - 5000.0f, &hit) != 0 && hit.type != 3) {
                    output.x = probe.x;
                    output.y = hit.height;
                    output.z = probe.z;
                    area = randomUnitFloat();
                    random = randomU32();
                    func_151D9B8C(0, area * 20.0f + 10.0f, ((random % 101) + 100) & 0xFF, hit.vertices,
                                  &output.x, (randomU32() % 201) + 400, 1, 1, 0, kind, mode);
                }
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
}
