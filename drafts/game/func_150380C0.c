// func_150380C0 (src/game/game_64120.c): stage 1: score=none; not worked this round, old candidate text from the retired pipeline (CURRENT 5123).
s32 func_150380C0(f32 *output, s32 arg1, s32 arg2, s32 ownerIndex, f32 arg4,
                   s32 preferredType, f32 *bestDistance, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10) {
    s32 index;
    f32 distance;
    f32 dx;
    f32 dz;
    f32 dy;
    s32 found;
    f32 radius;
    s32 type;
    s32 ownerLink;
    s32 includeSameType;
    s32 excludedType;
    Game64120Record *owner;
    Game64120Record *record;
    s32 candidateType;

    found = -1;
    includeSameType = 1;
    excludedType = -1;
    if (D_800C35EA == 1 || *((u8 *)&D_800C35EA + 1) == 1) {
        dx = D_8009863C;
        output[0] = dx;
        output[1] = dx;
        output[2] = dx;
        return 0;
    }
    owner = &D_800CC2D0[ownerIndex];
    type = owner->pad0[4];
    ownerLink = ownerIndex + 1;
    if (type == 5 || type == 0xAD || type == 0xAE || type == 0xAF) {
        includeSameType = 0;
    }
    if (type == 0x2D) {
        excludedType = 0x2C;
    }
    index = 0;
    if (arg9 == 0) {
        radius = (f32)(owner->pad1D8[0x65] * 8);
        radius = radius * radius;
    } else {
        radius = D_80098640;
    }
    for (record = D_800CC2D0; index != 0x19; index++, record++) {
        if (*(s32 *)record == 0) {
            continue;
        }
        candidateType = record->pad0[4];
        if (candidateType == 0xFF) {
            continue;
        }
        if (index == ownerIndex) {
            continue;
        }
        if (ownerLink == record->pad1C[0x49]) {
            continue;
        }
        if (index + 1 != owner->pad1C[0x49] &&
            (includeSameType != 0 || type != candidateType) &&
            excludedType != candidateType &&
            ((arg8 == 0 && (*(u16 *)((u8 *)owner + 0x2F8) & 7) != 4) ||
             record->pad1C[0x10B] != 0xFF) &&
            ((*(u16 *)((u8 *)owner + 0x2F8) & 7) != 5 ||
             record->pad1C[0x10B] == 0xFF)) {
            dx = *(f32 *)((u8 *)owner + 0x14) - *(f32 *)((u8 *)record + 0x14);
            dz = *(f32 *)((u8 *)owner + 0x1C) - *(f32 *)((u8 *)record + 0x1C);
            dy = owner->y - record->y;
            distance = (dx * dx) + (dz * dz) + (dy * dy);
            if (index == owner->pad1D8[0x4A] &&
                (owner->pad1D8[0x4B] == 1 || owner->pad1D8[0x4B] == 0xC)) {
                distance = 0.0f;
            }
            if ((distance < radius && distance < *bestDistance) ||
                preferredType == candidateType) {
                if (func_15037698(ownerIndex, arg1, arg2,
                                  (f32)*(s16 *)((u8 *)record + 0x1A4),
                                  (f32)*(s16 *)((u8 *)record + 0x1AA),
                                  (f32)*(s16 *)((u8 *)record + 0x1A8),
                                  output, arg4, arg7, arg10) != 0) {
                    *bestDistance = distance;
                    found = index;
                    if (preferredType == record->pad0[4]) {
                        break;
                    }
                }
            }
        }
    }
    if (found != -1) {
        return D_800CC40B[found * sizeof(Game64120Record)] + 1;
    }
    dx = D_80098644;
    output[0] = dx;
    output[1] = dx;
    output[2] = dx;
    return 0;
}
