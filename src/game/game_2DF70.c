#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_2DF70.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_2DF70.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15000AD0
 * - func_15001460
 * - func_15001A08
 * - func_15002248
 * - func_150028BC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    s32 w0;
    s32 w1;
} ConkerGfx;

extern signed char D_800D9E64;
extern s8 *nodeBufferCursor;
s32 func_150027F8();

void func_15000AC0(void) {
    D_800D9E64 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15000AD0.s")
typedef struct {
    u32 w0;
    u32 w1;
} R5BCmd;

typedef struct {
    s16 v[3];
} R5BTri;

typedef struct {
    s16 minX;
    s16 minZ;
    s16 maxX;
    s16 maxZ;
} R5BBoundsXZ;

typedef struct {
    s16 *p[3];
} R5BVtxTri;

typedef struct {
    s16 min;
    s16 max;
} D2G1BoundsY;

extern s32 D_800D2C28[];
extern u8 objectCollisionPass;
extern s32 pendingTriangleCount;
extern R5BVtxTri *collisionTriangles;
extern R5BBoundsXZ *collisionTriangleBounds;
extern D2G1BoundsY *D_800DBE44;
extern u8 D_800DBE63;

void func_15001460(R5BCmd *commands) {
    s32 commandIndex;
    s32 triangleCount;
    s32 axis;
    s32 opcode;
    s32 decodedIndex;
    s32 decodedCount;
    u32 vertexAddress;
    s16 vtxCount;
    s32 slot;
    s16 *vtx[32];
    s32 k;
    R5BTri tri[4];
    s16 min[3];
    s16 max[3];

    if (commands == 0) {
        return;
    }
    commandIndex = 0;
    triangleCount = pendingTriangleCount;
    if (*(s8 *)(commands + commandIndex) != -0x21) {
        do {
            decodedCount = 0;
            opcode = *(s8 *)(commands + commandIndex);
            if ((opcode >> 4) == 1) {
                tri[0].v[0] = ((commands + commandIndex)->w1 >> 25) & 0x1F;
                tri[0].v[1] = ((commands + commandIndex)->w1 >> 20) & 0x1F;
                tri[0].v[2] = ((commands + commandIndex)->w1 >> 15) & 0x1F;
                tri[1].v[0] = ((commands + commandIndex)->w1 >> 10) & 0x1F;
                tri[1].v[1] = ((commands + commandIndex)->w1 >> 5) & 0x1F;
                tri[1].v[2] = (commands + commandIndex)->w1 & 0x1F;
                tri[2].v[0] = ((commands + commandIndex)->w0 >> 10) & 0x1F;
                tri[2].v[1] = ((commands + commandIndex)->w0 >> 5) & 0x1F;
                tri[2].v[2] = (commands + commandIndex)->w0 & 0x1F;
                tri[3].v[0] = ((commands + commandIndex)->w0 >> 23) & 0x1F;
                tri[3].v[1] = ((commands + commandIndex)->w0 >> 18) & 0x1F;
                tri[3].v[2] = (((commands + commandIndex)->w1 >> 30) & 3) | (((commands + commandIndex)->w0 >> 13) & 0x1C);
                decodedCount = 4;
            } else if (opcode == 6) {
                tri[0].v[0] = ((commands + commandIndex)->w0 >> 17) & 0x1F;
                tri[0].v[1] = ((commands + commandIndex)->w0 >> 9) & 0x1F;
                tri[0].v[2] = ((commands + commandIndex)->w0 >> 1) & 0x1F;
                tri[1].v[0] = ((commands + commandIndex)->w1 >> 17) & 0x1F;
                tri[1].v[1] = ((commands + commandIndex)->w1 >> 9) & 0x1F;
                tri[1].v[2] = ((commands + commandIndex)->w1 >> 1) & 0x1F;
                decodedCount = 2;
            } else if (opcode == 1) {
                vertexAddress = (commands + commandIndex)->w1;
                if (((vertexAddress >> 24) & 0xF) != 0) {
                    vertexAddress = D_800D2C28[(vertexAddress >> 24) & 0xF] + vertexAddress - (objectCollisionPass << 24);
                }
                vtxCount = ((s32)(commands + commandIndex)->w0 >> 12) & 0xFF;
                opcode = (s16)(((s32)(commands + commandIndex)->w0 >> 1) & 0x7F); // FAKE: opcode is reused for the vertex start index; a separate local gives fdiff 1
                opcode = (s16)(opcode - vtxCount);
                for (slot = opcode; slot < vtxCount; slot++) {
                    vtx[slot] = (s16 *)vertexAddress;
                    vertexAddress += 0x10;
                }
            } else {
                if (opcode == 5) {
                    for (k = 0; k < 3; k++) {
                        tri[0].v[k] = ((u8 *)(commands + commandIndex))[1 + k] >> 1;
                    }
                    decodedCount = 1;
                }
            }
            for (decodedIndex = 0; decodedIndex < decodedCount; decodedIndex++) {
                if ((u32)vtx[0] >= 0x100001) {
                    for (axis = 0; axis < 3; axis++) {
                        if (D_800DBE63 == 0) {
                            min[axis] = max[axis] = vtx[tri[decodedIndex].v[0]][axis];
                            for (k = 1; k < 3; k++) {
                                if (vtx[tri[decodedIndex].v[k]][axis] < min[axis]) {
                                    min[axis] = vtx[tri[decodedIndex].v[k]][axis];
                                } else if (max[axis] < vtx[tri[decodedIndex].v[k]][axis]) {
                                    max[axis] = vtx[tri[decodedIndex].v[k]][axis];
                                }
                                if (vtx[tri[decodedIndex].v[k]][axis] < min[axis]) { // FAKE: the min/max test is written twice per vertex; one copy gives fdiff 1
                                    min[axis] = vtx[tri[decodedIndex].v[k]][axis];
                                } else if (max[axis] < vtx[tri[decodedIndex].v[k]][axis]) {
                                    max[axis] = vtx[tri[decodedIndex].v[k]][axis];
                                }
                            }
                        } else {
                            min[axis] = -0x8000;
                            max[axis] = 0x7FFF;
                        }
                    }
                }
                for (axis = 0; axis < 3; axis++) {
                    collisionTriangles[triangleCount].p[axis] = vtx[tri[decodedIndex].v[axis]];
                }
                collisionTriangleBounds[triangleCount].minX = min[0];
                collisionTriangleBounds[triangleCount].maxX = max[0];
                collisionTriangleBounds[triangleCount].minZ = min[2];
                collisionTriangleBounds[triangleCount].maxZ = max[2];
                D_800DBE44[triangleCount].min = min[1];
                D_800DBE44[triangleCount].max = max[1];
                triangleCount++;
            }
            commandIndex++;
        } while (*(s8 *)(commands + commandIndex) != -0x21);
    }
    pendingTriangleCount = triangleCount;
}
extern s32 totalTriangleCount;
extern s32 currentLevel;
extern s32 slotTriangleCount[];
extern s32 D_800DBE1C[3];
extern s32 D_800DBE20;
extern s32 D_800DBE24;
extern s32 D_800B0DC0[];
extern s32 D_800B0DC4;
extern s32 D_800B0DC8;
extern s32 D_80091C04[];
s32 func_10003C40(s32, s32, s32, s32);

void func_15001970(void) {
    s32 buffer;
    s32 size;
    s32 base;

    totalTriangleCount = 0;
    D_800DBE63 = 0;
    slotTriangleCount[0] = 0;
    D_800DBE1C[0] = 0;
    D_800DBE20 = 0;
    size = D_80091C04[currentLevel];
    D_800DBE24 = 0;
    buffer = func_10003C40(size, 1, 0, 0);
    D_800B0DC0[0] = buffer;
    base = D_800B0DC0[0]; // FAKE: base re-reads the global just stored from buffer; using buffer gives fdiff 1
    D_800B0DC8 = size + base;
    D_800B0DC4 = buffer;
}
extern s32 D_80000308;
extern s32 nodeCount;
extern s32 D_800B0DD0;
extern s32 nodeBuffer;
extern s16 D_800DBE30;
extern s16 D_800DBE32;
extern s16 D_800DBE34;
extern s16 D_800DBE36;
extern s32 D_80091AF0[];
extern u8 D_A0000000;
void func_10023720(s32);
void func_10023764(s32);
s32 func_10003C40(s32, s32, s32, s32);

void func_15001A08(void) {
    s32 size;
    u32 stat;
    s32 romWord;
    s32 pad;

    size = D_80091AF0[currentLevel];
    func_10023720(size);
    /* Wait for the PI (PI_STATUS_REG, KSEG1), then read the ROM word at 0xD24 uncached. */
    stat = *(volatile u32 *)0xA4600010;
    while (stat & 3) {
        stat = *(volatile u32 *)0xA4600010;
    }
    romWord = *(volatile s32 *)((D_80000308 | 0xB0000D24) | 0xA0000000);
    func_10023764(size);
    if (romWord != 0x98CCE31A) {
        size *= 2;
    }
    nodeBuffer = func_10003C40(size, 1, 0, 0);
    nodeBufferCursor = (s8 *)nodeBuffer;
    nodeCount = 0;
    D_800B0DD0 = 0;
    D_800DBE30 = 0;
    D_800DBE32 = 0;
    D_800DBE34 = 0;
    D_800DBE36 = 0;
}

void D_15001B08(void) {
}

s16 *func_15001B10(void) {
    s16 *node;

    nodeBufferCursor = (s8 *)(((s32)nodeBufferCursor + 3) & ~3);
    node = (s16 *)nodeBufferCursor;
    nodeCount += 1;
    *(s16 *)((u8 *)node + 0xC) = 0;
    *(s16 *)((u8 *)node + 4) = 0;
    nodeBufferCursor += 0xE;
    return node;
}
void func_15001B5C(u8 value) {
    *nodeBufferCursor = value;
    nodeBufferCursor += 1;
}
void func_15001B8C(u16 word) {
    s32 value;
    u16 low;

    value = word & 0xFFFF;
    *nodeBufferCursor = value >> 8;
    low = value;
    *(nodeBufferCursor + 1) = low;
    nodeBufferCursor += 2;
}
void collisionSelectSet();
void *func_15001DE0(s32, s32, s32, s32, s32, s16 *);
void func_15002560(void *, void *);
void func_10004074(s32);
extern s32 lastSlotTriangleCount;
extern void *D_800DBE08[];
extern s32 D_800B0DD4;
extern s16 D_800B0DD8;

void func_15001BC8(s32 index, s16 *outNodeCount, s16 *outLeafCount) {
    s16 *sp20;
    s16 *list;
    s16 *cursor;
    s32 i;
    void *root;

    collisionSelectSet(index);
    D_800B0DD8 = 0xA;
    D_800B0DD4 = 0x200;
    list = (s16 *)func_10003C40((lastSlotTriangleCount + 1) << 1, 1, 0, 0);
    i = 0;
    list[0] = (s16)lastSlotTriangleCount;
    if (lastSlotTriangleCount > 0) {
        cursor = list;
        do {
            cursor[1] = (s16)i;
            i += 1;
            cursor += 1;
        } while (i < lastSlotTriangleCount);
    }
    sp20 = list; // FAKE: sp20 is a pointer copy of list freed after the build; freeing list directly gives fdiff 1
    root = func_15001DE0(0, 0, 0x8000, 0x8000, 0, list);
    D_800DBE08[index] = root;
    func_15002560(root, 0);
    func_10004074((s32)sp20);
    if (outNodeCount != 0) {
        *outNodeCount = (s16)nodeCount;
    }
    if (outLeafCount != 0) {
        *outLeafCount = (s16)D_800B0DD0;
    }
}
s16 *func_15001B10(void);
void func_15002008(s32, s32, s32, s32, s16 *);

void func_15001CEC(s32 index) {
    s16 *root;
    s16 *list;
    s16 *cursor;
    s32 i;

    collisionSelectSet(index);
    root = func_15001B10();
    D_800DBE08[index] = root;
    root[0] = -0x8000;
    root[1] = 0x7FFF;
    root[2] = 0;
    ((u16 *)root)[3] = 0x8000;
    root[4] = 0;
    root[5] = 0;
    root[6] = 0;
    list = (s16 *)func_10003C40((lastSlotTriangleCount + 1) << 1, 1, 0, 0);
    i = 0;
    list[0] = (s16)lastSlotTriangleCount;
    if (lastSlotTriangleCount > 0) {
        cursor = list;
        do {
            cursor[1] = (s16)i;
            i += 1;
            cursor += 1;
        } while (i < lastSlotTriangleCount);
    }
    func_15002008(-0x8000, 0x8000, -0x8000, 0x8000, list);
    func_10004074((s32)list);
}
s32 func_15002248(s32, s32, s32, s32, s32 *, s32 *, s16 *, s16 **); /* extern */

void *func_15001DE0(s32 x, s32 y, s32 w, s32 h, s32 arg4, s16 *list) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 count;
    s32 flags;
    s32 minCount;
    s32 minSize;
    s16 *node;
    s16 *child0;
    s16 *child1;
    s16 *child2;
    s16 *child3;
    s16 *sub;

    minCount = (u16)D_800B0DD8;
    minSize = D_800B0DD4;
    left = x - w;
    right = x + w;
    top = y - h;
    bottom = y + h;
    if (func_15002248(left, right, top, bottom, &count, &flags, list, &sub) < minCount || w < minSize) {
        node = func_15001B10();
        D_800B0DD0++;
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        node[6] = 0;
        func_15002008(left, right, top, bottom, sub);
    } else {
        node = func_15001B10();
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        child0 = func_15001DE0(x - (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        node[6] = (u8 *)child0 - (u8 *)node;
        child1 = func_15001DE0(x - (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child0[2] = (u8 *)child1 - (u8 *)child0;
        child2 = func_15001DE0(x + (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child1[2] = (u8 *)child2 - (u8 *)child1;
        child3 = func_15001DE0(x + (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child2[2] = (u8 *)child3 - (u8 *)child2;
    }
    func_10004074((s32)sub);
    return node;
}

typedef struct Game76710CallArgs {
    s32 words[9];
} Game76710CallArgs;

s32 func_15049260(Game76710CallArgs);
void func_150492CC(f32, f32, f32);

void func_15002008(s32 left, s32 right, s32 top, s32 bottom, s16 *list) {
    s32 i;
    s32 count;
    s32 index;
    s32 previous;
    s32 delta;
    s32 j;
    s16 **src;
    Vec3f tri[3];

    previous = -1;
    count = (u16)list[0];
    func_150492CC((f32)(right - left), 32000.0f, (f32)(bottom - top));
    for (i = 1; i <= count; i++) {
        index = (u16)list[i];
        src = collisionTriangles[index].p;
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - (left + right) / 2;
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - (top + bottom) / 2;
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        if (func_15049260(*(Game76710CallArgs *)tri) == 0) {
            delta = index - previous;
            if (previous == -1) {
                func_15001B8C(index | 0x8000);
            } else if (delta < 0x80) {
                func_15001B5C(delta);
            } else {
                func_15001B8C(index | 0x8000);
            }
            previous = index;
        }
    }
    func_15001B5C(0);
}

extern s32 maxPlayerIndex;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15002248 CURRENT (3769) */
s32 func_15002248(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                 s32 *arg4, s32 *arg5, s16 *arg6, s16 **arg7) {
    s32 i;
    f32 *end;
    s32 count;
    s32 total;
    u16 index;
    s16 *output;
    s32 lowMask;
    s32 highMask;
    s32 initialized;
    s32 minimum;
    s32 maximum;
    s16 *bounds;
    Game76710CallArgs triangle;
    s16 *cursor;
    f32 *position;
    s16 **source;
    s16 *point;

    highMask = 1 << (maxPlayerIndex + 1);
    lowMask = highMask - 1;
    highMask = -highMask;
    func_150492CC((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    count = 0;
    total = (u16)*arg6 + 1;
    output = (s16 *)func_10003C40(total * 2, 1, 0, 0);
    *arg7 = output;
    *arg4 = 0;
    *arg5 = 0;
    initialized = 0;
    i = 1;
    cursor = arg6 + 1;
    end = (f32 *)(&triangle + 1);
    if (total >= 2) {
        do {
            index = (u16)*cursor;
            position = (f32 *)triangle.words;
            source = (s16 **)((u8 *)collisionTriangles + index * 12);
            do {
                point = *source;
                if ((u32)point >= 0x80000001U) {
                    position[0] = (f32)(point[0] - ((arg0 + arg1) >> 1));
                    position[1] = (f32)(*source)[1];
                    position[2] = (f32)((*source)[2] - ((arg2 + arg3) >> 1));
                } else {
                    position[0] = 0.0f;
                    position[1] = 0.0f;
                    position[2] = 0.0f;
                }
                position += 3;
                source++;
            } while (position != end);
            if (func_15049260(triangle) == 0) {
                count++;
                output[count] = index;
                if (initialized != 0) {
                    bounds = D_800DBE44 + index * 2;
                    minimum = (bounds[0] - lowMask) & highMask;
                    if (minimum < *arg4) {
                        *arg4 = minimum;
                        bounds = D_800DBE44 + index * 2;
                    }
                    maximum = ((bounds[1] + lowMask) & highMask) + lowMask;
                    if (*arg5 < maximum) {
                        *arg5 = maximum;
                    }
                } else {
                    initialized = 1;
                    *arg4 = (D_800DBE44[index * 2] - lowMask) & highMask;
                    *arg5 = ((D_800DBE44[index * 2 + 1] + lowMask) & highMask) + lowMask;
                }
            }
            i++;
            cursor++;
        } while (i != total);
    }
    output[0] = count;
    return count;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15002248 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_15002248.s")
void func_15002560(void *node, void *next) {
    s32 offset;
    u8 *nextChild;
    u8 *child;

    for (;;) {
        if (node == 0) {
            break;
        }
        if (*(s16 *)((u8 *)node + 4) == 0) {
            offset = next != 0 ? (u8 *)next - (u8 *)node : 0;
            *(s16 *)((u8 *)node + 4) = offset;
        }
        offset = *(s16 *)((u8 *)node + 0xC);
        if (offset == 0) {
            break;
        }
        child = (u8 *)node + offset;
        if (*(s16 *)((u8 *)child + 4) != 0) {
            do {
                nextChild = child;
                nextChild += *(s16 *)((u8 *)child + 4);
                func_15002560(child, nextChild);
                child = nextChild;
            } while (*(s16 *)((u8 *)nextChild + 4) != 0);
        }
        node = child;
    }
}
extern s32 D_800BE5D0;
extern s16 levelCollisionNodeCount;
extern s16 levelCollisionLeafCount;
extern s16 D_800DBE28;
s32 func_1502B5C8(u32 *, s32, s32, s32);
void func_150183D0(s16, s32, s32, s32);

void func_150025FC(void) {
    s32 temp_v0;
    s32 sp20;
    s32 sp1C;
    s32 temp_a3;

    sp20 = (s32)levelCollisionLeafCount;
    temp_v0 = levelCollisionNodeCount;
    D_800DBE28 = (s16)((((temp_v0 + 7) / 8) + 0xF) & 0xFFF0);
    sp1C = func_1502B5C8(0, 2, 5, currentLevel * 2);
    temp_a3 = func_1502B5C8(0, 2, 5, (currentLevel * 2) + 1);
    if (sp1C == 0) {
        D_800BE5D0 = 0;
        return;
    }
    func_150183D0(D_800DBE28, sp20, sp1C, temp_a3);
    func_10004074(temp_a3);
}
extern s32 D_800DBE1C[3];

void collisionSetBegin(s32 slot) {
    pendingTriangleCount = 0;
    collisionSelectSet(slot);
}
void collisionSetCommit(s32 slot) {
    slotTriangleCount[slot] = pendingTriangleCount;
    lastSlotTriangleCount = pendingTriangleCount;
    totalTriangleCount += pendingTriangleCount;
}
void collisionSetAddCommands(s32 commands) {
    pendingTriangleCount += func_150027F8(commands);
}
extern s32 D_800DBDD8[];
extern s32 D_800DBDE8[];
extern s32 D_800DBDF8[];
extern s32 D_800DBE50;

void func_15002754(void) {
    D_800B0DC0[0] = (D_800B0DC0[0] + 3) & ~3;
    D_800DBDD8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += pendingTriangleCount * 12;
    D_800DBDE8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += pendingTriangleCount * 8;
    D_800DBDF8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += pendingTriangleCount * 4;
    collisionSelectSet(D_800DBE50);
    pendingTriangleCount = 0;
}
s32 func_150027F8(ConkerGfx *commands) {
    s32 index;
    s32 count;
    s32 opcode;

    if (commands == 0) {
        return 0;
    }

    index = 0;
    count = 0;
    for (opcode = *(s8 *)commands; opcode != -0x21; opcode = *(s8 *)&commands[index]) {
        if ((opcode >> 4) == 1) {
            count += 4;
        } else if (opcode == 6) {
            count += 2;
        } else if (opcode == 5) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

s32 func_15002878(void) {
    s32 value;
    s32 maximum;
    s32 i;

    maximum = slotTriangleCount[0];
    i = 0;
    do {
        value = D_800DBE1C[i];
        if (maximum < value) {
            maximum = value;
        }
        i++;
    } while ((void *)&D_800DBE28 != (void *)&D_800DBE1C[i]);
    return maximum;
}

#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_150028BC.s")
extern u8 multiplayerActive;
extern f32 D_800DBE64;

void func_15002F40(s32 level) {
    if ((level == 0x32) || (level == 0x33)) {
        D_800DBE64 = 150.0f;
        return;
    }
    if (multiplayerActive != 0) {
        D_800DBE64 = 85.0f;
        return;
    }
    D_800DBE64 = 50.0f;
}

s32 func_15002FA0(s32 value) {
    return value ^ 0xF0F0F0F0;
}

extern s32 activityCode;
extern s8 humanPlayerCount;
extern void *levelSettings;
extern u8 D_800D2F3C;
extern s32 D_800D2F40;
s32 func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
void func_150AD770(void);
void func_151EF040(s32, s32 *);

void func_15002FB4(s32 arg0) {
    s32 sp3C;
    s32 sp38;
    u32 sp34;
    struct {
        s32 value;
        s32 pad;
    } sp2CState;
    u8 temp_v1;

    sp3C = func_1502B6BC(&sp34, 0, &sp38, 2, 0x15, arg0);
    if ((sp38 != 0) && ((*(s32 *)((u8 *)sp3C + 4) << 8) != 0)) {
        levelSettings = *(void **)sp3C;
        if (sp34 == 0) {
            activityCode = 0x0C000037;
            func_150AD770();
        }
        if (levelSettings == 0) {
            activityCode = 0x0C000037;
            func_150AD770();
        }
    }
    func_151EF040(func_15002FA0(0x40F0FAAC), &sp2CState.value);
    sp2CState.value = func_15002FA0(sp2CState.value);
    if (sp2CState.value != -0x184FF0F7) {
        *((u8 *)levelSettings + 0x12) = (u8)((u32)*((u8 *)levelSettings + 0x12) >> 1);
    }
    temp_v1 = *((u8 *)levelSettings + 0x12);
    if (temp_v1 != 0) {
        D_800D2F3C = temp_v1;
        D_800D2F40 = *(s32 *)((u8 *)sp3C + 8);
    } else {
        D_800D2F3C = 0;
        D_800D2F40 = 0;
    }
    if ((humanPlayerCount >= 2) && (*((u8 *)levelSettings + 8) == 4)) {
        *((u8 *)levelSettings + 8) = 2;
    }
}

void D_1500310C(void) {
}
