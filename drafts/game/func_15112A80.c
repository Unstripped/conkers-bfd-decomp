// func_15112A80 (src/game/game_13F9D0.c): stage 3: full=280 text=274 reloc=6 shape=59 (D6D, base f1bc8bb0; D5K was 345); new: slot = &dist[i - start] pointer (s32 *slot replaces one pad word) for every first-loop dist access (345->280). Remaining: frame 0xE8 vs 0xF0 (target temp area 80..123 = 11 words vs 9: two more spilltemps; ~bit temp 0x60 vs 0x5C), dist index still distributed i*4 - start*4 (Q1993: the SR/IV machinery rewrites (i - start)*4 when start is not altered in the loop; k = i - start local or (u32) cast stop it (k1 358, u1 390) but cost registers; target keeps (i - start)<<2 in loop 1 and SR init (start - start) in loop 2), flags70/end coloured v1/v0 in the target group head (mine ugen temps t5..t7, shifting every later t-register by 2), end/i operand order unaffected by source order. Rejected: u32 start (306), struct {start,end,mask,step,dist[16]} local (430), slot+k (348). Duplicated externs above the function: the file declares placedObjectCount/placedObjects/D_80089240/D_800DBEE8/func_150859AC/maxPlayerIndex/cutsceneObjectHasTrack/D_800C35EA/D_800C3658 only below it (lever: move them above func_15112A80); renderViews/cameras declared locally as s32/void* (headers: GameRenderView */struct108 *). Notes .scratch/D6D/notes.md
typedef struct D6DCullObject {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[2];
    f32 yOffset;
    u8 pad1C[0x33];
    u8 flags4F;
    u16 sizeX;
    u16 sizeY;
    u8 pad54[0x18];
    u16 flags6C;
    u8 unk6E;
    u8 viewMask;
    u8 flags70;
    u8 pad71[0x17];
    u16 fadeRange;
    u8 enabled;
    u8 alphas[5];
    u16 range;
    u8 pad92[6];
    u8 unk98[8];
} D6DCullObject;

typedef struct D6DDrawEntry {
    u16 index;
    u16 value;
} D6DDrawEntry;

s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
s32 cutsceneObjectHasTrack(s32, s32);
s32 func_150859AC(s16, s16);
extern s32 maxPlayerIndex;
extern s32 placedObjectCount;
extern u8 *placedObjects;
extern u8 **D_80089240;
extern u16 D_800DBEE8[];
extern u8 D_800D9C10[];
extern u8 D_800C35EA;
extern u8 D_800C3658;
s32 func_1503F800(void *, s16, s16, s32, s32);
extern s32 renderViews;
extern void *cameras;
extern s32 frameTicks;
extern f32 D_800D9B1C;

void func_15112A80(s32 arg0) {
    s32 view;
    s32 i;
    D6DCullObject *obj;
    s32 range;
    s32 dist[16];
    s32 step;
    s32 mask;
    s32 end;
    s32 start;
    s32 alpha;
    s32 *slot;
    s32 pad[2];
    void *renderView;

    for (view = 0; view <= maxPlayerIndex; view++) {
        renderView = (void *)(renderViews + view * 0x180);

        if (func_150859AC(view, 0) == 0) {
            continue;
        }
        D_800DBEE8[view] = 0;
        for (i = 0; i < placedObjectCount;) {
            end = i + (((D6DCullObject *)placedObjects)[i].flags70 >> 4);
            mask = 0;
            start = i;
            for (; i <= end; i++) {
                obj = (D6DCullObject *)(placedObjects + i * 0xA0);
                obj->viewMask &= ~(1 << view);
                if (obj->unk6E == 1) {
                    continue;
                }
                if (obj->flags70 & 8) {
                    continue;
                }
                if (!(obj->flags4F & 1)) {
                    continue;
                }
                if (obj->enabled == 0) {
                    continue;
                }
                if ((&D_800C3658)[arg0] == 0 && (&D_800C35EA)[arg0] == 1 && cutsceneObjectHasTrack(i, arg0) == 0) {
                    continue;
                }
                if (((&D_800C35EA)[arg0] != 1 || cutsceneObjectHasTrack(i, arg0) == 0) && (obj->flags6C & 0x100) &&
                    func_1503F800(obj->unk98, obj->x, obj->z, view, 0) != 0) {
                    continue;
                }
                if ((*(u8 **)((u8 *)cameras + view * 0x9A0 + 0x3D4))[0x197] != 0) {
                    range = D_800D9B1C;
                } else if (obj->range == 0) {
                    range = D_800D9B1C;
                } else {
                    range = obj->range;
                    if (range == 1) {
                        range = 40000;
                    }
                }
                slot = &dist[i - start];
                *slot = func_150A6360(renderView, D_800D9C10 + view * 0x40, obj->x, obj->y + obj->yOffset,
                                                obj->z, obj->sizeX, obj->sizeY, range);
                if (*slot < 0) {
                    *slot = -*slot;
                }
                if (*slot == 0) {
                    obj->alphas[view] = 0;
                    continue;
                }
                if (range < *slot) {
                    obj->alphas[view] = 0;
                    continue;
                }
                if (*slot < range - 200) {
                    step = frameTicks * 10;
                    if (obj->fadeRange != 0) {
                        if (*slot < obj->fadeRange) {
                            if (step < obj->alphas[view]) {
                                obj->alphas[view] -= step;
                            } else {
                                obj->alphas[view] = 0;
                            }
                        } else if (obj->alphas[view] < 255 - step) {
                            obj->alphas[view] += step;
                        } else {
                            obj->alphas[view] = 255;
                        }
                        if (obj->alphas[view] == 0) {
                            continue;
                        }
                    } else {
                        obj->alphas[view] = 255;
                    }
                } else {
                    alpha = ((range - *slot) * 255) / 200;
                    if (alpha >= 256) {
                        alpha = 255;
                    }
                    obj->alphas[view] = alpha;
                }
                mask |= 1 << view;
            }
            if (mask != 0) {
                for (i = start; i <= end; i++) {
                    ((D6DCullObject *)placedObjects)[i].viewMask |= 1 << view;
                    ((D6DDrawEntry *)*(&D_80089240)[view])[D_800DBEE8[view]].index = i;
                    ((D6DDrawEntry *)*(&D_80089240)[view])[D_800DBEE8[view]].value = dist[i - start];
                    D_800DBEE8[view]++;
                }
            }
        }
    }
}
