// func_1513FAB4 (src/game/game_169510.c): stage 5: full=386 text=386 reloc=0 shape=64 (deadsweep reduced TU; D9AA, base c0bc9567, C unchanged from D8BS/D9C). Whole file with func_1513D6FC now matched C (D9AA): first ring temp (&fresh) t3 vs target t4, 230/361 lines differ, register-abstracted structure diff 65 (was 123 with D6FC as asm), all in the vertex-store reload/caching pattern (Q1661/Q2187: branch 1 reloads vertices where the target caches it, branch 2 the reverse). CONFIRMED rule: FAB4's ugen output follows the ucode of func_1513E2AC, the last GLOBAL_ASM compiled before it: with E2AC's stage-4 draft (and its u8 last-param prototype) spliced in, this same FAB4 C gets the target's first temp t4 (structure diff 55; 17 with an extra empty statement after the fresh-if). Natural brace grid in the current file (if/else vs early 'if (vertices == NULL) return NULL;' braced/unbraced, 'else return NULL;', 'if (fresh)', 'if ((u8)arg1)') moves the first temp among t1/t3/t6/t8/t9 and the structure diff between 65 and 159 with no hit. Judge FAB4 only once E2AC is C; then rerun whole-file fdiff on this draft and the brace grid (.scratch/D9AA/fab_*.c, rungrid.sh). Prototype lever 'extern void *func_1513FAB4(void *, s32, f32 *, s16)' already applied at base.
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
