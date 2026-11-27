// func_150379DC (src/game/game_64120.c): stage 5: full=159 text=139 reloc=17 shape=133; insn stream equals target except (a) six 'beqz vN,C0C; nop' delay slots in the func_150319CC null-check chain (mine beqzl+lwc1), (b) frame 0x160 vs 0x150 (uopt temp area 24 bytes vs 4; cfe 196 -> uopt 220), (c) &D_80084400 hoisted into s2 (target lui per use), (d) 'b L; nop' after idx==25||72 inner if (mine threads), (e) lui at/lwc1 D_80098630 scheduled after prologue stores, (f) row-index form ends at D_800DCE50+0x340 (rowp do-while form gives D_800DD190 reloc). Colouring matched via shared dz/dy/dx/ex/ey/ez, dz*=dz, dy*=dy, dist=dx*dx+dz+dy, ex/ey/ez first-use order ex,ey,ez
typedef struct G64BAux {
    u8 pad0[0x2C];
    s32 field2C;
    u8 pad30[0x70C];
    s16 field73C;
    u8 pad73E[2];
    Vec3f pos740;
} G64BAux;

typedef struct G64BActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x64];
    u16 field84;
    u8 pad86[0x318 - 0x86];
    G64BAux *aux;
} G64BActor;

typedef struct G64BHolder {
    u8 pad0[0x3E8];
    struct Game71240TransformSource *transforms[2];
    u8 pad3F0[6];
    u8 field3F6;
} G64BHolder;

typedef struct G64BLink {
    u8 id;
    u8 pad1[0x47];
    G64BHolder *holder;
} G64BLink;

typedef struct G64BSource {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xE];
    Vec3f pos14;
} G64BSource;

typedef struct G64BEntry {
    s16 x;
    s16 y;
    s16 z;
    u16 field6;
    u32 radius;
    u8 padC[2];
    s16 maxX;
    s16 minX;
    s16 field12;
} G64BEntry;

typedef struct G64BNode {
    u8 pad0[8];
    struct G64BNode *next;
    u8 pad0C[0x2C];
    Vec3f pos38;
    u8 pad44[0x22];
    u16 field66;
    u8 pad68[0x30];
    Vec3f pos98;
} G64BNode;

typedef struct G64BList {
    s32 v[8];
} G64BList;

s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
void *func_150319CC(s32, void *);
void *func_15083E90(u8);
void func_1507E9E8(s32, s32);
extern u8 drawBufferIndex;
extern f32 D_80098630;
extern f32 D_80098634;
extern f32 D_80098638;
extern f32 D_800C3FD0[];
extern u32 D_80084400;
extern s32 D_800C6650;
extern u32 D_800C6654;
extern G64BList D_800843E0;
extern u8 D_800DCE50[];
extern u8 D_800DD190;

void func_150379DC(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    f32 value;
    s32 result;
    G64BActor *actor;
    s16 px;
    s32 found;
    s32 i;
    s32 idx;
    s32 kind;
    G64BNode *node;
    G64BEntry *entry;
    s32 padA;
    s32 bestIndex;
    f32 bestDist;
    G64BAux *auxp;
    s32 padB;
    Vec3f aux;
    G64BLink *link;
    G64BHolder *holder;
    G64BSource *source;
    Vec3f camPos;
    struct Game71240TransformSource *transform;
    f32 nodePos[3];
    f32 nearest;
    G64BList list;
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

    value = D_80098630;
    arg0[0] = value;
    arg0[1] = value;
    arg0[2] = value;
    D_800C3FD0[0] = value;
    D_800C3FD0[1] = value;
    D_800C3FD0[2] = value;
    if (D_800C35EA != 1 && *((u8 *)&D_800C35EA + 1) != 1) {
        actor = (G64BActor *)&actors[arg3];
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
        limit = D_80098634;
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
                entry = (G64BEntry *)D_800C6650 + i;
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
        farDist = D_80098638;
        {
        s32 row;

        row = 0;
        do {
            for (i = 0; i < 8; i++) {
                idx = list.v[i];
                for (node = ((G64BNode *(*)[104])D_800DCE50)[row][idx]; node != 0; node = node->next) {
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
            entry = (G64BEntry *)D_800C6650 + bestIndex;
            if (entry->field12 != 0) {
                func_1507E9E8((s32)actor, entry->field12 - 1);
            }
        }
    }
}
