// func_15072F10 (src/game/game_981E0.c): stage 4-5: full=46 text=46 reloc=0 shape=23 (82/80 insns, frame 80 ok); front half matches (angle s32 local + obj local, literals 2000.0f / 0.005493164f). Tail: target keeps the 3 new f32 values in FP ring regs (add.s into f6/f18/f16), stores them to sp4C/48/44 and reuses the registers for the func_150E1570 args; ours reloads them from the address-taken home words. Named temps x,y,z (function or block scope, register) are coloured f12/f14/f2 and add 3 frame words (frame 96; 30/30/0/11 with block-scope temps), assignment-expression args and an f32 v[3] array do not forward the stores either. Need a temp form with no frame word and no colouring (copy-propagated expression value).
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_150E1570(u8 *, f32, f32, f32, f32, f32, f32, s32, s32);
extern f32 D_8009A094;

void func_15072F10(void) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s32 angle;
    u8 *obj;

    angle = (s16)(*(s8 *)(currentActor + 0x1D1) * 0xC8);
    obj = *(u8 **)(currentActor + 0x31C);
    *(s16 *)(obj + 0x24) -= 1;
    func_1505A184(
        (*(u16 *)(currentActor + 0x7A) -
         *(s16 *)(*(u8 **)(currentActor + 0x31C) + 0x12)) & 0xFFFF,
        2000.0f, (f32)angle * 0.005493164f,
        &sp4C, &sp48, &sp44);
    sp4C = (sp4C * D_8009A094) + *(f32 *)(currentActor + 0x14);
    sp48 = (sp48 * D_8009A094) + *(f32 *)(currentActor + 0x1C);
    sp44 = (sp44 * D_8009A094) + *(f32 *)(currentActor + 0x18);
    func_150E1570(currentActor,
                  *(f32 *)(currentActor + 0x14),
                  *(f32 *)(currentActor + 0x18) +
                      (f32)*(s16 *)(currentActor + 0xD6),
                  *(f32 *)(currentActor + 0x1C),
                  sp4C, sp44, sp48, currentActorIndex, 0x12);
}
