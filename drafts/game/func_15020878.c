// func_15020878 (src/game/game_49D30.c): stage 4 (frame 0x120 + saved set s0/fs0-fs4 match; 398 vs 404 insns): full=385 text=382 reloc=2 shape=69. D5G first pass. Locals i,k,points[4],pair[2],u8 j,d[3],c[3],b[3],a[3],length,t,dx,dy,dz,interp,span (+ cfe !j temp) reproduce every home/temp offset (0x98 length, 0x84 interp, 0x70/6C/68 temps). 0.01f step = literal D_800969EC (hoisted; rodata placement needed). Left: (1) target reloads pair[j].z for dz: uopt varreflimit cut needs 3 more variable loads before the dz statement (3 dummy 't = t;' before dz -> score 477, dy f16/dz f0 match; natural source unknown); (2) length must not take callee-saved f22 (target f18 split around the call, save at 0x98); (3) key/set reloaded in the body block (key piece coloured a2).
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15020878(s32 track, s32 key, s32 set) {
    s32 i;
    s32 k;
    Vec3f points[4];
    Vec3f pair[2];
    u8 j;
    f32 d[3];
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 length;
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 interp;
    f32 span;

    if (key < cutsceneTrackKeyCounts[set][track] - 1) {
        length = trackSplines[set][track].keyTimes[key];
        j = 0;
        interp = cutsceneTrackKeys[set][track][key].flags;
        cutsceneTrackSegmentPoints(points, cutsceneTrackKeys[set][track], key, cutsceneTrackKeyCounts[set][track]);
        if (interp == 0) {
            for (k = 0; k < 3; k++) {
                d[k] = (&points[1].x)[k];
                a[k] = -0.5f * (&points[0].x)[k] + 1.5f * (&points[1].x)[k] + -1.5f * (&points[2].x)[k] +
                          (&points[3].x)[k] * 0.5f;
                c[k] = -0.5f * (&points[0].x)[k] + (&points[2].x)[k] * 0.5f;
                b[k] = (&points[0].x)[k] + -2.5f * (&points[1].x)[k] + 2.0f * (&points[2].x)[k] +
                          (&points[3].x)[k] * -0.5f;
                trackSplines[set][track].coeff[0][k] = d[k];
                trackSplines[set][track].coeff[1][k] = c[k];
                trackSplines[set][track].coeff[2][k] = b[k];
                trackSplines[set][track].coeff[3][k] = a[k];
            }
            trackSplines[set][track].sampleTimes[0] = length;
            for (k = 0; k < 3; k++) {
                (&pair[1].x)[k] = d[k];
            }
            i = 1;
            for (t = 0.01f; t <= 1.0f; t += 0.01f) {
                pair[j].x = ((a[0] * t + b[0]) * t + c[0]) * t + d[0];
                pair[j].y = ((a[1] * t + b[1]) * t + c[1]) * t + d[1];
                pair[j].z = ((a[2] * t + b[2]) * t + c[2]) * t + d[2];
                dx = pair[j].x - pair[!j].x;
                dy = pair[j].y - pair[!j].y;
                dz = pair[j].z - pair[!j].z;
                dx = dx * dx;
                dy = dy * dy;
                dz = dz * dz;
                dx = dx + (dy + dz);
                if (dx != 0.0f) {
                    length = length + sqrtf(dx);
                }
                j ^= 1;
                trackSplines[set][track].sampleTimes[i] = length;
                i++;
            }
        } else {
            span = trackSplines[set][track].keyTimes[key + 1] - length;
            for (i = 0; i < 101; i++) {
                trackSplines[set][track].sampleTimes[i] = ((f32)i * span) / 101.0f;
            }
        }
        trackSplines[set][track].cachedKey = key;
    }
}
