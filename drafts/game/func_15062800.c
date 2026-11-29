// func_15062800 (src/game/game_83300.c): stage 6: full=33 text=33 reloc=0 shape=2 with 2 deadsweep FAKEs (clean form without them: full=54 shape=20; old draft 90 in this copy). D3F fixes (natural): arg1->view = &cameras[secondIndex] + cameras[secondIndex].child = ... (target addu v1,t7 operand order and cameras t0 / 812 t4), tail table index (u8)(temp - 100) through ((Game83300SwapActor *)actors)[...] (u32 stride constant -> target shift chain, secondIndex+100 hoisted). FAKE if (actors) {} after the index divisions fixes the spill slots (target t2@32 t1@36, 5th slot 40 unused); if (temp && temp) {} in the tail -> 33. Left: secondIndex/firstIndex a2<->a3 (target colours firstIndex first: adjsave firstIndex 4.0 = 24/bucket(18)=6 vs secondIndex 4.33 = 26/6; secondIndex needs n>=22), loop constants 812 t0 / 25 a1 (tie 3.33, 812 bit lower). Tried: for/continue loop forms, &table[i]/table copy (copy-propagated), sizeof/array forms for actor (no change).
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
    if (actors) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
    arg1->slot127 = secondIndex;
    arg1->generation = secondIndex + 1;
    arg1->slot13F = secondIndex;
    arg1->view = &cameras[secondIndex];
    arg0->slot127 = firstIndex;
    arg0->generation = firstIndex + 1;
    arg0->slot13F = firstIndex;
    arg0->view = 0;
    temp = arg0->header;
    arg0->header = arg1->header;
    arg1->header = temp;
    cameras[secondIndex].child = arg1->child;
    arg1->child->field197 = 0;
    func_15033EC4(arg1->generation, arg0->generation);
    if (arg1->effect != 0) {
        effectNodeDestroy(arg1->effect);
        arg1->effect = 0;
    }
    if (arg0->effect != 0) {
        effectNodeDestroy(arg0->effect);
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
        ((Game83300SwapActor *) actors)[(u8)(temp - 100)].peer = secondIndex + 100;
        if (temp && temp) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
    }
    func_150627D4(arg1);
}
