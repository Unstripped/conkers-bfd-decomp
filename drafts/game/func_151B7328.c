// func_151B7328 (src/game/game_1E37D0.c): stage 6: full=3 text=3 reloc=0 shape=0 (D7D, base 7ce2a6a9, park unchanged); D7D rule from uoptreg2.c globalcolor/split/addadjacents/cupcosts: state's LR {bb2..end} is cost-split (adjsave*n <= best -> split(arg3=true)) and a cost split never grows a piece out of a block whose tail is a cup (is_cup_affecting_regs), so piece 1 = {bb2} (a0 hint) and bb3 restarts unhinted -> lowest free v1. a3 in bb3 needs either (a) state's whole LR = {bb2,bb3} (coloured unsplit, a0 hint -> regscantpass -> a3, D6N rs proof) while the final lw t3,0xD0(sp) still reads state's home, i.e. an end read of the home that is NOT a use of the state candidate: a union view {state; u32 bits} is the same candidate (uopt keys variables by frame location; tested, full=3), address-taking makes state non-vreg (D6N); or (b) a hint on the bb3 unit = state passed as an argument in bb3 (K&R memcpy with state as a 4th arg: tested, the extra use colours the whole LR s0/s1, full=21); (c) an interference split (arg3=false grows through call blocks) needs regsleft==0, unreachable here. Untried: a frame layout where 0xD0 is a different named local that state is copied to (needs state's memcpy save slot to move too) | stage 6: full=3 text=3 reloc=0 shape=0; D6N rule (uopt_trace -l5/-l6 + uoptreg2 split/cupcosts): state's LR {bb2..end} is cost-split (arg3=true) at the first memcpy call block, so the bb3 piece is a fresh newlr {bb3} whose lu has no parameter hint and whose forbidden set is reset to bb3's regsused [v0 a0 a1 a2] -> cheapest v1. The target's a3 needs the bb3 unit inside one piece with bb2's a0-hinted unit (state passed as memcpy arg0): a hinted range may only take parameter registers (cupcosts returns 1e20 for regscantpass regs), a0-a2 are forbidden by the second call's args -> a3. Proven with result->state->linked at the end (state dead after bb3: LR {bb2,bb3} colored a3 unsplit, adjsave 2.0) whose only diff is the final lw t3,0x98(s0) for 0xD0(sp). Memory-resident state (state[1] / struct {state; initial}) shrinks the frame 8 and reloads state twice. Still open: a C form where the final state->linked keeps reloading 0xD0 but is not part of state's live range (no uopt condition found: indiracc needs !vreg, copies are propagated). | stage 6: full=3 text=3 reloc=0 shape=0; parked NON_MATCHING in D6E copy. Only diff 0x10DC-0x10E4: state reloaded into v1 instead of a3 after the first memcpy. Target colours state's {bb2,bb3} range as one (bb2 lu hinted a0 -> regscantpass leaves a0-a3 -> a3); ours splits {bb2}{bb3} since state stays live to the final state->linked store. result->state->linked gives a3 but loads 0x98(s0). Tried u8 params, sibling flags form, block scopes, assignment-in-arg, early return, memcpy/intrinsic, K&R 4-arg, struct/array state, 2 permuter runs
typedef struct Game1E37D0RingConfig {
    Vec3f position;
    s16 lifetime, count;
    s32 flags;
    s8 mode, kind;
} Game1E37D0RingConfig;

typedef struct Game1E37D0FourChoices {
    s32 values[4];
} Game1E37D0FourChoices;

extern Vec3f D_800A5480;
extern Game1E37D0FourChoices D_800AA460;
extern f32 D_800AA480;

Game1E37D0RingObject *func_151B7328(void *arg0, u8 arg1, u32 arg2, u8 arg3, s32 arg4) {
    s32 flags;
    Game1E37D0RingConfig config;
    Game1E37D0RingObject *result;
    Game1E37D0RingState initial;
    Game1E37D0RingState *state;
    Game1E37D0ParticleSpawn packet;
    Game1E37D0FourChoices choices;

    initial.linked = 0;
    *(s32 *)initial.pad4 = 0;
    initial.selector = arg1;
    config.kind = 0x14;
    config.position = D_800A5480;
    config.lifetime = 0x12C;
    config.count = 0x14;
    config.flags = 0x10;
    config.mode = 2;
    result = func_15147A80(&config, (void *)(arg2 + 0x10), 0x14, 0, 0xE, 0xE,
                           0, 0, 0, arg3, arg4);
    if (result != 0) {
        state = result->state;
        func_10022EC0(state, &initial, 0xC);
        *(void **)state->pad4 = (u8 *)state + 0x10;
        func_10022EC0((u8 *)state + 0x10, arg0, arg2);
        if (D_8008FB90[arg1](result, &result->position) == 0) {
            effectNodeDestroy(result);
            return 0;
        }
        choices = D_800AA460;
        packet.kind = choices.values[randomU32() & 3];
        packet.texture = 0x1303;
        packet.code = 0x200005;
        packet.zero4 = 0;
        packet.lifetime = 0x12C;
        packet.zeroC = 0;
        packet.zero10 = 0;
        packet.colors[0] = 0xFF;
        packet.colors[1] = 0xFF;
        packet.colors[2] = 0xFF;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0xFF;
        packet.colors[5] = 0xFF;
        packet.colors[6] = 0xFF;
        packet.colors[7] = 0xFF;
        packet.alpha = 0xFF;
        packet.sizeX = packet.sizeY = randomUnitFloat() * 800.0f + D_800AA480;
        *(Vec3f *)packet.position = config.position;
        *(Vec3f *)packet.velocity = D_800A5480;
        *(Vec3f *)packet.acceleration = D_800A5480;
        packet.width = 1;
        packet.height = 0xFF;
        packet.duration = 1;
        packet.zero54 = 0.0f;
        packet.scale = 1.0f;
        flags = ((randomU32() & 1) ? 0x40 : 0) | ((randomU32() & 1) ? 0x80 : 0);
        packet.flags = flags | 0x8000 | 0x4000 | 0x40000;
        packet.mode0 = 6;
        packet.mode1 = 5;
        packet.negative0 = -1;
        packet.negative1 = -1;
        packet.negative2 = -1;
        packet.zero65 = 0;
        packet.field5C = 0;
        packet.pad66[0] = 0xFF;
        state->linked = func_15130280(&packet, 1, 0, 0, arg3, arg4);
    }
    return result;
}
