// func_15145AD8 (src/game/game_16EE20.c): stage 3 (1 insn extra): full=13 text=15 reloc=0 shape=13; frame/regs match. as1probe: moving the 4 func_15145128 arg setups (addu a0,sp,92; move a1,a0; addu a2/a3) from block $36 into the *arg5-test block (before bc1f) gives full=4; plus a block boundary before s.s $f0,64 (scale spill) gives full=2; remaining bc1f+nop vs bc1fl. So the target's ugen had the arg setup BEFORE the second test branch (uopt placement), not as1 hoisting. Permuter 600s: no improvement (622 base). Pointer locals for the args (dir/pLen/pInv) grow the frame and don't move the setup.
s32 func_15145AD8(Vec3f *arg0, Vec3f *arg1,
                   u8 *arg2, f32 *arg3, f32 *arg4, f32 *arg5,
                   f32 *arg6, Vec3f *arg7) {
    Vec3f sp7C;
    f32 sp78;
    f32 sp74;
    Vec3f first;
    Vec3f second;
    Vec3f thirdVector;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 scale;
    f32 sp3C;
    f32 sp38;

    if (arg5 != 0) {
        arg5 = &sp78;
    }
    if (arg6 != 0) {
        arg6 = &sp74;
    }
    if (arg7 != 0) {
        arg7 = &sp7C;
    }
    func_1515C1A0(arg2, arg7, arg5, arg6);
    if (*arg6 == 0.0f) {
        return 0;
    }
    if (*arg5 == 0.0f) {
        return 0;
    }
    scale = *(f32 *)(arg2 + 0xDC);
    sp3C = *(f32 *)(arg2 + 0xE0);
    first.x = arg0->x;
    first.y = arg0->y * scale;
    first.z = arg0->z;
    second.x = arg1->x;
    second.y = arg1->y * scale;
    second.z = arg1->z;
    if (func_15145128(&second, &second,
                      &sp4C, &sp38) == 0) {
        return 0;
    }
    thirdVector.x = arg7->x;
    thirdVector.y = arg7->y * scale;
    thirdVector.z = arg7->z;
    if (func_151451F0(&first, &second, &thirdVector,
                      *arg5, sp4C, (Vec3f *)arg3, (Vec3f *)arg4,
                      &sp48, &sp44) == 0) {
        return 0;
    }
    arg3[1] *= sp3C;
    arg4[1] *= sp3C;
    return 1;
}
