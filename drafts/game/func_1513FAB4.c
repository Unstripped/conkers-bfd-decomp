// func_1513FAB4 (src/game/game_169510.c): stage 5: full=386 text=386 reloc=0 shape=64 (deadsweep reduced TU; D9C, base 4f79cba1, C unchanged from D8BS). LEVER APPLIED in D9C's copy: file prototype 'extern void *func_1513FAB4(void *, s32, f32 *, s16)' (game_1EB6C0.c returns its result; FA2C/FA70 still match). Derived rule: FAB4's whole-file result is decided by ugen state left by EARLIER functions of the TU, not by FAB4's C alone: its first ring temp (&fresh) is t5 with F114 as GLOBAL_ASM or as the matched C, t1 with F114's old draft, t3 with D6FC's draft compiled in, t7 in deadsweep's reduced TU, t8 with a { u8 fresh; } scope (target t4); the vertex-store reload/caching pattern (Q1661/Q2187) moves with it. ugen's init_regs resets the free list at every Uent (other functions all start at t6), so the permutation arises inside FAB4's own ugen pass from stale per-node fields (Q2187 family). Insensitive: empty statements in F114 or effectQuadIntegrateDampedMotion, FA70 returning the result, cameraGetPosition returning Vec3f *, typed owner param, s32 return, NULL vs 0. So FAB4 cannot be judged until D6FC and E2AC (still GLOBAL_ASM, compiled before it in the original) are C; re-run whole-file fdiff on this draft once they are. With F114 matched + D6FC still asm: 233/360 lines differ, structure-only diff 123 (vertex caching in both branches).
s32 cameraGetPosition(s32);
void func_150AD8B0(f32 *, f32 *, f32 *);

#define S169510_OWNER ((Game169510ScaledOwner *)arg0)

void *func_1513FAB4(void *arg0, s32 arg1, f32 *arg2, s16 arg3) {
    Game169510ScaledVertex *vertices;
    void *result;
    Vec3f *camera;
    Vec3f delta;
    Vec3f end;
    Vec3f middle;
    Vec3f view;
    Vec3f side;
    f32 lengthSquared;
    f32 length;
    f32 width;
    u8 fresh;

    doubleBufferAcquire(S169510_OWNER->buffers, arg3, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(S169510_OWNER->buffers[arg3], S169510_OWNER->templateData, 0x40);
            func_10022EC0(S169510_OWNER->buffers[arg3] + 0x40, S169510_OWNER->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    camera = (Vec3f *)cameraGetPosition(arg3);
    width = S169510_OWNER->width * arg2[0];
    length = S169510_OWNER->height * arg2[1];
    delta.x = S169510_OWNER->rx - S169510_OWNER->x;
    delta.y = S169510_OWNER->ry - S169510_OWNER->y;
    delta.z = S169510_OWNER->rz - S169510_OWNER->z;
    delta.x = delta.x * length;
    delta.y = delta.y * length;
    delta.z = delta.z * length;
    end.x = S169510_OWNER->x + delta.x;
    end.y = S169510_OWNER->y + delta.y;
    end.z = S169510_OWNER->z + delta.z;
    middle.x = S169510_OWNER->x + delta.x * 0.5f;
    middle.y = S169510_OWNER->y + delta.y * 0.5f;
    middle.z = S169510_OWNER->z + delta.z * 0.5f;
    view.x = middle.x - camera->x;
    view.y = middle.y - camera->y;
    view.z = middle.z - camera->z;
    func_150AD8B0(&delta.x, &view.x, &side.x);
    lengthSquared = side.x * side.x + side.y * side.y + side.z * side.z;
    if (lengthSquared != 0.0f) {
        f32 scale = width / sqrtf(lengthSquared);

        side.x = side.x * scale;
        side.y = side.y * scale;
        side.z = side.z * scale;
    } else {
        side.x = 0;
        side.y = 0;
        side.z = 0;
    }
    if ((u8)arg1 != 0) {
        vertices->x = S169510_OWNER->x + side.x;
        vertices->y = S169510_OWNER->y + side.y;
        vertices->z = S169510_OWNER->z + side.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = S169510_OWNER->x - side.x;
        vertices->y = S169510_OWNER->y - side.y;
        vertices->z = S169510_OWNER->z - side.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x - side.x;
        vertices->y = end.y - side.y;
        vertices->z = end.z - side.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x + side.x;
        vertices->y = end.y + side.y;
        vertices->z = end.z + side.z;
        vertices->flag = 0;
    } else {
        vertices->x = S169510_OWNER->x - side.x;
        vertices->y = S169510_OWNER->y - side.y;
        vertices->z = S169510_OWNER->z - side.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x - side.x;
        vertices->y = end.y - side.y;
        vertices->z = end.z - side.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x + side.x;
        vertices->y = end.y + side.y;
        vertices->z = end.z + side.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = S169510_OWNER->x + side.x;
        vertices->y = S169510_OWNER->y + side.y;
        vertices->z = S169510_OWNER->z + side.z;
        vertices->flag = 0;
    }
    return result;
}

#undef S169510_OWNER
