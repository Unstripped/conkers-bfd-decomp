// func_1513B5E0 (src/game/game_168A90.c): stage 3: full=39 text=38 reloc=0 shape=14 (5 insns short); frame 0x78 and s0-s7 now match (10 named locals, stride 10th = home 0x50); only diff: target splits stride (=itemSize*2): v1 pieces spilled to its home 0x50 around both calls + move s5,v1 before the loop, here copy-propagated itemSize*2 takes s5 for its whole range (adjsave 3.0 > s6/s7 users). Tried stride with a load (keeps var, still s5), <<1, x+x, u32, index*stride IV loops, offset IV, goto/while loops, CFG-node padding (firstUseCost), kind ternary (gives target b-over); first/second are void*[4] arrays (needs Game168A90Allocated change)
typedef struct Game168A90Allocated {
    u8 pad00[0x4C];
    s32 *source;
    s32 size;
    s32 value;
    void *first[4];
    void *second[4];
} Game168A90Allocated;

extern s32 maxPlayerIndex;
s32 *func_1502B6BC(u32 *, s32, s32 *, s32, s32, s32);
void func_1510CE60(s32, s32, s32, s32, void *);
void *func_10022EC0(void *, const void *, u32);

typedef struct D7ESpawnView5E0 {
    u8 pad00[0x30];
    s32 field30;
    s32 field34;
} D7ESpawnView5E0;

void *func_1513B5E0(s8 *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 itemSize;
    s32 *header;
    s32 total;
    s32 kind;
    s32 index;
    u32 status;
    s32 count;
    u8 *buffer;
    Game168A90Allocated *result;
    s32 stride;

    header = func_1502B6BC(&status, 0, &count, 2, ((D7ESpawnView5E0 *)arg0)->field30,
                           ((D7ESpawnView5E0 *)arg0)->field34);
    itemSize = *header - (s32)header - 0x28;
    stride = itemSize * 2;
    total = (maxPlayerIndex + 1) * stride;
    kind = arg1 ? 0x54 : 0x38;
    result = func_15167A68(kind, arg4, arg2 + total + 0xF8, 2, arg3, 1);
    if (result == NULL) {
        return NULL;
    }
    func_10022EC0((u8 *)result + 0x10, arg0, 0x3C);
    result->source = header;
    buffer = (u8 *)result + 0xF8;
    for (index = 0; index < maxPlayerIndex + 1; index++) {
        result->first[index] = buffer;
        result->second[index] = buffer + itemSize;
        func_10022EC0(buffer, (u8 *)header + 0x28, itemSize);
        func_10022EC0(result->second[index], (u8 *)header + 0x28, itemSize);
        buffer += stride;
    }
    result->value = *header;
    result->size = total;
    func_1510CE60(result->value, 0, 1, 0x3E, NULL);
    return result;
}
