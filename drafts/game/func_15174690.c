// func_15174690 (src/game/game_1A1B40.c): stage 3: full=7 text=7 reloc=0 shape=4 (175 vs 178 lines); D8E lever pass (volatile random form kept). RULE derived: the sp+0x7C store is NOT a volatile/address-taken local: target colours the random value in a0 (caller-saved) and the home store is ugen's caller-save of a coloured variable live across the next jal (Q2105 pattern), while the B-line rem operand is a second coloured copy (v1 = cfe assignment-expression temp -88vreg). Every tested C form either copy-propagates random into v0 (plain s32/u32 local, struct field, address-taken, dead guards at arm end/join/arg3 block: deadsweep --extra random 2 rounds, no gain) or leaves it uncoloured (randomU32(random) K&R args give move a0,v0 before jal2 but adjsave 0 and lw a0 home reloads); volatile/addr-taken stores v0 directly. uopt trace: random's range needs positive savings with no needreglod on the arg1==0 skip path. Permuter 600s: only nonsense (randomU32 retyped unsigned short). Next: find a real later use of the random value that leaves no code (debug macro?) or a block-scoped temp holding the call result across the second jal.
typedef struct Game1A1B40Effect {
    s32 resource, value, parameter;
    s16 fieldC, fieldE, x, y, z, field16, field18, field1A;
    u8 pad1C[3];
    u8 kind;
    s16 field20, field22, scaleX, scaleY, field28;
    u8 field2A, field2B, red, green, blue, alpha;
    u8 pad30[4];
    s16 field34;
} Game1A1B40Effect;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A7160, D_800A7164;
extern u8 actors[];
extern u8 *effectTextureResources[];

void func_15174690(s32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7, s32 arg8) {
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    volatile s32 random;
    u8 *actor;
    Game1A1B40Effect effect;

    actor = actors + arg0 * 0x32C;
    if (actor[0xAD] == 0 && D_800A7160 == *(f32 *)(actor + 0x118)) {
        x = *(f32 *)(actor + 0x14);
        y = *(f32 *)(actor + 0x18) + 5.0f;
        z = *(f32 *)(actor + 0x1C);
        angle = *(f32 *)(actor + 0x40) * D_800A7164;
        x -= 10.0f * func_15047D60(angle);
        z -= 10.0f * func_15047C00(angle);
        if (arg1 != 0) {
            x += (f32)((random = randomU32()) % arg1);
            z += (f32)((random = randomU32()) % arg1);
        }
        if (arg3 != 0) {
            arg2 += (u32)randomU32() % arg3;
        }
        effect.resource = (s32)effectTextureResources[0];
        effect.value = arg2;
        effect.parameter = arg5;
        effect.fieldC = 0;
        effect.fieldE = 0x100;
        effect.x = (s16)(s32)x;
        effect.y = (s16)(s32)y;
        effect.z = (s16)(s32)z;
        effect.field16 = 0;
        effect.field18 = 0;
        effect.field1A = 0;
        effect.kind = 5;
        effect.field20 = (s16)arg6;
        effect.field22 = 0;
        effect.scaleX = (s16)arg4;
        effect.scaleY = (s16)arg4;
        effect.field28 = 0x200;
        effect.field2A = 0;
        effect.field2B = 0;
        effect.red = 0xFF;
        effect.green = 0xFF;
        effect.blue = 0xFF;
        effect.alpha = 0xFF;
        effect.field34 = 0;
        func_15167D84(&effect, 0, 0, -1, arg7, arg8);
    }
}
