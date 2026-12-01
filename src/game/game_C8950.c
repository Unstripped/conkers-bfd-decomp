#include "types.h"
#include "game_functions.h"
#include "../lib/ultralib/include/compiler/ido/stdarg.h"

/*
 * Reviewed source unit: src/game/game_C8950.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509BE40
 * - func_1509BFB0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameC8950Node {
    u16 key;
    u16 level;
    u16 size;
    u16 extra;
    u8 pad8[2];
    u16 data_offset;
    u8 padC[0xC];
    struct GameC8950Node *next;
    struct GameC8950Node *prev;
} GameC8950Node;

typedef struct GameC8950List {
    u16 count;
    u8 pad2[2];
    GameC8950Node *head;
    GameC8950Node *tail;
} GameC8950List;

extern GameC8950List flagNodeList;

void cameraMoveCommandsReset(void);
void func_1509C120(void);
void saveGameOnLevelChange(void);
GameC8950Node *flagNodeLoad(s32, s32);
s32 func_1509CBD4(s32);
extern s32 activityCode;
extern u8 D_800D2F3C;
extern u16 *D_800D2F40;

void func_1509B4A0(s16 unused, s32 refresh) {
    s32 index;

    activityCode = 0x05000000;
    func_1509C120();
    cameraMoveCommandsReset();
    for (index = 0; index < D_800D2F3C; index++) {
        if (func_1509CBD4(D_800D2F40[index]) == 0) {
            continue;
        }
        flagNodeLoad(D_800D2F40[index], refresh);
    }
    saveGameOnLevelChange();
    activityCode = 0;
}
GameC8950Node *flagNodeFind(s16);

void *flagNodeData(s32 flagId) {
    GameC8950Node *node;

    node = flagNodeFind((s16)flagId);
    if (node != NULL) {
        return (u8 *)node + node->data_offset;
    }
    return NULL;
}
GameC8950Node *flagNodeCreate(s16);
void flagNodeInsertSorted(GameC8950Node *);
void func_150ADAF0(u16 *, s32);
void func_100226F0(void *, u16);
extern u8 *gameFlags;

GameC8950Node *flagNodeLoad(s32 flagId, s32 refresh) {
    GameC8950Node *node;

    node = flagNodeFind((s16)flagId);
    if ((refresh == 0) && (gameFlags[flagId >> 3] & (1 << (flagId & 7)))) {
        return NULL;
    }
    if (node == NULL) {
        node = flagNodeCreate((s16)flagId);
        flagNodeInsertSorted(node);
        if (!(gameFlags[(s32)(node->key & 0xFFFF03FF) >> 3] & (1 << ((node->key & 0xFFFF03FF) & 7)))) {
            activityCode = 0x06000000;
            func_150ADAF0(&node->key, 0);
            activityCode = 0;
        }
        if ((refresh == 0) || (node->key & 0x400)) {
            node->key |= 0x4000;
        }
    } else if (refresh != 0) {
        if ((node->key & 0x1000) && !(node->key & 0x800)) {
            func_100226F0((u8 *)node + node->data_offset, node->extra);
        }
    }
    return node;
}
GameC8950Node *flagNodeFind(s16 flagId) {
    s32 index;
    s32 mask;
    GameC8950Node *node;

    node = flagNodeList.head;
    mask = 0xFFFF03FF;
    for (index = 0; index < (s32) flagNodeList.count; index++) {
        if (flagId == (node->key & mask)) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
void func_10004074(s32);

void flagNodeRemove(GameC8950Node *node) {
    if (flagNodeList.count == 1) {
        flagNodeList.head = 0;
        flagNodeList.tail = 0;
    } else {
        if (node == flagNodeList.head) {
            flagNodeList.head = node->next;
            node->next->prev = 0;
        } else {
            node->prev->next = node->next;
        }
        if (node == flagNodeList.tail) {
            flagNodeList.tail = node->prev;
            node->prev->next = 0;
        } else {
            node->next->prev = node->prev;
        }
    }
    func_10004074((s32)node);
    flagNodeList.count -= 1;
}
void flagNodeInsertSorted(GameC8950Node *node) {
    GameC8950Node *oldHead;
    GameC8950Node *cursor;
    s32 visited;
    s32 mask;
    s32 key;

    mask = 0xFFFF03FF;
    cursor = flagNodeList.tail;
    key = node->key & mask;
    if (flagNodeList.count == 0) {
        flagNodeList.head = node;
        flagNodeList.tail = node;
        node->next = 0;
        node->prev = 0;
        flagNodeList.count += 1;
        return;
    }
    visited = 0;
    if ((s32) flagNodeList.count > 0) {
        do {
        visited += 1;
        if ((cursor->key & mask) < key) {
            if (cursor == flagNodeList.tail) {
                node->prev = cursor;
                node->next = 0;
                cursor->next = node;
                flagNodeList.tail = node;
                flagNodeList.count += 1;
                return;
            }
            node->prev = cursor;
            node->next = cursor->next;
            cursor->next->prev = node;
            cursor->next = node;
            flagNodeList.count += 1;
            return;
        }
        cursor = cursor->prev;
        } while (visited < (s32)flagNodeList.count);
    }
    oldHead = flagNodeList.head;
    flagNodeList.head = node;
    node->prev = 0;
    node->next = oldHead;
    oldHead->prev = node;
    flagNodeList.count += 1;
}
GameC8950Node *func_1502B5C8(void *, s32, s32, s16);
GameC8950Node *flagNodeResize(GameC8950Node *);
extern s32 currentLevel;

GameC8950Node *flagNodeCreate(s16 flagId) {
    GameC8950Node *node;
    s32 size;

    node = func_1502B5C8(&size, 2, 0x14, flagId);
    node->key |= flagId;
    node->level = currentLevel;
    return flagNodeResize(node);
}
void *func_10003C40(s32, s32, s32, s32);
void func_10023A10(void *, void *, s32);
void func_100226F0(void *, u16);

GameC8950Node *flagNodeResize(GameC8950Node *node) {
    GameC8950Node *copy;
    s32 align;

    align = 8 - (((s32)node + node->size) & 7);
    node->data_offset = node->size + align;
    node->size = node->data_offset + node->extra;
    node->size = (node->size - (((s32)node + node->size) & 7)) + 8;
    copy = func_10003C40(node->size, 0xFF, 2, 0);
    if (copy == NULL) {
        for (;;) {
        }
    }
    func_10023A10(node, copy, node->size);
    func_100226F0((u8 *)copy + copy->data_offset, copy->extra);
    func_10004074((s32)node);
    return copy;
}
void func_1509C228(void);
extern u8 D_800D2E69;
extern u8 D_800D2E70[];

void flagNodesUnload(s32 unloadAll) {
    GameC8950Node *node;
    GameC8950Node *next;
    s32 count;
    s32 i;
    s32 key;
    s32 index;
    s32 mask;
    s32 original;

    count = flagNodeList.count;
    node = flagNodeList.head;
    if (D_800D2E69 != 0) {
        func_1509C228();
        D_800D2E69 = 0;
    }
    i = 0;
    if (count > 0) {
        do {
            original = node->key;
            key = original & 0xFFFF03FF;
            index = key >> 3;
            mask = 1 << (key & 7);
            next = node->next;
            if ((*(index + gameFlags) & mask) && unloadAll == 0) {
                flagNodeRemove(node);
                D_800D2E70[key] = 3;
            } else if (unloadAll != 0 || (original & 0x8000) ||
                       ((original & 0x1000) && currentLevel != node->level)) {
                activityCode = 0x06000001;
                func_150ADAF0(&node->key, 3);
                activityCode = 0;
                flagNodeRemove(node);
                if (!(*(index + gameFlags) & mask)) {
                    D_800D2E70[key] = 0;
                } else {
                    D_800D2E70[key] = 3;
                }
            }
            i++;
            node = next;
        } while (i != count);
    }
}
void cameraMoveUpdateAll(void);
void func_1509B4A0(s16, s32);
s32 func_1509BE40(s32, ...);
extern u8 multiplayerActive;
extern s16 D_800BE9F2;
extern s32 D_800D2E48;
extern s32 D_800D2F58;
extern s32 D_800D3858;

void func_1509BBA0(s32 mode) {
    GameC8950Node *node;
    u16 key;
    s32 marked;
    s32 index;
    s32 flags;

    node = flagNodeList.head;
    cameraMoveUpdateAll();
    if ((multiplayerActive == 0) && (currentLevel != 0x32) &&
        (func_1509BE40(0, 0x2000, 0x93) == 0) && (mode == 2)) {
        return;
    }
    func_1509C228();
    for (index = 0; index < (s32)flagNodeList.count; index++) {
        key = node->key & 0x3FF;
        D_800D2E48 = key;
        flags = node->key;
        marked = flags & 0x8000;
        if (marked != 0) {
            node = node->next;
            continue;
        }
        if (mode == 4) {
            if (gameFlags[key >> 3] & (1 << (key & 7))) {
                activityCode = 0x06000002;
                func_150ADAF0(&node->key, 4);
                activityCode = 0;
                D_800D2E70[key] = 3;
                node->key |= 0x8000;
                node = node->next;
                continue;
            }
        } else if (!(gameFlags[key >> 3] & (1 << (key & 7)))) {
            if (flags & 0x4000) {
                activityCode = 0x06000003;
                func_150ADAF0(&node->key, 1);
                activityCode = 0;
                marked = (flags = node->key &= 0xBFFF) & 0x8000;
            }
            if (marked != 0) {
                node = node->next;
                continue;
            }
            if (!(flags & 0x2000) || (currentLevel == node->level)) {
                if (mode == 2 || ((mode == 1) && !(flags & 0x400))) {
                    activityCode = 0x06000004;
                    func_150ADAF0(&node->key, mode);
                    activityCode = 0;
                }
                if (mode == 2) {
                    D_800D2E70[key] = 1;
                }
            } else {
                D_800D2E70[key] = 2;
            }
        } else {
            D_800D2E70[key] = 3;
        }
        node = node->next;
    }
    if (D_800D2F58 != 0) {
        D_800D2F58 = 0;
        func_1509B4A0(D_800BE9F2, 0);
    }
    D_800D3858 = 0;
}
extern s32 commandWords[];
extern s32 commandWordCount;
extern s32 (*D_80088498[])(s32, s32, s32 *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1509BE40 CURRENT (929) */
s32 func_1509BE40(s32 count, ...) {
    va_list args;
    s32 old_count;
    s32 descriptor;
    s32 first;
    s32 type;
    s32 index;
    s32 result;

    va_start(args, count);
    descriptor = va_arg(args, s32);
    first = va_arg(args, s32);
    old_count = commandWordCount;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    commandWords[0] = descriptor;
    commandWords[1] = first;
    for (index = 0; index < count; index++) {
        commandWords[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    commandWordCount = count + 2;
    result = D_80088498[type](descriptor, first, commandWords);
    commandWordCount = old_count;
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1509BE40 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_C8950/func_1509BE40.s")

extern s32 (*D_800884D4[])(s32, s32, s32 *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1509BFB0 CURRENT (929) */
void func_1509BFB0(s32 count, ...) {
    va_list args;
    s32 old_count;
    s32 descriptor;
    s32 first;
    s32 type;
    s32 index;

    va_start(args, count);
    descriptor = va_arg(args, s32);
    first = va_arg(args, s32);
    old_count = commandWordCount;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    commandWords[0] = descriptor;
    commandWords[1] = first;
    for (index = 0; index < count; index++) {
        commandWords[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    commandWordCount = count + 2;
    D_800884D4[type](descriptor, first, commandWords);
    commandWordCount = old_count;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1509BFB0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_C8950/func_1509BFB0.s")


void func_1509C120(void) {
    s32 n;
    s32 i;
    void *entries[4];
    void *old;

    n = randomU32() & 3;
    old = gameFlags;
    if (old == NULL || (randomU32() & 4)) {
        for (i = 0; i <= n; i++) {
            entries[i] = func_10003C40(0x1B, 0xFF, 2, 0);
        }
        for (i = 0; i <= n; i++) {
            if (i != n) {
                func_10004074((s32)entries[i]);
            }
        }
        gameFlags = entries[n];
        if (old != NULL) {
            func_10023A10(old, gameFlags, 0x1B);
            func_10004074((s32)old);
        }
    }
}
void func_1509BFB0(s32, ...);
extern u8 D_800D2E68;

void func_1509C228(void) {
    if ((D_800D2E68 & 8) ||
        (gameFlags[0xF] & 1)) {
        func_1509BFB0(2, 0x2000, 0x36, 0, 1);
        return;
    }
    func_1509BFB0(2, 0x2000, 0x36, 1, 1);
}

extern u8 D_800D2E44;

s32 func_1509C2A4(void) {
    if ((currentLevel == 3) || (currentLevel == 5) || (currentLevel == 9) || (currentLevel == 0xD) || (currentLevel == 0xF) || (currentLevel == 0x11) || (currentLevel == 0x15) || (currentLevel == 0x16) || (currentLevel == 0x18) || (currentLevel == 0x1A) || (currentLevel == 0x1D) || (currentLevel == 0x1F) || (currentLevel == 0x20) || (currentLevel == 0x21) || (currentLevel == 0x22) || (currentLevel == 0x24) || (currentLevel == 0x25) || (currentLevel == 0x2A) || (currentLevel == 0x2B) || (currentLevel == 0x2D) || (currentLevel == 0x30) || (currentLevel == 0x33) || (currentLevel == 0x34) || (currentLevel == 0x38) || (currentLevel == 0x3E) || (currentLevel == 0x3F) || (D_800D2E44 != 0)) {
        return 0;
    }
    return 1;
}
extern s8 D_8008FDA8;
extern s8 D_800BE3DF;
extern s32 nextLevel;
extern u8 D_800C35C4;
extern u8 D_800D2E43;

void saveGameOnLevelChange(void) {
    if ((D_800D2E43 != 0) && (D_800D2E44 == 0) &&
        (func_1509C2A4() != 0)) {
        D_800BE3DF = nextLevel;
        if (D_800C35C4 == 0) {
            saveRequestSaveGame(D_8008FDA8);
        }
        D_800D2E43 = 0;
    }
}
s32 func_1509C414(s32 arg0) {
    return ((gameFlags[3] & 1) << 0xA) + arg0 + 0x1400;
}
