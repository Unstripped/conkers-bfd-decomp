// func_1517BBAC (src/game/game_1A89B0.c): stage 3: full=1230 text=1161 reloc=53 shape=441 (a variant with camDist folded into k and a u16 frame local scored 1197, frame layout wrong); D11L first pass. C follows the asm block for block (yaw->axis/dir, binary search on recordTable, alloc with else-return before the main loop, texture load/step fill, Vtx setup, phase update, spark roll, sin/cos vertex loop); 1242 vs 1287 insns. Locals now reproduce the target homes (i 0xD4, phase 0xBC, dir 0xB8, axis 0xB4, maxX..minZ 0xAE-0xA8, step 0x90, locals end 0x70 incl. cfe u8/s16 chain temps); frame still 0xE0 vs 0xD8 because uopt keeps one more spill temp. Remaining = regalloc: target colours &billboardVertexBuffers in fp, &recordTable in s7, &drawBufferIndex in t4 (rematerialised after calls) and keeps i in t5 spilled to its home; ours colours constant 26 into a saved reg (multu slot*26, break-checked div in the spark roll). Non-pingpong phase loop: target peels k=0 and unrolls 3 off a base pointer (Q0410); k/count counter, k-range, explicit and compound-test forms all give a 2x unroll or folded offsets. draw-hook test: target beqz v0,colors; b continue (as1-threaded general if), ours bnez v0,continue.
typedef struct D11LSlotTexture {
    s32 rom;
    s32 size;
    s32 buffer;
    u8 loaded;
    u8 padD[3];
} D11LSlotTexture;

typedef struct D11LResourceInfo {
    u8 flags;
    u8 frames;
    u16 length;
    s16 x;
    s16 y;
    u8 width;
    u8 pad9;
} D11LResourceInfo;

typedef struct D11LCreationChoice {
    s16 creator;
    s16 count;
} D11LCreationChoice;

/* recordCreators[].draw (+4 in the 12-byte creator records) */
typedef struct D11LCreatorDraw {
    s32 (*draw)(Game36680Record *, Vtx *, s32 *, u8 *);
    u8 pad4[8];
} D11LCreatorDraw;

extern s32 recordCount;
extern u32 billboardQuadLimit;
extern Vtx *billboardVertexBuffers[];
extern u8 drawBufferIndex;
extern f32 D_800A7240;
extern f32 D_800A7244;
extern u32 D_800DDC40[];
extern u8 slotResourceId[];
extern D11LResourceInfo recordResourceInfo[];
extern s16 recordFramePhases[];
extern u8 slotCreationChoiceSet[];
extern D11LCreationChoice recordCreationChoices[][8];
extern D11LCreatorDraw D_8008CEBC[];
extern u8 D_800DDBE0[];
extern u8 D_800DDBF0[];
extern s16 slotTexCoordMax[][2];
extern u8 gamePaused;
extern u8 slotFrameCount[];
extern s32 slotPingPongMask;
extern s32 slotRandomReverseMask;
extern u8 slotPhaseReverseBits[];
extern s32 frameTicks;
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void *func_10003C40(s32, s32, s32, s32);
s32 func_10003C6C(s32, s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
void func_100043B4(s32, s32);
s32 func_150AD9A0(s32, s32, s32);
void func_15170500(s32, s32, s32, s32, s32, s32, s32);

void func_1517BBAC(s32 x, s32 y, s32 z, s32 radius, f32 yaw, s32 camX, s32 camY, s32 camZ) {
    s32 i;
    s32 low;
    s32 high;
    s32 mid;
    u32 count;
    s32 dist;
    s32 phase;
    s32 dir;
    s32 axis;
    s32 slot;
    s16 maxX;
    s16 minX;
    s16 maxZ;
    s16 minZ;
    s32 k;
    s32 limit;
    s32 camDist;
    s32 size;
    Game36680Record *rec;
    s32 step;
    Vtx *v;
    s16 sine;
    u8 color;
    f32 cosine;
    s32 dx;
    s32 dz;
    s32 height;

    billboardQuadsDrawn = 0;
    dir = 1;
    maxX = x + radius;
    minX = x - radius;
    maxZ = z + radius;
    minZ = z - radius;
    high = recordCount - 1;
    axis = 1;
    low = 0;
    mid = 0;
    if ((yaw > 45.0f && yaw < 135.0f) || (yaw > 225.0f && yaw < D_800A7240)) {
        axis = 0;
        if (yaw > 180.0f) {
            dir = -1;
        }
    } else if (yaw > 90.0f && yaw < 270.0f) {
        dir = -1;
    }
    if (axis != recordSortAxis) {
        recordSortAxis = axis;
        recordTableSort(0, high);
    }
    while (low <= high) {
        mid = (low + high) / 2;
        if (axis == 0) {
            if (dir == 1) {
                if (minX < recordTable[mid].x) {
                    high = mid - 1;
                } else if (recordTable[mid].x < minX) {
                    low = mid + 1;
                } else if (minX == recordTable[mid].x) {
                    break;
                }
            } else {
                if (maxX < recordTable[mid].x) {
                    high = mid - 1;
                } else if (recordTable[mid].x < maxX) {
                    low = mid + 1;
                } else if (maxX == recordTable[mid].x) {
                    break;
                }
            }
        } else {
            if (dir == 1) {
                if (minZ < recordTable[mid].z) {
                    high = mid - 1;
                } else if (recordTable[mid].z < minZ) {
                    low = mid + 1;
                } else if (minZ == recordTable[mid].z) {
                    break;
                }
            } else {
                if (maxZ < recordTable[mid].z) {
                    high = mid - 1;
                } else if (recordTable[mid].z < maxZ) {
                    low = mid + 1;
                } else if (maxZ == recordTable[mid].z) {
                    break;
                }
            }
        }
    }
    for (i = 0; i < 15; i++) {
        D_800DDC40[i] = 0x7FFF;
    }
    i = mid;
    if ((axis == 0 && ((dir == 1 && mid < recordCount && recordTable[mid].x < maxX) ||
                       (dir == -1 && mid >= 0 && minX < recordTable[mid].x))) ||
        (axis != 0 && ((dir == 1 && mid < recordCount && recordTable[mid].z < maxZ) ||
                       (dir == -1 && mid >= 0 && minZ < recordTable[mid].z)))) {
        count = (u32)recordCount < billboardQuadLimit ? recordCount : billboardQuadLimit;
        if ((billboardVertexBuffers[drawBufferIndex] = func_10003C40(count << 6, 4, 2, 0)) == NULL) {
            return;
        }
    } else {
        billboardVertexBuffers[drawBufferIndex] = NULL;
        return;
    }
    for (count = 0; count < billboardQuadLimit &&
                    ((axis == 0 && ((dir == 1 && i < recordCount && recordTable[i].x < maxX) ||
                                    (dir == -1 && i >= 0 && minX < recordTable[i].x))) ||
                     (axis != 0 && ((dir == 1 && i < recordCount && recordTable[i].z < maxZ) ||
                                    (dir == -1 && i >= 0 && minZ < recordTable[i].z))));
         i += dir) {
        rec = &recordTable[i];
        dist = func_150AD9A0(rec->x - x, rec->y - y, rec->z - z);
        if (dist >= radius) {
            continue;
        }
        rec = &recordTable[i];
        slot = rec->type & 0xF;
        if ((u32)dist < D_800DDC40[slot]) {
            D_800DDC40[slot] = dist;
        }
        camDist = func_150AD9A0(rec->x - camX, rec->y - camY, rec->z - camZ);
        if (camDist < 141) {
            continue;
        }
        if (camDist < 240) {
            dist = radius - (radius - dist) * (camDist - 140) / 100;
        }
        if (D_800DD478[slot * 26] == 0) {
                        if (((D11LSlotTexture *)&D_800DDA90)[slot].rom != 0) {
                size = recordResourceInfo[slotResourceId[slot]].frames * recordResourceInfo[slotResourceId[slot]].length;
                if ((((D11LSlotTexture *)&D_800DDA90)[slot].buffer = func_10003C6C(((D11LSlotTexture *)&D_800DDA90)[slot].size, 1, 2, 1, 0)) != 0) {
                    if ((D_800DD478[slot * 26] = func_10003C6C(size, 4, 1, 0, 0)) != 0) {
                        func_10004514(((D11LSlotTexture *)&D_800DDA90)[slot].rom, ((D11LSlotTexture *)&D_800DDA90)[slot].buffer, ((D11LSlotTexture *)&D_800DDA90)[slot].size, 1);
                        ((D11LSlotTexture *)&D_800DDA90)[slot].loaded = 1;
                        step = recordResourceInfo[slotResourceId[slot]].length;
                        for (k = 1; k < 26; k++) {
                            D_800DD478[slot * 26 + k] = D_800DD478[slot * 26 + k - 1] + step;
                        }
                    } else {
                        func_10004074(((D11LSlotTexture *)&D_800DDA90)[slot].buffer);
                    }
                }
            }
        } else {
                        if (((D11LSlotTexture *)&D_800DDA90)[slot].loaded == 0) {
                ((D11LSlotTexture *)&D_800DDA90)[slot].loaded = 1;
                func_100043B4(D_800DD478[slot * 26], 4);
            }
        }
        v = &billboardVertexBuffers[drawBufferIndex][count * 4];
        rec = &recordTable[i];
        phase = recordFramePhases[rec->frame];
        if (phase < 0) {
            phase = 0;
        }
        if (D_800DD470[0] != 0) {
            if (func_150AD9A0(rec->x - D_800DD470[0], rec->y - D_800DD470[1], rec->z - D_800DD470[2]) < 80 &&
                slotResourceId[slot] == 0) {
                rec = &recordTable[i];
                if (rec->padB != 0x21) {
                    rec->padB = 0x21;
                    rec = &recordTable[i];
                    func_15170500(rec->x, rec->y + 0x44, rec->z, 0, 0, 0xFF, 0);
                }
            }
        }
        rec = &recordTable[i];
        if (rec->padB >= 0x21) {
            if (rec->padB >= 0x22) {
                rec->padB--;
                rec = &recordTable[i];
            }
            v[3].v.flag = rec->scaleY;
        } else {
            if (dist < 48 && slotResourceId[slot] == 0) {
                rec->padB = 0x22;
                rec = &recordTable[i];
                func_15170500(rec->x, rec->y + 0x44, rec->z, 0, 0, 0xFF, 0);
                rec = &recordTable[i];
            }
            v[3].v.flag = rec->scaleY;
        }
        v[2].v.flag = recordTable[i].scaleX;
        dist = (u32)(radius - dist) >> 1;
        if (dist >= 0x100) {
            dist = 0xFF;
        }
        v[0].v.cn[3] = dist;
        rec = &recordTable[i];
        if (D_8008CEBC[recordCreationChoices[slotCreationChoiceSet[slot]][rec->alpha].creator].draw != NULL) {
            if (D_8008CEBC[recordCreationChoices[slotCreationChoiceSet[slot]][rec->alpha].creator].draw(
                    &recordTable[i], v, &phase, &v[0].v.cn[3]) != 0) {
                continue;
            }
        } else {
            v[0].v.ob[0] = rec->x;
            v[0].v.ob[1] = recordTable[i].y;
            v[0].v.ob[2] = recordTable[i].z;
        }
        color = recordTable[i].type | 0x9F;
        v[0].v.cn[0] = v[0].v.cn[1] = v[0].v.cn[2] = color;
        v[1].v.cn[0] = v[1].v.cn[1] = v[1].v.cn[2] = color;
        v[2].v.cn[0] = v[2].v.cn[1] = v[2].v.cn[2] = color;
        v[3].v.cn[0] = v[3].v.cn[1] = v[3].v.cn[2] = color;
        v[1].v.cn[3] = v[2].v.cn[3] = v[3].v.cn[3] = v[0].v.cn[3];
        if (recordTable[i].padB >= 0x21) {
            v[0].v.flag = D_800DDBE0[slot] + slot * 26;
        } else {
            v[0].v.flag = slot * 26 + (phase >> 8);
        }
        v[1].v.flag = D_800DDBF0[slot];
        billboardVertexBuffers[drawBufferIndex][count * 4 + 1].v.tc[0] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.tc[0] = slotTexCoordMax[slot][0];
        billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.tc[1] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.tc[1] = slotTexCoordMax[slot][1];
        count++;
    }
    billboardQuadsDrawn = count;
    if (gamePaused == 0) {
        for (i = 0; i < 15; i++) {
            limit = (slotFrameCount[i] << 8) - 1;
            if (limit <= 0x100) {
                continue;
            }
            if ((1 << i) & slotPingPongMask) {
                if ((1 << i) & slotRandomReverseMask) {
                    step = func_151EF610() % 10;
                    if (step == 0) {
                        slotPhaseReverseBits[i] |= func_151EF610() % 16;
                    } else if (step == 1) {
                        slotPhaseReverseBits[i] &= func_151EF610() % 16;
                    } else {
                        step = frameTicks << 5;
                    }
                } else {
                    step = frameTicks << 6;
                }
                for (count = 0; count < 4; count++) {
                    if (slotPhaseReverseBits[i] & (1 << count)) {
                        recordFramePhases[i * 4 + count] -= step;
                        if (recordFramePhases[i * 4 + count] <= 0) {
                            recordFramePhases[i * 4 + count] = -recordFramePhases[i * 4 + count];
                            slotPhaseReverseBits[i] ^= 1 << count;
                        }
                    } else {
                        recordFramePhases[i * 4 + count] += step;
                        if (recordFramePhases[i * 4 + count] >= limit) {
                            recordFramePhases[i * 4 + count] = limit * 2 - recordFramePhases[i * 4 + count];
                            slotPhaseReverseBits[i] ^= 1 << count;
                        }
                    }
                }
            } else {
                step = frameTicks * 48;
                for (k = 0; k < 4; k++) {
                    recordFramePhases[i * 4 + k] += step;
                    if (recordFramePhases[i * 4 + k] >= limit) {
                        recordFramePhases[i * 4 + k] -= limit;
                    }
                }
            }
        }
    }
    count = func_151EF610() % billboardQuadLimit;
    if (count < billboardQuadsDrawn) {
        v = &billboardVertexBuffers[drawBufferIndex][count * 4];
        if (v->v.flag % 26 == 0 && slotResourceId[v->v.flag / 26] == 0) {
            func_15170500(v->v.ob[0], v->v.ob[1] + 0x44, v->v.ob[2], 0, 1, 0xFF, 0);
        }
    }
    yaw *= D_800A7244;
    sine = func_15047C00(yaw) * 128.0f;
    cosine = func_15047D60(yaw);
    for (count = 0; count < billboardQuadsDrawn; count++) {
        height = billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.flag * 4;
        y = billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[1];
        z = billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[2];
        dx = ((s16)billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.flag * sine) >> 5;
        dz = ((s16)billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.flag * (s16)(cosine * 128.0f)) >> 5;
        billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[0] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.ob[0] = dx + billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[0];
        billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[1] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 1].v.ob[1] = y;
        billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[2] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.ob[2] = z - dz;
        billboardVertexBuffers[drawBufferIndex][count * 4 + 1].v.ob[0] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.ob[0] = billboardVertexBuffers[drawBufferIndex][count * 4].v.ob[0] - dx;
        billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.ob[1] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.ob[1] = height + y;
        billboardVertexBuffers[drawBufferIndex][count * 4 + 1].v.ob[2] =
            billboardVertexBuffers[drawBufferIndex][count * 4 + 2].v.ob[2] = dz + z;
        billboardVertexBuffers[drawBufferIndex][count * 4].v.tc[1] = 0;
        billboardVertexBuffers[drawBufferIndex][count * 4].v.tc[0] = billboardVertexBuffers[drawBufferIndex][count * 4].v.tc[1];
        billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.tc[0] = 0;
        billboardVertexBuffers[drawBufferIndex][count * 4 + 1].v.tc[1] = billboardVertexBuffers[drawBufferIndex][count * 4 + 3].v.tc[0];
    }
    D_800DD470[0] = 0;
}
