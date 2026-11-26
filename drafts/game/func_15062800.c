// func_15062800 (src/game/game_83300.c): stage 5: full=109 text=105 reloc=0 shape=52 (y2 form; z3 form untested by deadsweep); frame 0x378 and copy@0x44 match with named locals firstIndex,secondIndex above copy, copy, temp(header+owner),i,actor,viewOffset; pointer difference 'arg1 - (Actor*)actors' gives the shared lui t3 without move. Remaining: a2/a3 swapped (secondIndex should be a3), 812 t0 vs t4, cameras t4 vs t0, v0/v1, spill slots 36..48 vs target 32,36,44,48 (target has a 5th unused spill slot), last block multu t0 instead of sll chain.
void func_15062800(Game83300SwapActor *arg0, Game83300SwapActor *arg1) {
    s32 firstIndex;
    s32 secondIndex;
    Game83300SwapActor copy;
    s32 temp;
    s32 i;
    Game83300SwapActor *actor;
    s32 viewOffset;

    func_15146508(arg0, arg1);
    func_10023A10(arg1, &copy, 0x32C);
    func_10023A10(arg0, arg1, 0x32C);
    func_10023A10(&copy, arg0, 0x32C);
    secondIndex = arg1 - (Game83300SwapActor *) actors;
    firstIndex = arg0 - (Game83300SwapActor *) actors;
    arg1->slot127 = secondIndex;
    arg1->generation = secondIndex + 1;
    arg1->slot13F = secondIndex;
    viewOffset = secondIndex * 0x9A0;
    arg1->view = (Game83300SwapView *) ((u8 *) cameras + viewOffset);
    arg0->slot127 = firstIndex;
    arg0->generation = firstIndex + 1;
    arg0->slot13F = firstIndex;
    arg0->view = 0;
    temp = arg0->header;
    arg0->header = arg1->header;
    arg1->header = temp;
    ((Game83300SwapView *) ((u8 *) cameras + viewOffset))->child = arg1->child;
    arg1->child->field197 = 0;
    func_15033EC4(arg1->generation, arg0->generation);
    if (arg1->effect != 0) {
        func_1516972C(arg1->effect);
        arg1->effect = 0;
    }
    if (arg0->effect != 0) {
        func_1516972C(arg0->effect);
        arg0->effect = 0;
    }
    func_150615DC(arg1);
    i = 0;
    do {
        if (i != secondIndex && i != firstIndex) {
            actor = (Game83300SwapActor *) ((u8 *) &actors + i * 0x32C);
            if (actor->active != 0) {
                temp = actor->owner;
                if (temp != 0) {
                    temp--;
                    if (temp == secondIndex) {
                        actor->owner = firstIndex + 1;
                    } else if (temp == firstIndex) {
                        actor->owner = secondIndex + 1;
                    }
                }
            }
        }
        i++;
    } while (i != 25);
    temp = arg1->link;
    if (temp >= 100) {
        ((Game83300SwapActor *) ((u8 *) &actors + ((temp - 100) & 0xFF) * 0x32C))->peer = secondIndex + 100;
    }
    func_150627D4(arg1);
}
