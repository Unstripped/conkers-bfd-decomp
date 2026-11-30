// func_15114188 (src/game/game_13F9D0.c): stage 6: full=17 text=13 reloc=3 shape=6; (D5K g2) frame/saved set match; only s2/s4/s5 rotation: target offset s2, &D_800DBF94 s4, &placedObjects s5; &placedObjects adjsave 35 (2 inner-loop uses) beats &D_800DBF94 18.33 (1 inner); deadsweep 'if (D_800DBF94 == 0) {}' after the callback load fixes it (needs one more inner-loop read of D_800DBF94); tried ^= store, mask/bitMask locals, while/for/do shapes, entry reload forms
typedef struct D5KActorSlot {
    u8 pad0[0x127];
    u8 flag127;
    u8 pad128[0x204];
} D5KActorSlot;

typedef struct D5KPlacedObject {
    u8 pad0[0x4F];
    u8 flags4F;
    u8 pad50[0x28];
    void (*callback)(s32, D5KActorSlot *);
    u8 pad7C[0x16];
    u8 field92;
    u8 pad93[0xD];
} D5KPlacedObject;

void func_15114188(void) {
    s32 index;
    s32 bit;
    D5KPlacedObject *entry;
    D5KActorSlot *actor;
    void (*callback)(s32, D5KActorSlot *);

    for (index = 0; index < placedObjectCount; index++) {
        if (D_800DBF94[index] == 0) {
            continue;
        }
        for (bit = 0; bit < 25 && D_800DBF94[index] != 0; bit++) {
            if (D_800DBF94[index] & (1 << bit)) {
                D_800DBF94[index] ^= 1 << bit;
                entry = &((D5KPlacedObject *)placedObjects)[index];
                callback = entry->callback;
                actor = &((D5KActorSlot *)&actors)[bit];
                if (callback != NULL) {
                    if (entry->field92 != 0 || actor->flag127 != 0xFF) {
                        callback(index * 0xA0 + (s32)placedObjects, actor);
                        entry = &((D5KPlacedObject *)placedObjects)[index];
                    }
                }
                if ((entry->flags4F & 4) == 4 && !(entry->flags4F & 8)) {
                    func_1511473C((struct Game13F9D0MovingActor *)&((D5KActorSlot *)&actors)[bit], index);
                }
            }
        }
        entry = &((D5KPlacedObject *)placedObjects)[index];
        entry->flags4F &= ~0x8C;
    }
}
