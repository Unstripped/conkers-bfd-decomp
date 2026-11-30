// func_150A2E4C (src/game/game_CDE80.c): stage 6: full=13 text=13 reloc=0 shape=4 (TU with 24C0 as C); rotation with dead components: z=y-zone->z (dz bug real), cs/sn yaw then pitch, dead nx/ny keep 20-varref cut before the if so nz2 is copy-propagated after input (no sub-vs-0 fold, uoptinput Q0266). Remaining: target colours f16+f18 (nz=f18, f16 code-free) and cs/sn=f2/f0; best js0111=20 lines (sn-first loads, nz/nz2/ny read fields). Colour order depends on earlier functions in TU (block numbers).
s32 func_150A2E4C(s32 arg0, f32 x, f32 y, f32 z) {
    f32 cs, sn;
    f32 nx, ny, nz, nz2;

    x -= ((GameCDE80Zone *)arg0)->x;
    y -= ((GameCDE80Zone *)arg0)->y;
    z = y - ((GameCDE80Zone *)arg0)->z;
    cs = ((GameCDE80Zone *)arg0)->field30;
    sn = ((GameCDE80Zone *)arg0)->field2C;
    nx = x * ((GameCDE80Zone *)arg0)->field30 - z * ((GameCDE80Zone *)arg0)->field2C;
    nz = z * cs + x * sn;
    cs = ((GameCDE80Zone *)arg0)->field28;
    sn = ((GameCDE80Zone *)arg0)->field24;
    nz2 = nz * ((GameCDE80Zone *)arg0)->field28 - y * ((GameCDE80Zone *)arg0)->field24;
    ny = y * cs + nz * sn;
    if (nz2 <= 0.0f) {
        return 1;
    }
    return 0;
}
