// func_15104A80 (src/game/game_131F30.c): stage 6 TEXT-IDENTICAL: full=6 text=0 reloc=6 shape=6; reloc-only: the three local u8[9] initializers become the TU's own .data (.data+0/+0xC/+0x18 vs D_800A2380/D_800A238C/D_800A2398, ROM bytes 00..05,0F,10,11 / 06,07,08,18,19,1A,12,13,14 / 09..0E,15,16,17); needs a reviewed game_131F30.o(.data) placement at 0x800A2380 (payload 0x24). Replaces the file's Game131F30Choices/D_800A23xx externs (Request.choices becomes u8 *). Keys: slot local in v0, masks re-read in the loop (and operand order), selection scope { } = .bgnb barrier after selected = NULL, request/arrays/single block-scoped, else-if instead of return.
typedef struct Game131F30Request {
    s32 count;
    u8 *choices;
    void *selected;
} Game131F30Request;

extern u8 actors[];
extern u8 *placedObjects;
extern s32 *placedObjectActorMasks;

typedef struct D8DPlacedObject {
    u8 pad0[0x72];
    u8 kind;
    u8 pad73[0x2D];
} D8DPlacedObject;

void func_15104A80(D8DPlacedObject *arg0) {
    u8 *selected;

    selected = NULL;
    {
        u8 *cursor;
        s32 slot;
        s32 index;

        slot = arg0 - (D8DPlacedObject *)placedObjects;
        if (placedObjectActorMasks[slot] != 0) {
            for (index = 0; index < 25 && selected == NULL; index++) {
                cursor = actors + index * 0x32C;
                if (*(s32 *)cursor != 0 && (placedObjectActorMasks[slot] & (1 << index))) {
                    selected = cursor;
                }
            }
        }
    }
    if (arg0->kind == 0xF9 || arg0->kind == 0xF8 || arg0->kind == 0xF7) {
        Game131F30Request request;

        request.selected = selected;
        if (arg0->kind == 0xF9) {
            u8 choicesF9[9] = { 0, 1, 2, 3, 4, 5, 15, 16, 17 };
            request.count = 9;
            request.choices = choicesF9;
        } else if (arg0->kind == 0xF8) {
            u8 choicesF8[9] = { 6, 7, 8, 24, 25, 26, 18, 19, 20 };
            request.count = 9;
            request.choices = choicesF8;
        } else if (arg0->kind == 0xF7) {
            u8 choicesF7[9] = { 9, 10, 11, 12, 13, 14, 21, 22, 23 };
            request.count = 9;
            request.choices = choicesF7;
        }
        func_151494E0(&request, 0x35);
    } else if (arg0->kind == 0xF6) {
        void *single = selected;

        func_151494E0(&single, 0x38);
    }
}
