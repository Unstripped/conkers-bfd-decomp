// func_15019F20 (src/game/game_45B80.c): stage 5: full=25 text=11 reloc=14 shape=26 (parked NON_MATCHING in D8N copy); needs levers: function-local static u32 slowMotionTickAccumulator (.bss at 0x800BE610) and frameDeltaHistory DEFINED in game_45B80 (shares one lui for [0]/[1] loads; with it full=21 text=8, 2 of which are addend-only symbol names), frameStepAccumulator declared u8. Remaining: arm2 (acc<divisor) schedule: target ugen has la/li.s before 'frameTicks=0; ticks=0' and a block boundary before 'b' (as1probe: label at end of arm2); deadsweep found no dead statement; tried shared 'ticks = frameTicks' after the if (worse), C labels (worse). Divisor fixed by 'if (slowMotionDivisor)' truth test; else-arm reload order fixed by storing frameDeltaInverse before frameDelta (as1 reorders the noalias stores).
extern f32 D_800968D0;

void func_15019F20(void) {
    static u32 slowMotionTickAccumulator;
    s32 ticks;
    f32 total;
    s32 i;

    ticks = frameTicks;
    unscaledFrameTicks = ticks;
    if (slowMotionDivisor) {
        if (slowMotionDivisor == 1) {
            frameTicks = 0;
            frameStepAccumulator = 0;
            ticks = 0;
            frameDelta = 0;
        } else {
            slowMotionTickAccumulator += ticks;
            frameDelta = (f32)ticks / (f32)(u32)slowMotionDivisor;
            frameTicks = frameDelta;
            frameDelta *= 0.5f;
            if (slowMotionTickAccumulator >= slowMotionDivisor) {
                frameTicks = slowMotionTickAccumulator / slowMotionDivisor;
                slowMotionTickAccumulator -= frameTicks * slowMotionTickAccumulator;
                ticks = frameTicks;
            } else {
                frameTicks = 0;
                ticks = 0;
            }
        }
    } else {
        frameDelta = ticks * 0.5f;
    }
    frameStepAccumulator &= 1;
    frameStepAccumulator += ticks;
    frameSteps = frameStepAccumulator >> 1;
    if (frameDelta != 0.0f) {
        frameDeltaInverse = 1.0f / frameDelta;
    } else {
        frameDeltaInverse = 0;
        frameDelta = 0;
    }
    elapsedFrameTicks += ticks;
    D_800BE9B0 = elapsedFrameTicks % 30;
    frameDeltaHistory[frameDeltaHistoryIndex] = frameDelta;
    frameDeltaHistoryIndex++;
    if (frameDeltaHistoryIndex == 10) {
        frameDeltaHistoryIndex = 0;
    }
    if (frameDeltaHistoryCount < 10) {
        frameDeltaHistoryCount++;
        averageFrameDelta = frameDelta;
        averageFrameDeltaInverse = frameDeltaInverse;
    } else {
        total = 0;
        for (i = 0; i < 10; i++) {
            total += frameDeltaHistory[i];
        }
        averageFrameDelta = total * D_800968D0;
        if (averageFrameDelta != 0.0f) {
            averageFrameDeltaInverse = 1.0f / averageFrameDelta;
        } else {
            averageFrameDeltaInverse = 0;
        }
    }
    frameAnimationsUpdate();
}
