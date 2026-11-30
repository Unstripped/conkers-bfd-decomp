// func_150A2E4C (src/game/game_CDE80.c): stage 6: full=17 text=17 reloc=0 shape=7 (D5C, base 8e1e902f, whole-file TU with 09D0/24C0 matched); all-variable forms (sn then cs vars per stage, nz/nz2 vars) colour sn/cs f0/f2 like the target but nz f16 (full=20); target has nz f18 with f16 coloured and code-free (ring f4-f10 only). Dead nx/ny/tx/ty statements and variable reuse (nx or tz for nz2) change nothing (removed before candidate selection); a no-code label before the if is worse. Diagnostic only: dead 'if (x == 0.0f) {}' after z= gives full=7 (0.0 const takes f18, nz f16, ring right) -> the target needs one code-free FP candidate numbered before nz. Q1230/Q1728 copy-phantom route (variable = already-CSE'd expression) untried in a natural form.
s32 func_150A2E4C(s32 arg0, f32 x, f32 y, f32 z) {
    f32 cs, sn;
    f32 nx, ny, nz, nz2;

    x -= ((GameCDE80Zone *)arg0)->x;
    y -= ((GameCDE80Zone *)arg0)->y;
    z = y - ((GameCDE80Zone *)arg0)->z;
    sn = ((GameCDE80Zone *)arg0)->field2C;
    cs = ((GameCDE80Zone *)arg0)->field30;
    nx = x * cs - z * sn;
    nz = z * ((GameCDE80Zone *)arg0)->field30 + x * ((GameCDE80Zone *)arg0)->field2C;
    nz2 = nz * ((GameCDE80Zone *)arg0)->field28 - y * ((GameCDE80Zone *)arg0)->field24;
    ny = y * ((GameCDE80Zone *)arg0)->field28 + nz * ((GameCDE80Zone *)arg0)->field24;
    if (nz2 <= 0.0f) {
        return 1;
    }
    return 0;
}
