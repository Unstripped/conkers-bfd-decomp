// func_15164F0C (src/game/game_191C30.c): stage 6: full=136 text=0 reloc=136 shape=136; TEXT-IDENTICAL (all 68 insn diffs are %lo addends of .rodata relocs: jtbl + 67 float literals). Needs rodata lever: .game_rodata_191c30 at 0x800A6B20 extent 0x20->0x150, payload 0x18->0x144 (object .rodata == ROM 0x800A6B20-0x800A6C6F apart from relocated jtbl words); owns jtbl_800A6B38_game (8 entries, 0x20) and D_800A6B58..D_800A6C60 (67 f32). Case order 7,0..6. Base 059c0945
void *func_15165628(Game191C30Motion *motion, u8 owner, s8 scaleCallback, s32 extraSize, u8 arg4, s32 row);

void *func_15164F0C(u8 kind, u8 owner, Game191C30Falloff *falloff, u8 arg3, s32 row) {
    switch (kind) {
    case 7: {
        Game191C30Motion motion;

        motion.points[0].x = 8.0f;
        motion.points[0].y = 12.0f;
        motion.points[0].z = 9.0f;
        motion.points[1].x = 0.5f;
        motion.points[1].y = 0.19999999f;
        motion.points[1].z = 0.29999998f;
        motion.points[2].x = 1.156f;
        motion.points[2].y = 0.96400005f;
        motion.points[2].z = 0.45800003f;
        motion.points[3].x = 2.2786f;
        motion.points[3].y = 1.9194f;
        motion.points[3].z = 1.525f;
        motion.firstDuration = 4.0f;
        motion.holdDuration = 10.0f;
        motion.secondDuration = 16.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 0: {
        Game191C30Motion motion;

        motion.points[0].x = 10.0f;
        motion.points[0].y = 4.0f;
        motion.points[0].z = 7.0f;
        motion.points[1].x = 0.78059995f;
        motion.points[1].y = 0.28689998f;
        motion.points[1].z = 0.88879997f;
        motion.points[2].x = 0.666f;
        motion.points[2].y = 1.194f;
        motion.points[2].z = 1.01f;
        motion.points[3].x = 0.4353f;
        motion.points[3].y = 0.58669996f;
        motion.points[3].z = 0.7097f;
        motion.firstDuration = 6.0f;
        motion.holdDuration = 17.0f;
        motion.secondDuration = 48.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 1: {
        Game191C30Motion motion;

        motion.points[0].x = 20.0f;
        motion.points[0].y = 19.0f;
        motion.points[0].z = 53.0f;
        motion.points[1].x = 0.0f;
        motion.points[1].y = 0.0f;
        motion.points[1].z = 1.4778f;
        motion.points[2].x = 0.60200006f;
        motion.points[2].y = 1.021f;
        motion.points[2].z = 1.1910001f;
        motion.points[3].x = 0.0f;
        motion.points[3].y = 0.0f;
        motion.points[3].z = 2.905f;
        motion.firstDuration = 3.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 30.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 2: {
        Game191C30Motion motion;

        motion.points[0].x = 10.0f;
        motion.points[0].y = 7.0f;
        motion.points[0].z = 6.0f;
        motion.points[1].x = 1.0029f;
        motion.points[1].y = 0.49769998f;
        motion.points[1].z = 1.4305999f;
        motion.points[2].x = 0.65400004f;
        motion.points[2].y = 1.062f;
        motion.points[2].z = 0.321f;
        motion.points[3].x = 0.5169f;
        motion.points[3].y = 0.77279997f;
        motion.points[3].z = 0.17559999f;
        motion.firstDuration = 2.0f;
        motion.holdDuration = 27.0f;
        motion.secondDuration = 15.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 3: {
        Game191C30Motion motion;

        motion.points[0].x = 7.0f;
        motion.points[0].y = 11.0f;
        motion.points[0].z = 5.0f;
        motion.points[1].x = 0.4321f;
        motion.points[1].y = 0.6329f;
        motion.points[1].z = 0.8082f;
        motion.points[2].x = 0.27600002f;
        motion.points[2].y = 0.53900003f;
        motion.points[2].z = 0.439f;
        motion.points[3].x = 1.6726999f;
        motion.points[3].y = 0.49469998f;
        motion.points[3].z = 0.98939997f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 15.0f;
        motion.secondDuration = 12.0f;
        return func_15165628(&motion, owner, -1, 0, arg3, row);
    }
    case 4: {
        Game191C30Motion motion;

        motion.points[0].x = 8.0f;
        motion.points[0].y = 17.0f;
        motion.points[0].z = 4.0f;
        motion.points[1].x = 0.7614f;
        motion.points[1].y = 1.5706999f;
        motion.points[1].z = 1.2667999f;
        motion.points[2].x = 0.587f;
        motion.points[2].y = 0.906f;
        motion.points[2].z = 0.40300003f;
        motion.points[3].x = 1.1592f;
        motion.points[3].y = 0.69729996f;
        motion.points[3].z = 1.3464f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 3.0f;
        motion.secondDuration = 45.0f;
        return func_15165628(&motion, owner, 0, 0, arg3, row);
    }
    case 5: {
        Game191C30Motion motion;
        Game191C30Object *object;

        motion.points[0].x = 15.0f;
        motion.points[0].y = 10.0f;
        motion.points[0].z = 19.0f;
        motion.points[1].x = 0.5397f;
        motion.points[1].y = 0.7679f;
        motion.points[1].z = 0.9881f;
        motion.points[2].x = 1.0450001f;
        motion.points[2].y = 0.63600004f;
        motion.points[2].z = 1.404f;
        motion.points[3].x = 0.4526f;
        motion.points[3].y = 0.48499998f;
        motion.points[3].z = 0.6843f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 25.0f;
        object = func_15165628(&motion, owner, 1, sizeof(Game191C30Falloff), arg3, row);
        if (object != NULL) {
            func_10022EC0(&object->falloff, falloff, sizeof(Game191C30Falloff));
        }
        return object;
    }
    case 6: {
        Game191C30Motion motion;
        Game191C30Object *object;

        motion.points[0].x = 15.0f;
        motion.points[0].y = 10.0f;
        motion.points[0].z = 19.0f;
        motion.points[1].x = 0.5397f;
        motion.points[1].y = 0.7679f;
        motion.points[1].z = 0.9881f;
        motion.points[2].x = 1.0450001f;
        motion.points[2].y = 0.63600004f;
        motion.points[2].z = 1.404f;
        motion.points[3].x = 0.4526f;
        motion.points[3].y = 0.48499998f;
        motion.points[3].z = 0.6843f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 25.0f;
        object = func_15165628(&motion, owner, 1, sizeof(Game191C30Falloff), arg3, row);
        if (object != NULL) {
            func_10022EC0(&object->falloff, falloff, sizeof(Game191C30Falloff));
        }
        return object;
    }
    }
}
