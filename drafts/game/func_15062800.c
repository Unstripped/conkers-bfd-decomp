// func_15062800 (src/game/game_83300.c): stage 6: full=16 text=16 reloc=0 shape=18, NO FAKEs (D3M). Natural fixes: for (i = 0; i != 25; i++) with 'if (i == secondIndex || i == firstIndex) continue;' (fixes secondIndex/firstIndex a3/a2 AND loop consts 812 t0 / 25 a1), firstIndex assigned before secondIndex, tail 'if (arg1->link >= 100) { link = arg1->link - 100; ((T *)actors)[link].peer = secondIndex + 100; }' with u8 link in the old viewOffset slot (6 scalar locals keep frame 0x378). Left: caller-save slots t2/t1 at 0x24/0x28 vs target 0x20/0x24 (target reserves an unused slot 0x28 = t0, cameras address web spanning 2 uopt blocks; D3F's FAKE if (actors) {} after the divisions restores it).
void func_15062800(Game83300SwapActor *arg0, Game83300SwapActor *arg1) {
    s32 firstIndex;
    s32 secondIndex;
    Game83300SwapActor copy;
    s32 temp;
    s32 i;
    Game83300SwapActor *actor;
    u8 link;

    func_15146508(arg0, arg1);
    func_10023A10(arg1, &copy, 0x32C);
    func_10023A10(arg0, arg1, 0x32C);
    func_10023A10(&copy, arg0, 0x32C);
    firstIndex = arg0 - (Game83300SwapActor *) actors;
    secondIndex = arg1 - (Game83300SwapActor *) actors;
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
    for (i = 0; i != 25; i++) {
        if (i == secondIndex || i == firstIndex) {
            continue;
        }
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
    if (arg1->link >= 100) {
        link = arg1->link - 100;
        ((Game83300SwapActor *) actors)[link].peer = secondIndex + 100;
    }
    func_150627D4(arg1);
}
