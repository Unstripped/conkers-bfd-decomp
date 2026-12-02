// func_1515FDA0 (src/game/effects/colourframebuffer.c): stage 3: full=110 text=82 reloc=23 shape=71; frame 0x50 vs 0x40: uopt colours &effectTraversalDepth/&effectTraversalNext (adjsave 35.7/30) into s-regs, leaving u8 group and arg0 in memory; target colours arg0 s2,-5 s3,-1 s4,1 s5,&D_800C35EA s6,&D_8008B0D8 s7,group fp and rematerialises the traversal addresses; slot pointer recomputed only in the &4 and callback arms (target reuses v1 on the -1 path); tried goto loops, s32 group with &0xFF, per-arm slot recompute; permuter 600s
typedef struct ColourFramebufferEffect {
    u8 pad0[8];
    struct ColourFramebufferEffect *next;
    u8 padC[2];
    u8 payload[8];
    u8 pad16[2];
} ColourFramebufferEffect;

typedef struct ColourFramebufferGroup {
    ColourFramebufferEffect *head;
    u8 pad4[0x19C];
} ColourFramebufferGroup;

extern ColourFramebufferGroup D_800DCF20[];
extern ColourFramebufferEffect *effectTraversalNext[];
extern s8 effectTraversalDepth;
extern u8 D_800C35EA;
extern void (*D_8008B0D8[])(ColourFramebufferEffect *, s32);
s32 screenFadeAlpha(s32);
s32 func_15181CC8(s32);

void func_1515FDA0(s32 arg0) {
    ColourFramebufferEffect *effect;
    ColourFramebufferEffect **slot;
    s32 enabled;
    u8 flags;
    u8 group;

    for (group = 0; group < 2; group++) {
        effect = D_800DCF20[group].head;
        effectTraversalDepth++;
        if (effect != NULL) {
            slot = &effectTraversalNext[effectTraversalDepth];
            do {
                *slot = effect->next;
                flags = effect->payload[0];
                if (flags & 4) {
                    effect->payload[0] = flags & ~4;
                    slot = &effectTraversalNext[effectTraversalDepth];
                } else if ((s8)effect->payload[2] != -1) {
                    enabled = 1;
                    if ((flags & 2) && D_800C35EA == 1) {
                        enabled = 0;
                    }
                    if ((flags & 8) && (func_15181CC8(0) == 0 || screenFadeAlpha(0) != 0)) {
                        enabled = 0;
                    }
                    if (enabled) {
                        D_8008B0D8[(s8)effect->payload[2]](effect, arg0);
                    }
                    slot = &effectTraversalNext[effectTraversalDepth];
                }
                effect = *slot;
            } while (effect != NULL);
        }
        effectTraversalDepth--;
    }
}
