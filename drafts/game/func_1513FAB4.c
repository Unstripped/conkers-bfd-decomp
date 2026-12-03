// func_1513FAB4 (src/game/game_169510.c): stage 5: full=386 (D8BS addendum) Ring-start test: with the callers' prototype and FAB4 both returning void (test only), FAB4's first temp (&fresh) becomes t2 instead of t5 (target t4). So the callee's return type at the FA2C/FA70 call sites (and the call results inside FAB4) moves the ugen ring start that is carried across functions in the TU. Search the result/prototype forms (void * vs s32 vs void at FA2C/FA70; cameraGetPosition/doubleBufferAcquire return types) for the one that starts FAB4 at t4, and gate with whole-file fdiff. | stage 5: full=386 text=386 reloc=0 shape=64 (D8BS lever pass, base 9b59b897; whole-file copy is 4 insns longer: 18304 vs 18288 bytes). REQUIRES the file prototype 'extern void *func_1513FAB4(void *, s32, f32 *, s16)' at the FA2C/FA70 callers (checked: FA2C/FA70 still match with it). Diagnosis: uopt's output (as1probe ucode) has an explicit 'lod vertices' (home 0x94, address-taken) before every vertex store in BOTH branches; the target's no-reload runs (flag!=0 v2-v4 kept in t1/t8/t9, vertices+16/+32/+48 precomputed) and its reloads (flag==0 v3/v4) are ugen store-to-load forwarding of the 'sw vertices' value, which lasts only until the  FIFO ring reuses that register (Q1661). Ours has the same two patterns but in the OTHER branch (flag!=0 partial, flag==0 full), and the ring is off by one from the function start (&fresh is t5, target t4; reduced TU/deadsweep starts at t7, so deadsweep scores do not show the ring: gate with whole-file fdiff). The ring start is not from F114's park (same t5 under --non-matching) and uopt colours no t-register; the next step is to find the cfe/ugen construct that shifts the ring by one before the first temp (Q0450: an unused non-void call result takes a ring temp; test the prototype/result forms at FA2C/FA70 and in FAB4's own calls, e.g. cameraGetPosition s32 vs void *). Swapping the branches (if ((u8)arg1 == 0)) re-lays out the blocks (432).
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
