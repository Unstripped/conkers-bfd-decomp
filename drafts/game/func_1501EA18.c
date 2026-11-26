// func_1501EA18 (src/game/game_49D30.c): stage 3: full=22 text=14 reloc=8 shape=22; 194 insns vs 185: later event->fieldC / field10 stores (and D_800C3600 +off) are emitted as lui at,%hi(D_800C3600)+lo(at) instead of off(s0) (9 extra insns). Typed Game49D30Event *event, compare operand order D_800C3674 != D_800969C4 and zero store after position[2] (FAKE order) improved 970 -> 610; fieldC/field10 still symbol-addressed, also with one reused cursor and cast forms.
void func_1501EA18(s32 arg0) {
    Game49D30Event *event;
    u8 *cursor;
    u8 *owner;

    event = D_800C3600;
    owner = D_800DBFF0;
    event->field0 = 1;
    event->field4 = arg0;
    event->position[0] = *(f32 *)(owner + 0x2F8);
    event->position[1] = *(f32 *)(owner + 0x2FC);
    event->position[2] = *(f32 *)(owner + 0x300);
    event->field20 = 0.0f; // FAKE: zero store placed after position[2] for as1 order
    event->field24 = *(f32 *)(owner + 0x388);
    event->field28 = *(f32 *)(owner + 0x37C);
    if ((u8)D_800C3671 == 0) {
        func_1512D560(owner, 7, (s32)event);
        if (D_800C3674 != D_800969C4) {
            event->fieldC = D_800C3674;
            func_1512D560(owner, 8, (s32)event);
        }
        if (D_800C3678 != D_800969C8) {
            event->fieldC = D_800C3678;
            event->field10 = D_800C367C;
            func_1512D560(owner, 0xA, (s32)event);
        }
    }
    if ((D_800C35C2 == 0) && ((u8)D_800C3671 == 0)) {
        if (D_800C3680 == 0) {
            func_1512D560(owner, 6, arg0);
        } else {
            D_800C3680 = 0;
        }
    }
    if (D_800C365A[arg0] == 0) {
        func_150228E4(arg0);
    }
    func_150227BC(arg0);
    cursor = &D_800CC2D0;
    do {
        if ((*(s32 *)cursor != 0) && (func_150229E4(cursor) != 0)) {
            *(s8 *)(cursor + 0xA4) = 0;
            *(f32 *)(cursor + 0xB8) = 0.0f;
            *(f32 *)(cursor + 0xC4) = 0.0f;
        }
        cursor += 0x32C;
    } while (cursor != &D_800D121C);
    if (D_800C35C2 == 0) {
        D_800C3A58 = 2;
        D_800C3663 = 0;
        D_800C3594 = D_800C35A0;
        D_800C358C.field_0 = D_800C3598[0];
        D_800C358C.field_2 = D_800C3598[1];
        D_800C358C.field_4 = D_800C3598[2];
    }
}
