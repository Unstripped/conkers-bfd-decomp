// func_1509C440 (src/game/game_C98F0.c): stage 6: full=11 text=5 reloc=6 shape=11 (with LEVER func_1501D348 4th param s32 instead of u8; callee reads lw from its home); switch jtbl_8009E440_game 6 entries (case order 1,4,3,2,5,6); remaining: case-2 head block order (lui a1 fUCL first) and the else store not in its own block before L2F4
void func_1509C8FC(s32, s32);

s32 func_1509C440(s32 arg0, s32 arg1, s32 *arg2) {
    s32 level;
    s32 savedLevel;
    s32 level3;
    s32 mode;
    s32 extra;
    s32 nextLevel;

    switch (arg1) {
    case 1:
        if (D_800C35EA == 0) {
            level = currentLevel;
            if (commandWordCount == 6) {
                func_15022190(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
            } else if (commandWordCount == 3) {
                if ((arg2[2] & 0xF000) == 0x2000) {
                    func_1509C8FC(arg2[2], 0);
                } else {
                    level = arg2[2];
                }
            }
            func_1501D348(level, arg0, 0, 0, 0);
            return 1;
        }
        return 0;
    case 4:
        if (D_800C35EA == 0) {
            if (commandWordCount == 6) {
                func_15022190(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
            }
            savedLevel = currentLevel;
            currentLevel = 0x25;
            func_1501D348(currentLevel, arg0, 0, 0, 0);
            currentLevel = savedLevel;
            return 1;
        }
        return 0;
    case 3:
        if (D_800C35EA == 0) {
            mode = arg2[2];
            extra = arg2[3];
            level3 = currentLevel;
            if (commandWordCount == 8) {
                func_15022190(arg2[4], arg2[5], arg2[6], arg2[7] * 0.0000152587890625f);
            } else if (commandWordCount == 5) {
                level3 = arg2[4];
            }
            func_1501D348(level3, arg0, 0, mode, extra);
            return 1;
        }
        return 0;
    case 2:
        nextLevel = currentLevel;
        followUpCutscene = arg0 + 1;
        followUpCutsceneLevel = nextLevel;
        cutsceneHasFollowUp = 1;
        if (commandWordCount == 6) {
            func_150221E8(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
        } else if (commandWordCount == 3) {
            s32 type = arg2[2];

            if ((type & 0xF000) == 0x2000) {
                func_1509C8FC(type, 1);
            } else {
                followUpCutsceneLevel = type;
            }
        }
        break;
    case 5:
        followUpCutscene = arg0 + 1;
        followUpCutsceneLevel = 0x25;
        if (commandWordCount == 6) {
            func_150221E8(arg2[2], arg2[3], arg2[4], arg2[5] * 0.0000152587890625f);
        }
        break;
    case 6:
        cutsceneSkipBlocked = 1;
        break;
    }
}
