// func_150379DC (src/game/game_64120.c): stage 3: full=152 text=132 reloc=18 shape=126 (unchanged by D3S). D3S findings: frame 0x168 vs 0x150 = 5 extra uopt temp words (cfe Mmt 196; ugen uses only 0x90 = effectListHeads spill, like target); uopt -l6 shows 28 split-outs. &D_80084400 is constant candidate (block 260, adjsave 0.6) coloured s2 over the first loop; target leaves it uncoloured (per-use lui) while &D_800C6654 is coloured s1 in both -- D_80084400[0] / *(u32 *)& spellings unchanged, (s32) cast worse. Null-check chain: && chain vs nested ifs give identical code; ours keeps link in a1 (move a1,v0 after func_150319CC) where target keeps it in v0, and as1 turns the five chain branches into beqzl+lwc1 copies (target beqz;nop). Next: find what uncolours &D_80084400 (fewer temps/splits), then the link colour.
typedef struct D3GBAux {
    u8 pad0[0x2C];
    s32 field2C;
    u8 pad30[0x70C];
    s16 field73C;
    u8 pad73E[2];
    Vec3f pos740;
} D3GBAux;

typedef struct D3GBActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x64];
    u16 field84;
    u8 pad86[0x318 - 0x86];
    D3GBAux *aux;
} D3GBActor;

typedef struct D3GBHolder {
    u8 pad0[0x3E8];
    struct Game71240TransformSource *transforms[2];
    u8 pad3F0[6];
    u8 field3F6;
} D3GBHolder;

typedef struct D3GBLink {
    u8 id;
    u8 pad1[0x47];
    D3GBHolder *holder;
} D3GBLink;

typedef struct D3GBSource {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xE];
    Vec3f pos14;
} D3GBSource;

typedef struct D3GBEntry {
    s16 x;
    s16 y;
    s16 z;
    u16 field6;
    u32 radius;
    u8 padC[2];
    s16 maxX;
    s16 minX;
    s16 field12;
} D3GBEntry;

typedef struct D3GBNode {
    u8 pad0[8];
    struct D3GBNode *next;
    u8 pad0C[0x2C];
    Vec3f pos38;
    u8 pad44[0x22];
    u16 field66;
    u8 pad68[0x30];
    Vec3f pos98;
} D3GBNode;

typedef struct D3GBList {
    s32 v[8];
} D3GBList;

s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
void *func_150319CC(s32, void *);
void *func_15083E90(u8);
void func_1507E9E8(s32, s32);
extern u8 drawBufferIndex;
extern f32 D_800C3FD0[];
extern u32 D_80084400;
extern s32 D_800C6650;
extern u32 D_800C6654;
extern D3GBList D_800843E0;
extern u8 effectListHeads[];
extern u8 effectTraversalDepth[];

void func_150379DC(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    f32 value;
    s32 result;
    D3GBActor *actor;
    s16 px;
    s32 found;
    s32 i;
    s32 idx;
    s32 kind;
    D3GBNode *node;
    D3GBEntry *entry;
    s32 padA;
    s32 bestIndex;
    f32 bestDist;
    D3GBAux *auxp;
    s32 padB;
    Vec3f aux;
    D3GBLink *link;
    D3GBHolder *holder;
    D3GBSource *source;
    Vec3f camPos;
    struct Game71240TransformSource *transform;
    f32 nodePos[3];
    f32 nearest;
    D3GBList list;
    f32 limit;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 radius;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 dist;
    f32 farDist;

    value = -99999.0f;
    arg0[0] = value;
    arg0[1] = value;
    arg0[2] = value;
    D_800C3FD0[0] = value;
    D_800C3FD0[1] = value;
    D_800C3FD0[2] = value;
    if (D_800C35EA != 1 && *((u8 *)&D_800C35EA + 1) != 1) {
        actor = (D3GBActor *)&actors[arg3];
        auxp = actor->aux;
        if (auxp != 0 && auxp->field2C == 0x100 && auxp->field73C != 0) {
            Vec3f *src; // FAKE: block-scoped local emits .bgnb/.endb, keeps as1 from hoisting the call-block moves above the branch

            src = &auxp->pos740;
            aux = *src;
            arg0[0] = aux.x;
            arg0[1] = aux.y;
            arg0[2] = aux.z;
            return;
        }
        if (func_15037880(arg3, arg0) != 0) {
            return;
        }
        if (arg3 == 0 && actor->field84 == 0x81 &&
            (link = func_150319CC(0x1F, actor)) != 0 &&
            (holder = link->holder) != 0 && holder->field3F6 != 0 &&
            (transform = holder->transforms[drawBufferIndex]) != 0 &&
            (source = func_15083E90(link->id)) != 0) {
            if (source->kind == 5) {
                camPos.x = source->pos14.x;
                camPos.y = source->pos14.y;
                camPos.z = source->pos14.z;
            } else {
                func_15043FF0(&camPos, transform);
            }
            if (func_15037698(arg3, arg1, arg2, camPos.x, camPos.y, camPos.z, arg0, arg4, 0, arg6) != 0) {
                return;
            }
        }
        limit = 1600000000.0f;
        found = 0;
        px = actor->x;
        bestDist = limit;
        result = func_150380C0(arg0, arg1, arg2, arg3, arg4, arg5, &bestDist, 0, 0, 0, arg6);
        if (result != 0 && bestDist != limit) {
            found = 1;
        }
        if (D_80084400 >= D_800C6654) {
            D_80084400 = 0;
        }
        if (D_800C6654 != 0) {
            i = D_80084400;
            bestIndex = -1;
            do {
                entry = (D3GBEntry *)D_800C6650 + i;
                if (px < entry->maxX && entry->minX < px && entry->field6 == 0) {
                    radius = entry->radius;
                    ex = entry->x;
                    ey = entry->y;
                    ez = entry->z;
                    dz = actor->z - ez;
                    dz = dz * dz;
                    dy = actor->y - ey;
                    dy = dy * dy;
                    dx = px - ex;
                    dist = dx * dx + dz + dy;
                    if (dist < radius && dist < bestDist &&
                        func_15037698(arg3, arg1, arg2, ex, ey + 50.0f, ez, arg0, arg4, 0, arg6) != 0) {
                        bestIndex = i;
                        bestDist = dist;
                    }
                }
                i++;
                if (i == D_800C6654) {
                    i = 0;
                }
            } while (i != D_80084400);
            if (bestIndex != -1) {
                D_80084400 = bestIndex;
                found = 2;
            }
        }
        list = D_800843E0;
        farDist = 250000.0f;
        {
        s32 row;

        row = 0;
        do {
            for (i = 0; i < 8; i++) {
                idx = list.v[i];
                for (node = ((D3GBNode *(*)[104])effectListHeads)[row][idx]; node != 0; node = node->next) {
                    if (idx == 25 || idx == 72) {
                        kind = 0;
                        if (node->field66 == 0) {
                            nearest = farDist;
                            kind = 1;
                            nodePos[0] = node->pos38.x;
                            nodePos[1] = node->pos38.y;
                            nodePos[2] = node->pos38.z;
                        }
                    } else {
                        nearest = farDist;
                        kind = 1;
                        nodePos[0] = node->pos98.x;
                        nodePos[1] = node->pos98.y;
                        nodePos[2] = node->pos98.z;
                    }
                    if (kind != 0) {
                        ex = nodePos[0];
                        ey = nodePos[1];
                        ez = nodePos[2];
                        dz = actor->z - ez;
                        dz = dz * dz;
                        dy = actor->y - ey;
                        dy = dy * dy;
                        dx = px - ex;
                        dist = dx * dx + dz + dy;
                        if (dist < nearest) {
                            dx = px - ex;
                            if (dx * dx + dz + dy < bestDist &&
                                func_15037698(arg3, arg1, arg2, ex, ey, ez, arg0, arg4, 0, arg6) != 0) {
                                found = 3;
                                bestDist = dist;
                            }
                        }
                    }
                }
            }
            row++;
        } while (row != 2);
        }
        if (found == 1) {
            func_1507E9E8((s32)actor, result - 1);
        } else if (found == 2) {
            entry = (D3GBEntry *)D_800C6650 + bestIndex;
            if (entry->field12 != 0) {
                func_1507E9E8((s32)actor, entry->field12 - 1);
            }
        }
    }
}
