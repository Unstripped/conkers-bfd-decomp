// func_15022BA4 (src/game/game_49D30.c): stage 3 (frame 0xB0 vs 0xB8, fs0-fs1 vs fs0-fs2): full=502 text=477 reloc=2 shape=174. D5G first pass; structure right (loop over tracks, kind 6 translate / kind 7 rotate via func_15047C00/D60 cos/sin, return after first). Known from asm: selection must be re-read (no sel pointer: reloads tT[set]+i*8 after calls), D_800C3663 read lbu (u8), byte 3 read lb (s8) for func_151149AC but lbu for findActorByUniqueId, x/y/z shared by both paths (y home 0xA4=-20, cos home 0x80=-56, angle home 0x64=-84, i -4, j -8), rad = delta*D_80096A18 an expression (temp 0x48). Next: ~21 declared words to place, then regalloc.
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern f32 D_80096A18;

typedef struct D5GEventPoint {
    f32 value;
    u8 pad4;
    u8 kind;
    s16 unk6;
} D5GEventPoint;

typedef struct D5GAnchor {
    u16 kind;
    u8 mode;
    u8 id;
} D5GAnchor;

void func_15022BA4(s32 set) {
    s32 i;
    s32 j;
    s32 k;
    s32 found;
    f32 oy;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ox;
    f32 oz;
    f32 px;
    f32 pz;
    f32 c;
    f32 s;
    f32 delta;
    D5GAnchor *sel;
    u8 *actor;
    u8 *object;
    Game1FFE8Key *key;
    f32 angle;

    for (i = 0; i < cutsceneTrackCount[set]; i++) {
        if (cutsceneTrackKeyCounts[set][i] == 0) {
            continue;
        }
        sel = (D5GAnchor *)&cutsceneTrackTargets[set][i];
        if (sel->kind == 6) {
            if (D_800C3663 == 0) {
                func_15022190(cutsceneTrackKeys[set][i][0].x, cutsceneTrackKeys[set][i][0].y,
                              cutsceneTrackKeys[set][i][0].z, 0.0f);
            }
            if (sel->mode == 0) {
                actor = findActorByUniqueId(sel->id);
                if (actor == NULL) {
                    return;
                }
                x = *(f32 *)(actor + 0x14);
                y = *(f32 *)(actor + 0x18);
                z = *(f32 *)(actor + 0x1C);
            } else if (sel->mode == 1) {
                object = func_151149AC((s8)sel->id);
                if (object == NULL) {
                    return;
                }
                x = *(s16 *)(object + 0x10);
                y = *(s16 *)(object + 0x12);
                z = *(s16 *)(object + 0x14);
            } else {
                return;
            }
            dx = x - cutsceneTrackKeys[set][i][0].x;
            dy = y - cutsceneTrackKeys[set][i][0].y;
            dz = z - cutsceneTrackKeys[set][i][0].z;
            for (j = 0; j < cutsceneTrackCount[set]; j++) {
                for (k = 0; k < cutsceneTrackKeyCounts[set][j]; k++) {
                    cutsceneTrackKeys[set][j][k].x = cutsceneTrackKeys[set][j][k].x + dx;
                    cutsceneTrackKeys[set][j][k].y = cutsceneTrackKeys[set][j][k].y + dy;
                    cutsceneTrackKeys[set][j][k].z = cutsceneTrackKeys[set][j][k].z + dz;
                }
            }
            return;
        }
        if (sel->kind == 7) {
            angle = 0.0f;
            for (k = 0; k < D_800C35D0[set][i]; k++) {
                if (((D5GEventPoint *)D_800C3778[set][i])[k].kind == 7) {
                    angle = ((D5GEventPoint *)D_800C3778[set][i])[k].value;
                    break;
                }
            }
            if (D_800C3663 == 0) {
                func_15022190(cutsceneTrackKeys[set][i][0].x, cutsceneTrackKeys[set][i][0].y,
                              cutsceneTrackKeys[set][i][0].z, angle);
            }
            delta = D_800C3594 - angle;
            D_800C35A4 = delta;
            ox = cutsceneTrackKeys[set][i][0].x;
            oy = cutsceneTrackKeys[set][i][0].y;
            oz = cutsceneTrackKeys[set][i][0].z;
            c = func_15047C00(delta * D_80096A18);
            s = func_15047D60(delta * D_80096A18);
            dy = D_800C358C.field_2 - oy;
            for (j = 0; j < cutsceneTrackCount[set]; j++) {
                found = 0;
                for (k = 0; k < cutsceneTrackKeyCounts[set][j]; k++) {
                    px = cutsceneTrackKeys[set][j][k].x - ox;
                    pz = cutsceneTrackKeys[set][j][k].z - oz;
                    x = px * c + pz * s;
                    z = -px * s + pz * c;
                    cutsceneTrackKeys[set][j][k].x = D_800C358C.field_0 + x;
                    cutsceneTrackKeys[set][j][k].y = cutsceneTrackKeys[set][j][k].y + dy;
                    cutsceneTrackKeys[set][j][k].z = D_800C358C.field_4 + z;
                }
                if (cutsceneTrackEventCounts[set][j] != 0 && ((s8 *)cutsceneTrackEvents[set][j])[0x20] == 7) {
                    found = 1;
                }
                if (found == 0) {
                    for (k = 0; k < D_800C35D0[set][j]; k++) {
                        if (((D5GEventPoint *)D_800C3778[set][j])[k].kind == 7) {
                            ((D5GEventPoint *)D_800C3778[set][j])[k].value += delta;
                        }
                    }
                }
            }
            return;
        }
    }
}
