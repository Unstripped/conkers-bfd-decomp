// func_1513FAB4 (src/game/game_169510.c): stage 5: full=386 text=386 reloc=0 shape=64; frame 0x98 and saved set (s0, ra) match, ugen spill shuffles at 0x28/0x2C/0x34/0x38 match, 341 vs 336 insns. Written from matched func_150D2D6C (game_FFBA0.c). REQUIRES the file prototype at the FA2C/FA70 callers to become 'extern void *func_1513FAB4(void *, s32, f32 *, s16)' (target returns result; game_1EB6C0.c already declares void *). Remaining: FP ring f4/f6 swapped from the first load (width*scale[0]), &fresh colour t4 vs t5, and the flag==0 / later vertex blocks reload vertices (lw 0x94) where target keeps t1/t8/t9 pointer copies; vertex order per flag is right.
s32 func_15144B34(s32);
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

    func_151D5D60(S169510_OWNER->buffers, arg3, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(S169510_OWNER->buffers[arg3], S169510_OWNER->templateData, 0x40);
            func_10022EC0(S169510_OWNER->buffers[arg3] + 0x40, S169510_OWNER->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    camera = (Vec3f *)func_15144B34(arg3);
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
