// func_151B118C (src/game/game_1DD500.c): stage 3: full=139 text=136 reloc=2 shape=74 (n=202 vs 199, frame ok in alt layouts). Literal 0.706f proven (D_800AA2F0 loaded once and kept in fa1 across three pointer stores; a global would reload as frameDelta does) -> report label D_800AA2F0=0.706f. Coloring diagnosis (uopt_trace -l 5): target colours fd#3 f0, P38-load f2, M0-load f12, M2-load f14, dX f16, dY f18 and leaves speed/delta/prevX/prevZ/dZ/oldY in homes; with M1=speed+delta right after dZ uopt colours speed f16 (bit 27, adjsave 3.0) before dX/dY (ties break by bit). varreflimit cut (20 var loads) sits after P40/P44 += ; moving M1 after P44 (.scratch/D3T/var/v_motion_P44_late.c) gives the target node-0 colouring but ugen then reloads speed/delta and stores M1 via v1 (target stores via s0 reusing the dY reloads) -> full=149. x defined after the cut + literal 0.706f gives target z f0 / x f12 / const f14 / y f2. Frame layout: W1 0x94, dZ 0x90, W2 0x8C, W3 0x88, alive 0x87, oldY 0x80, prevZ 0x7C, prevX 0x78, colPos 0x6C, effPos 0x60, effectSize 0x5C, motion 0x58, W4 0x54, speed 0x50, delta 0x4C (speed/delta lowest: maybe block-scoped). Next: find why speed/delta lose priority to dX/dY with M1 in node 0 (block-scoped speed/delta? struct members tested: no change).
s32 func_15046C80(f32 *, u16, f32, void *);
void func_151D9B8C(u8, f32, s32, s32, f32 *, s32, s32, s32, s32, s32, s32);
extern f32 D_800AA2F4;
extern f32 D_800AA2F8;
extern f32 frameDelta;

s32 func_151B118C(void *arg0) {
    f32 dX;
    f32 dZ;
    f32 dY;
    s8 alive;
    f32 oldY;
    f32 prevZ;
    f32 prevX;
    f32 collisionPosition[3];
    f32 effectPosition[3];
    f32 effectSize;
    u8 *motion;
    f32 x;
    f32 speed;
    f32 delta;

    oldY = *(f32 *)((u8 *)arg0 + 0x38);
    motion = (u8 *)arg0 + 0x110;
    prevX = *(f32 *)motion;
    prevZ = *(f32 *)(motion + 8);
    alive = 1;
    *(f32 *)motion *= 0.25f * frameDelta;
    *(f32 *)(motion + 8) *= 0.25f * frameDelta;
    speed = *(f32 *)(motion + 4);
    dX = (*(f32 *)motion + prevX) * 0.5f * frameDelta;
    delta = *(f32 *)(motion + 0xC) * frameDelta;
    dY = speed * frameDelta + delta * frameDelta * 0.5f;
    dZ = (*(f32 *)(motion + 8) + prevZ) * 0.5f * frameDelta;
    *(f32 *)(motion + 4) = speed + delta;
    *(f32 *)((u8 *)arg0 + 0x38) += dY;
    *(f32 *)((u8 *)arg0 + 0x34) += dX;
    *(f32 *)((u8 *)arg0 + 0x3C) += dZ;
    *(f32 *)((u8 *)arg0 + 0x40) += dX;
    *(f32 *)((u8 *)arg0 + 0x44) += dY;
    *(f32 *)((u8 *)arg0 + 0x48) += dZ;
    x = *(f32 *)((u8 *)arg0 + 0x34);
    *(f32 *)((u8 *)arg0 + 0x40) = x + (*(f32 *)((u8 *)arg0 + 0x40) - x) * 0.706f;
    *(f32 *)((u8 *)arg0 + 0x44) = *(f32 *)((u8 *)arg0 + 0x38) + (*(f32 *)((u8 *)arg0 + 0x44) - *(f32 *)((u8 *)arg0 + 0x38)) * 0.706f;
    *(f32 *)((u8 *)arg0 + 0x48) = *(f32 *)((u8 *)arg0 + 0x3C) + (*(f32 *)((u8 *)arg0 + 0x48) - *(f32 *)((u8 *)arg0 + 0x3C)) * 0.706f;
    if (motion[0x24] != 0) {
        collisionPosition[0] = x;
        collisionPosition[1] = oldY - *(f32 *)((u8 *)arg0 + 0x30);
        collisionPosition[2] = *(f32 *)((u8 *)arg0 + 0x3C);
        if (func_15046C80(collisionPosition, 0,
                         *(f32 *)((u8 *)arg0 + 0x38) - *(f32 *)((u8 *)arg0 + 0x30),
                         (u8 *)arg0 + 0x78) != 0) {
            effectPosition[0] = collisionPosition[0];
            effectPosition[2] = collisionPosition[2];
            effectPosition[1] = *(f32 *)((u8 *)arg0 + 0x78) + 5.0f;
            effectSize = (*(f32 *)(motion + 0x14) + *(f32 *)(motion + 0x1C) * 0.5f +
                          (*(f32 *)(motion + 0x18) + *(f32 *)(motion + 0x20) * 0.5f)) * 0.5f;
            if (func_150ADA20() & 1) {
                func_151D9B8C(motion[0x25], effectSize * D_800AA2F4,
                             *((u8 *)arg0 + 0x5C), (s32)((u8 *)arg0 + 0x7C),
                             effectPosition, 0x64, 0, 1, 0,
                             *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
            } else {
                func_151DAB58(motion[0x25], effectSize * D_800AA2F8,
                             *((u8 *)arg0 + 0x5C), effectPosition, 1,
                             *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
            }
            alive = 0;
        }
    }
    return alive;
}
