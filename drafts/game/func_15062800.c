// func_15062800 (src/game/game_83300.c): from .scratch/G83Mid/func_15062800_best.c
void func_15062800(Game83300SwapActor *arg0, Game83300SwapActor *arg1) {
    s32 firstIndex;
    s32 secondIndex;
    Game83300SwapActor copy;
    s32 header;
    s32 i;
    s32 owner;

    func_15146508(arg0, arg1);
    func_10023A10(arg1, &copy, 0x32C);
    func_10023A10(arg0, arg1, 0x32C);
    func_10023A10(&copy, arg0, 0x32C);
    secondIndex = arg1 - (Game83300SwapActor *) actors;
    firstIndex = arg0 - (Game83300SwapActor *) actors;
    arg1->slot127 = secondIndex;
    arg1->generation = secondIndex + 1;
    arg1->slot13F = secondIndex;
    arg1->view = (Game83300SwapView *) ((u8 *) cameras + secondIndex * 0x9A0);
    arg0->slot127 = firstIndex;
    arg0->generation = firstIndex + 1;
    arg0->slot13F = firstIndex;
    arg0->view = 0;
    header = arg0->header;
    arg0->header = arg1->header;
    arg1->header = header;
    ((Game83300SwapView *) ((u8 *) cameras + secondIndex * 0x9A0))->child = arg1->child;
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
            if (((Game83300SwapActor *) ((u8 *) &actors + i * 0x32C))->active != 0) {
                owner = ((Game83300SwapActor *) ((u8 *) &actors + i * 0x32C))->owner;
                if (owner != 0) {
                    owner--;
                    if (owner == secondIndex) {
                        ((Game83300SwapActor *) ((u8 *) &actors + i * 0x32C))->owner = firstIndex + 1;
                    } else if (owner == firstIndex) {
                        ((Game83300SwapActor *) ((u8 *) &actors + i * 0x32C))->owner = secondIndex + 1;
                    }
                }
            }
        }
        i++;
    } while (i != 25);
    owner = arg1->link;
    if (owner >= 100) {
        ((Game83300SwapActor *) ((u8 *) &actors + ((owner - 100) & 0xFF) * 0x32C))->peer = secondIndex + 100;
    }
    func_150627D4(arg1);
}
