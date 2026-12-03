// func_150379DC (src/game/game_64120.c): stage 5: full=22 text=6 reloc=16 shape=22 (D8BU, base 074e617b; D8BQ was 93). Frame/regs/branches exact; only diff: the three sw zero args (28/32/36) of func_150380C0 are scheduled before lw a0-a3 in reverse order (target: after, ascending). That placement is independent of ugen order: as1probe moves of the sw $0 group / s.s $f20 / s.s $f28 / sw $22, record deletions, scan (single edits 205-246) and 600 s permuter all leave it (no C lever found; 1 FAKE: the empty found==3 arm). Rules: (1) frame = cfe named words + uopt spilltemps slots (ascending bit order, slot reuse only for disjoint regions); the target's 144(sp) word is the spilled row induction ITEM (effectListHeads + row*0x1A0 LFTR'd against &effectTraversalDepth, game_1B8F40 precedent) at item slot 4 under actor/ucvt/dist/list items, so only 6 named words may follow list: value/limit/farDist are literals, padA is the row index, padB holds radius, dist declared first. (2) the found==2 arm's 'b epilogue; lw ra' needs a second (empty) join label: an empty 'else if (found == 3) {}' arm (found=3 is otherwise never consumed) makes ugen keep the jump. Literals -99999.0f=D_80098630, 1600000000.0f=D_80098634, 250000.0f=D_80098638; static D_80084400=0 needs .data at 0x80084400.
typedef struct D8BUAux {
    u8 pad0[0x2C];
    s32 field2C;
    u8 pad30[0x70C];
    s16 field73C;
    u8 pad73E[2];
    Vec3f pos740;
} D8BUAux;

typedef struct D8BUHolder {
    u8 pad0[0x3E8];
    struct Game71240TransformSource *transforms[2];
    u8 pad3F0[6];
    u8 field3F6;
} D8BUHolder;

typedef struct D8BULink {
    u8 id;
    u8 pad1[0x47];
    D8BUHolder *holder;
} D8BULink;

typedef struct D8BUSource {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xE];
    Vec3f pos14;
} D8BUSource;

typedef struct D8BUEntry {
    s16 x;
    s16 y;
    s16 z;
    u16 field6;
    u32 radius;
    u8 padC[2];
    s16 maxX;
    s16 minX;
    s16 field12;
} D8BUEntry;

typedef struct D8BUNode {
    u8 pad0[8];
    struct D8BUNode *next;
    u8 pad0C[0x2C];
    Vec3f pos38;
    u8 pad44[0x22];
    u16 field66;
    u8 pad68[0x30];
    Vec3f pos98;
} D8BUNode;

typedef struct D8BUList {
    s32 v[8];
} D8BUList;

s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
void *func_150319CC(s32, void *);
void func_1507E9E8(s32, s32);
extern u8 drawBufferIndex;
extern f32 D_800C3FD0[];
extern void *proximitySpheres;
extern u32 proximitySphereCount;
extern D8BUList D_800843E0;
extern u8 effectListHeads[];
extern s8 effectTraversalDepth;

void func_150379DC(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    f32 dist;
    s32 result;
    Game64120Record *actor;
    s16 px;
    s32 found;
    s32 i;
    s32 idx;
    s32 kind;
    D8BUNode *node;
    D8BUEntry *entry;
    s32 row;
    s32 bestIndex;
    f32 bestDist;
    D8BUAux *auxp;
    f32 radius;
    Vec3f aux;
    D8BULink *link;
    D8BUHolder *holder;
    D8BUSource *source;
    Vec3f camPos;
    struct Game71240TransformSource *transform;
    f32 nodePos[3];
    f32 nearest;
    D8BUList list;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 ex;
    f32 ey;
    f32 ez;
    static u32 D_80084400 = 0;

    arg0[0] = -99999.0f;
    arg0[1] = -99999.0f;
    arg0[2] = -99999.0f;
    D_800C3FD0[0] = -99999.0f;
    D_800C3FD0[1] = -99999.0f;
    D_800C3FD0[2] = -99999.0f;
    if (D_800C35EA[0] != 1 && D_800C35EA[1] != 1) {
        actor = &actors[arg3];
        auxp = actor->entity;
        if (auxp != 0 && auxp->field2C == 0x100 && auxp->field73C != 0) {
            extern s32 D8BUNone;

            aux = auxp->pos740;
            arg0[0] = aux.x;
            arg0[1] = aux.y;
            arg0[2] = aux.z;
            return;
        }
        if (func_15037880(arg3, arg0) != 0) {
            return;
        }
        if (arg3 == 0 && actor->animationIndex == 0x81) {
            void *findActorByUniqueId(u8);

            if ((link = func_150319CC(0x1F, actor)) != 0 &&
            (holder = link->holder) != 0 && holder->field3F6 != 0 &&
            (transform = holder->transforms[drawBufferIndex]) != 0 &&
            (source = findActorByUniqueId(link->id)) != 0) {
            if (source->kind == 5) {
                camPos.x = source->pos14.x;
                camPos.y = source->pos14.y;
                camPos.z = source->pos14.z;
            } else {
                func_15043FF0(&camPos, transform);
            }
            if (actorJointPointWithinAngle(arg3, arg1, arg2, camPos.x, camPos.y, camPos.z, arg0, arg4, 0, arg6) != 0) {
                return;
            }
        }
        }
        found = 0;
        px = actor->posX;
        bestDist = 1600000000.0f;
        result = func_150380C0(arg0, arg1, arg2, arg3, arg4, arg5, &bestDist, 0, 0, 0, arg6);
        if (result != 0 && bestDist != 1600000000.0f) {
            found = 1;
        }
        if (D_80084400 >= proximitySphereCount) {
            D_80084400 = 0;
        }
        if (proximitySphereCount != 0) {
            i = D_80084400;
            bestIndex = -1;
            do {
                entry = (D8BUEntry *)proximitySpheres + i;
                if (px < entry->maxX && entry->minX < px && entry->field6 == 0) {
                    radius = entry->radius;
                    ex = entry->x;
                    ey = entry->y;
                    ez = entry->z;
                    dz = actor->posZ - ez;
                    dz = dz * dz;
                    dy = actor->y - ey;
                    dy = dy * dy;
                    dx = px - ex;
                    dist = dx * dx + dz + dy;
                    if (dist < radius && dist < bestDist &&
                        actorJointPointWithinAngle(arg3, arg1, arg2, ex, ey + 50.0f, ez, arg0, arg4, 0, arg6) != 0) {
                        bestIndex = i;
                        bestDist = dist;
                    }
                }
                i++;
                if (i == proximitySphereCount) {
                    i = 0;
                }
            } while (i != D_80084400);
            if (bestIndex != -1) {
                D_80084400 = bestIndex;
                found = 2;
            }
        }
        {
        extern s32 D8BUNone2;

        list = D_800843E0;
        row = 0;
        do {
            for (i = 0; i < 8; i++) {
                idx = list.v[i];
                for (node = ((D8BUNode **)(effectListHeads + row * 0x1A0))[idx]; node != 0; node = node->next) {
                    if (idx == 25 || idx == 72) {
                        if (node->field66 == 0) {
                            nearest = 250000.0f;
                            kind = 1;
                            nodePos[0] = node->pos38.x;
                            nodePos[1] = node->pos38.y;
                            nodePos[2] = node->pos38.z;
                        } else {
                            extern s32 D8BUNone;

                            kind = 0;
                        }
                    } else {
                        nearest = 250000.0f;
                        kind = 1;
                        nodePos[0] = node->pos98.x;
                        nodePos[1] = node->pos98.y;
                        nodePos[2] = node->pos98.z;
                    }
                    if (kind != 0) {
                        ex = nodePos[0];
                        ey = nodePos[1];
                        ez = nodePos[2];
                        dz = actor->posZ - ez;
                        dz = dz * dz;
                        dy = actor->y - ey;
                        dy = dy * dy;
                        dx = px - ex;
                        dist = dx * dx + dz + dy;
                        if (dist < nearest) {
                            dx = px - ex;
                            if (dx * dx + dz + dy < bestDist &&
                                actorJointPointWithinAngle(arg3, arg1, arg2, ex, ey, ez, arg0, arg4, 0, arg6) != 0) {
                                found = 3;
                                bestDist = dist;
                            }
                        }
                    }
                }
            }
            row++;
        } while ((u8 *)&effectTraversalDepth != effectListHeads + row * 0x1A0);
        }
        if (found == 1) {
            func_1507E9E8((s32)actor, result - 1);
        } else if (found == 2) {
            idx = ((D8BUEntry *)proximitySpheres)[bestIndex].field12;
            if (idx != 0) {
                func_1507E9E8((s32)actor, idx - 1);
            }
        } else if (found == 3) { // FAKE: empty arm keeps a separate join label, so the found==2 arm ends in 'b epilogue'
        }
    }
}
