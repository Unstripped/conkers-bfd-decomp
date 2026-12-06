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

typedef struct {
    s16 position[3];
    u16 flag;
    s16 texcoord[2];
    u8 color[4];
} D9IVertex;

extern u8 viewClearColor[];
extern void *levelSettings;
extern u8 multiplayerActive;
extern s32 maxPlayerIndex;
extern s32 currentLevel;
extern void *D_800DBE80;
extern D9IVertex *D_800DBE88[][2];
extern u8 *D_800DBEB0;
extern u8 D_800DBEAB;
extern u8 D_800DBEAC;
extern u8 D_80038080;
extern s32 *D_800891BC[];
extern u8 *gameFlags;
s32 func_10003C40(s32, s32, s32, s32);
s32 func_1502B7F0(void **, s32, ...);
s32 textureResourceLoad(s32, s32 *, s32, s32);
void func_15111858(void);

void func_15000AD0(s32 level) {
    s32 i;
    s32 k;
    s32 vertexCount;
    u32 *texels;
    u32 rgba;
    s32 from[3];
    s32 to[3];
    s32 rgb[3];
    s32 bandStart;
    s32 bandEnd;
    s32 pad;

    viewClearColor[0] = ((u8 *)levelSettings)[5];
    viewClearColor[1] = ((u8 *)levelSettings)[6];
    viewClearColor[2] = ((u8 *)levelSettings)[7];
    if (multiplayerActive != 0 && ((u8 *)levelSettings)[8] == 4) {
        ((u8 *)levelSettings)[8] = 2;
    }
    if (((u8 *)levelSettings)[8] == 4) {
        if (maxPlayerIndex != 1) {
            vertexCount = 0x130;
        } else {
            vertexCount = 0x1C0;
        }
        for (i = 0; i <= maxPlayerIndex; i++) {
            D_800DBE88[i][0] = (D9IVertex *)func_10003C40(vertexCount * 32, 1, 2, 0);
            D_800DBE88[i][1] = D_800DBE88[i][0] + vertexCount;
        }
        func_1502B7F0(&D_800DBE80, 2, 0xD, ((u8 *)levelSettings)[9]);
        if (D_80038080 != 0) {
            for (i = 0; i < 0x168; i++) {
                textureResourceLoad(*D_800891BC[((u8 *)levelSettings)[9]] + i, 0, 0x3F, 0);
            }
        }
        D_800DBEB0 = (u8 *)func_10003C40((maxPlayerIndex + 1) * 0x80, 1, 2, 0);
        if (currentLevel == 0x3C) {
            D_800DBEAB = 1;
        } else {
            D_800DBEAB = 0;
        }
    } else if (((u8 *)levelSettings)[8] == 2) {
        D_800DBE80 = (void *)func_10003C40(0x1000, 1, 1, 0);
        texels = D_800DBE80;
        switch (currentLevel) {
        case 0:
        case 41:
        case 45:
        case 48:
            from[0] = 0;
            from[1] = 0;
            from[2] = 0xBF;
            bandEnd = 0xA7;
            to[0] = 0xD0;
            to[1] = 0xD5;
            to[2] = 0xFF;
            break;
        case 43:
            from[0] = 0;
            from[1] = 0;
            from[2] = 0;
            bandEnd = 0x85;
            to[0] = 0;
            to[1] = 0;
            to[2] = 0x5D;
            break;
        case 36:
            from[0] = 0;
            from[1] = 0;
            from[2] = 0;
            bandEnd = 0x7B;
            to[0] = 0;
            to[1] = 0;
            to[2] = 0x1F;
            break;
        default:
            from[0] = 0;
            from[1] = 0x67;
            from[2] = 0x38;
            bandEnd = 0x23;
            to[0] = 0xC8;
            to[1] = 0xD5;
            to[2] = 0x2E;
            break;
        }
        for (i = 0; i < bandEnd; i++) {
            for (k = 0; k < 3; k++) {
                rgb[k] = (to[k] - from[k]) * i / bandEnd + from[k];
            }
            rgba = (rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8);
            texels[i * 4 + 3] = rgba;
            texels[i * 4 + 2] = rgba;
            texels[i * 4 + 1] = rgba;
            texels[i * 4] = rgba;
        }
        switch (currentLevel) {
        case 0:
        case 41:
        case 45:
        case 48:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0xB1;
            to[0] = 0x12;
            to[1] = 0x4E;
            to[2] = 0x19;
            break;
        case 43:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0x9C;
            to[0] = 0x1C;
            to[1] = 0x15;
            to[2] = 0x93;
            break;
        case 36:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0xA2;
            to[0] = 3;
            to[1] = 0x1C;
            to[2] = 0x36;
            break;
        default:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0x63;
            to[0] = 0xFF;
            to[1] = 0x3E;
            to[2] = 0x12;
            break;
        }
        for (i = bandStart; i < bandEnd; i++) {
            for (k = 0; k < 3; k++) {
                rgb[k] = (to[k] - from[k]) * (i - bandStart) / (bandEnd - bandStart) + from[k];
            }
            rgba = (rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8);
            texels[i * 4 + 3] = rgba;
            texels[i * 4 + 2] = rgba;
            texels[i * 4 + 1] = rgba;
            texels[i * 4] = rgba;
        }
        switch (currentLevel) {
        case 0:
        case 41:
        case 45:
        case 48:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0xDD;
            to[0] = 0;
            to[1] = 0xC7;
            to[2] = 0;
            break;
        case 43:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0xB4;
            to[0] = 0xA;
            to[1] = 0x22;
            to[2] = 0xFF;
            break;
        case 36:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0xB7;
            to[0] = 0x21;
            to[1] = 0x24;
            to[2] = 0x31;
            break;
        default:
            from[0] = to[0];
            from[1] = to[1];
            from[2] = to[2];
            bandStart = bandEnd;
            bandEnd = 0xC8;
            to[0] = 0;
            to[1] = 0;
            to[2] = 0;
            break;
        }
        for (i = bandStart; i < bandEnd; i++) {
            for (k = 0; k < 3; k++) {
                rgb[k] = (to[k] - from[k]) * (i - bandStart) / (bandEnd - bandStart) + from[k];
            }
            rgba = (rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8);
            texels[i * 4 + 3] = rgba;
            texels[i * 4 + 2] = rgba;
            texels[i * 4 + 1] = rgba;
            texels[i * 4] = rgba;
        }
        for (i = bandEnd; i < 0x100; i++) {
            for (k = 0; k < 3; k++) {
                rgb[k] = to[k];
            }
            rgba = (rgb[0] << 24) | (rgb[1] << 16) | (rgb[2] << 8);
            texels[i * 4 + 3] = rgba;
            texels[i * 4 + 2] = rgba;
            texels[i * 4 + 1] = rgba;
            texels[i * 4] = rgba;
        }
        D_800DBEB0 = (u8 *)func_10003C40((maxPlayerIndex + 1) * 0x80, 1, 1, 0);
        for (i = 0; i <= maxPlayerIndex; i++) {
            D_800DBE88[i][0] = (D9IVertex *)func_10003C40(0x80, 1, 1, 0);
            D_800DBE88[i][1] = D_800DBE88[i][0] + 4;
            for (k = 0; k < 2; k++) {
                D_800DBE88[i][k][0].position[0] = -0x6D6;
                D_800DBE88[i][k][0].position[1] = 0x6D6;
                D_800DBE88[i][k][0].position[2] = -1000;
                D_800DBE88[i][k][0].flag = 0;
                D_800DBE88[i][k][0].texcoord[0] = 0x2000;
                D_800DBE88[i][k][1].position[0] = 0x6D6;
                D_800DBE88[i][k][1].position[1] = 0x6D6;
                D_800DBE88[i][k][1].position[2] = -1000;
                D_800DBE88[i][k][1].flag = 0;
                D_800DBE88[i][k][1].texcoord[0] = 0x2000;
                D_800DBE88[i][k][2].position[0] = 0x6D6;
                D_800DBE88[i][k][2].position[1] = -0x6D6;
                D_800DBE88[i][k][2].position[2] = -1000;
                D_800DBE88[i][k][2].flag = 0;
                D_800DBE88[i][k][2].texcoord[0] = 0x2000;
                D_800DBE88[i][k][3].position[0] = -0x6D6;
                D_800DBE88[i][k][3].position[1] = -0x6D6;
                D_800DBE88[i][k][3].position[2] = -1000;
                D_800DBE88[i][k][3].flag = 0;
                D_800DBE88[i][k][3].texcoord[0] = 0x2000;
            }
        }
    } else if (((u8 *)levelSettings)[8] == 1) {
        func_15111858();
    }
    if (gameFlags[0x14] & 1) {
        D_800DBEAC = 1;
    } else {
        D_800DBEAC = 0;
    }
}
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

s16 *nodeBufferAllocNode(void) {
    s16 *node;

    nodeBufferCursor = (s8 *)(((s32)nodeBufferCursor + 3) & ~3);
    node = (s16 *)nodeBufferCursor;
    nodeCount += 1;
    *(s16 *)((u8 *)node + 0xC) = 0;
    *(s16 *)((u8 *)node + 4) = 0;
    nodeBufferCursor += 0xE;
    return node;
}
void nodeBufferPushByte(u8 value) {
    *nodeBufferCursor = value;
    nodeBufferCursor += 1;
}
void nodeBufferPushHalfword(u16 word) {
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
    s32 pad;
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
    root = func_15001DE0(0, 0, 0x8000, 0x8000, 0, list);
    D_800DBE08[index] = root;
    func_15002560(root, 0);
    func_10004074((s32)list);
    if (outNodeCount != 0) {
        *outNodeCount = (s16)nodeCount;
    }
    if (outLeafCount != 0) {
        *outLeafCount = (s16)D_800B0DD0;
    }
}
s16 *nodeBufferAllocNode(void);
void func_15002008(s32, s32, s32, s32, s16 *);

void func_15001CEC(s32 index) {
    s16 *root;
    s16 *list;
    s16 *cursor;
    s32 i;

    collisionSelectSet(index);
    root = nodeBufferAllocNode();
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
        node = nodeBufferAllocNode();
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
        node = nodeBufferAllocNode();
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
                nodeBufferPushHalfword(index | 0x8000);
            } else if (delta < 0x80) {
                nodeBufferPushByte(delta);
            } else {
                nodeBufferPushHalfword(index | 0x8000);
            }
            previous = index;
        }
    }
    nodeBufferPushByte(0);
}


s32 func_15002248(s32 left, s32 right, s32 top, s32 bottom, s32 *outMin, s32 *outMax, s16 *list,
                  s16 **outList) {
    s32 i;
    s32 j;
    s32 count;
    s32 total;
    s32 index;
    s16 *output;
    s32 lowMask;
    s32 highMask;
    s32 initialized;
    s32 bound;
    s32 pad2;
    s16 **src;
    Vec3f tri[3];

    lowMask = (1 << (maxPlayerIndex + 1)) - 1;
    highMask = -(1 << (maxPlayerIndex + 1));
    func_150492CC((f32)(right - left), 32000.0f, (f32)(bottom - top));
    count = 0;
    total = (u16)list[0] + 1;
    output = (s16 *)func_10003C40(total * 2, 1, 0, 0);
    *outList = output;
    *outMin = 0;
    *outMax = 0;
    initialized = 0;
    for (i = 1; i < total; i++) {
        index = (u16)list[i];
        src = collisionTriangles[index].p;
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - ((left + right) >> 1);
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - ((top + bottom) >> 1);
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        if (func_15049260(*(Game76710CallArgs *)tri) == 0) {
            count++;
            output[count] = index;
            if (initialized != 0) {
                bound = (D_800DBE44[index].min - lowMask) & highMask;
                if (bound < *outMin) {
                    *outMin = bound;
                }
                bound = ((D_800DBE44[index].max + lowMask) & highMask) + lowMask;
                if (*outMax < bound) {
                    *outMax = bound;
                }
            } else {
                initialized = 1;
                *outMin = (D_800DBE44[index].min - lowMask) & highMask;
                *outMax = ((D_800DBE44[index].max + lowMask) & highMask) + lowMask;
            }
        }
    }
    output[0] = count;
    return count;
}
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
/* One 8-byte F3DEX2 display-list command: opcode byte, parameter bytes, second word. */
typedef struct Game2DF70DlCommand {
    s8 opcode;
    u8 params[3];
    u32 w1;
} Game2DF70DlCommand;

s32 func_150027F8(Game2DF70DlCommand *commands) {
    s32 index;
    s32 count;
    s32 opcode;

    if (commands == 0) {
        return 0;
    }

    index = 0;
    count = 0;
    for (opcode = commands->opcode; opcode != -0x21; opcode = (commands + index)->opcode) {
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

typedef struct {
    u32 start;
    s32 count;
    s32 index;
} D9IVtxSeg;

typedef struct {
    s32 offset[3];
} D9ISupportTri;

extern u32 *modelDisplayLists[];
extern D9IVtxSeg *modelVertexSegments[];
extern D9ISupportTri *modelSupportTriangles[];
extern s32 modelStreamBase[];
extern s16 D_800C5918[];
extern u16 D_800C5EF8[];

s32 func_150028BC(s32 index) {
    s32 cmd;
    s32 segCount;
    s32 layerCount;
    s32 matrix;
    s32 layer;
    s32 triCount;
    s32 count; // FAKE: one counter reused for the G_VTX command count and the per-G_VTX vertex count keeps both in t5 (both t5: 0x15002960, 0x15002ABC)
    s32 opcode;
    s32 k;
    s32 m;
    s32 vtxOffset;
    ConkerGfx *dl;
    ConkerGfx *gfx;
    s32 streamBase;
    s32 vtx[32];
    s32 vertex;

    matrix = 0;
    if (modelVertexSegments[index] != 0) {
        return 0;
    }
    layerCount = 1;
    count = 0;
    for (layer = 0; layer < layerCount; layer++) {
        dl = (ConkerGfx *)modelDisplayLists[index][layer];
        for (cmd = 0; *(s8 *)(dl + cmd) != -0x21; cmd++) {
            if (*(s8 *)(dl + cmd) == 1) {
                count++;
            }
        }
    }
    modelVertexSegments[index] = (D9IVtxSeg *)func_10003C40(count * 12, 1, 0, 2);
    if (modelVertexSegments[index] == 0) {
        return 1;
    }
    modelSupportTriangles[index] = (D9ISupportTri *)func_10003C40((u16)D_800C5918[index] * sizeof(D9ISupportTri), 1, 0, 2);
    if (modelSupportTriangles[index] == 0) {
        func_10004074((s32)modelVertexSegments[index]);
        modelVertexSegments[index] = 0;
        return 1;
    }
    segCount = 0;
    triCount = 0;
    streamBase = modelStreamBase[index];
    for (layer = 0; layer < layerCount; layer++) {
        gfx = (ConkerGfx *)modelDisplayLists[index][layer];
        for (cmd = 0; *(s8 *)(gfx + cmd) != -0x21; cmd++) {
            opcode = *(u8 *)(gfx + cmd);
            if (opcode == 1) {
                s32 first;
                u32 vtxIndex;

                count = ((gfx + cmd)->w0 >> 12) & 0xFF;
                first = ((gfx + cmd)->w0 >> 1) & 0x7F;
                first -= count;
                vtxOffset = ((u32)(gfx + cmd)->w1 & 0xFFFFFF) - 0x38;
                vtxIndex = ((u32)((gfx + cmd)->w1 - 0x38) & 0xFFFFFF) >> 4;
                for (k = 0; k < count; k++) {
                    vtx[k + first] = (k << 4) + vtxOffset;
                }
                if (segCount != 0 &&
                    streamBase + vtxIndex * 16 == modelVertexSegments[index][segCount - 1].start + modelVertexSegments[index][segCount - 1].count * 16 &&
                    matrix == modelVertexSegments[index][segCount - 1].index) {
                    modelVertexSegments[index][segCount - 1].count += count;
                } else {
                    modelVertexSegments[index][segCount].start = vtxIndex * 16 + streamBase;
                    modelVertexSegments[index][segCount].index = matrix;
                    modelVertexSegments[index][segCount].count = count;
                    segCount++;
                }
            } else if (opcode == 0xDA) {
                matrix = (gfx + cmd)->w1 & 0xFFFFFF;
                matrix = (u32)matrix >> 6;
            } else if (opcode == 5) {
                for (k = 0; k < 3; k++) {
                    vertex = ((u8 *)(gfx + cmd))[k + 1];
                    modelSupportTriangles[index][triCount].offset[k] = vtx[vertex >> 1];
                }
                triCount++;
            } else if (opcode == 6) {
                for (m = 0; m < 2; m++) {
                    for (k = 0; k < 3; k++) {
                        vertex = ((u8 *)(gfx + cmd))[m * 4 + k + 1];
                        modelSupportTriangles[index][triCount].offset[k] = vtx[vertex >> 1];
                    }
                    triCount++;
                }
            } else if ((opcode >> 4) == 1) {
                s32 idx[3];

                for (m = 0; m < 4; m++) {
                    if (m == 0) {
                        idx[0] = ((gfx + cmd)->w1 >> 25) & 0x1F;
                        idx[1] = ((gfx + cmd)->w1 >> 20) & 0x1F;
                        idx[2] = ((gfx + cmd)->w1 >> 15) & 0x1F;
                    } else if (m == 1) {
                        idx[0] = ((gfx + cmd)->w1 >> 10) & 0x1F;
                        idx[1] = ((gfx + cmd)->w1 >> 5) & 0x1F;
                        idx[2] = (gfx + cmd)->w1 & 0x1F;
                    } else if (m == 2) {
                        idx[0] = ((gfx + cmd)->w0 >> 10) & 0x1F;
                        idx[1] = ((gfx + cmd)->w0 >> 5) & 0x1F;
                        idx[2] = (gfx + cmd)->w0 & 0x1F;
                    } else {
                        idx[0] = ((gfx + cmd)->w0 >> 23) & 0x1F;
                        idx[1] = ((gfx + cmd)->w0 >> 18) & 0x1F;
                        idx[2] = (((gfx + cmd)->w1 >> 30) & 3) | (((gfx + cmd)->w0 >> 13) & 0x1C);
                    }
                    for (k = 0; k < 3; k++) {
                        modelSupportTriangles[index][triCount].offset[k] = vtx[idx[k]];
                    }
                    triCount++;
                }
            }
        }
    }
    D_800C5EF8[index] = segCount;
    cmd = 1;
    for (;;) {
        if (cmd >= D_800C5EF8[index]) {
            break;
        }
        if (modelVertexSegments[index][cmd].start < modelVertexSegments[index][cmd - 1].start) {
            D9IVtxSeg swap;

            swap = modelVertexSegments[index][cmd];
            modelVertexSegments[index][cmd] = modelVertexSegments[index][cmd - 1];
            modelVertexSegments[index][cmd - 1] = swap;
            if (cmd >= 2) {
                cmd--;
            }
        } else {
            cmd++;
        }
    }
    return 0;
}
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
extern u8 levelFlagCount;
extern s32 levelFlagIds;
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
        levelFlagCount = temp_v1;
        levelFlagIds = *(s32 *)((u8 *)sp3C + 8);
    } else {
        levelFlagCount = 0;
        levelFlagIds = 0;
    }
    if ((humanPlayerCount >= 2) && (*((u8 *)levelSettings + 8) == 4)) {
        *((u8 *)levelSettings + 8) = 2;
    }
}

void D_1500310C(void) {
}
