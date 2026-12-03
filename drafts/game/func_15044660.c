// func_15044660 (src/game/game_71820.c): stage 3: full=62 text=58 reloc=3 shape=12 (2 insns short; frame 0x30, homes exact). D8BD: 'height += fabsf(arg2 - arg0->y);' gives the target's add.s (cvt(height), abs) order (both '(f32)height + fabsf()' and 'height + fabsf()' keep abs first: cfe evaluates the deeper operand first unless the compound form fixes the lvalue first); the compound form costs a frame temp, absorbed by dropping 'pad' and scoping 'half' to the 0x25 arm (homes unchanged). Derived rules for the rest (uopt -l5): height is an address-taken local coloured as a variable (bit 13, adjsave 1.5, live in the F/G test blocks with 0 refs) and beats &D_800CBDDC (1.2) for a1; the target's a1=&D_800CBDDC/a2=height needs height's range shorter or fewer refs: in the target the index arm (F) reads height into a ugen temp t6 (outside height's range) and the default arm (H) reloads height itself (two lh a2 at the kind==0x25 branch: uopt did NOT hoist H's and G's loads into the test block), while ours keeps height's range over F and G and PRE-hoists the G/H load. 0x28 arm: target add.s(20.0, prod); '20.0f + D8*0.5f' and 'D8*0.5f + 20.0f' both put the product first (leaf constant last); 'DC = 20.0f; DC += D8*0.5f' gets the order but keeps an extra store. Next: a form that ends height's range before the index test (F arm reading height through another expression) so F/G/H reload it.
/* Game71820Global and actors[]: the file's declarations in src/game/game_71820.c. */
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
extern s8 playerActorCount;
extern f32 D_800CBDD8;
extern f32 D_800CBDDC;

void func_15044660(Game71820Global *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s16 height;
    s16 width;
    s16 depth;
    s32 kind;
    s32 index;

    func_1507C3E0(arg0, &height, &width, &depth);
    kind = *(s32 *)arg0;
    if (kind == 0x2D || kind == 0x2E || kind == 0x2C) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = height;
    } else {
        index = ((u8 *)arg0 - actors) / 0x32C;
        height += fabsf(arg2 - arg0->y);
    }
    if (arg0->pad0[5] == 5) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = height;
        return;
    }
    if (arg0->pad20[0x8D] != 0) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
        return;
    }
    kind = arg0->pad0[4];
    if (kind == 0x53) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
        return;
    }
    if (kind == 0x28) {
        D_800CBDD8 = height - 20;
        D_800CBDDC = 20.0f + D_800CBDD8 * 0.5f;
        return;
    }
    if (index >= 0 && index < playerActorCount && *(f32 *)((u8 *)arg0 + 0x28) != 0.0f) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
        return;
    }
    if (kind == 0x25) {
        s32 half;

        half = height / 2;
        D_800CBDD8 = height - half;
        D_800CBDDC = half + D_800CBDD8 * 0.5f;
        return;
    }
    D_800CBDD8 = height;
    D_800CBDDC = height >> 1;
}
