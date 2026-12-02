// func_1509BFB0 (src/game/game_C8950.c): stage 6: full=1 text=0 reloc=1 shape=1 WITH LEVER (extern form: full=11 text=7 reloc=2 shape=11); text-identical (objdump -dr: only %lo(D_800D2F64) vs commandWords+4 naming) once commandWords (0x800D2F60, 0xB0 = s32[44]) is DEFINED in game_C8950.c (.bss carve, lead lever); a sized extern (extern s32 commandWords[44]) does not help. Rule (as1, Q0184 confirmed): as1 shares one lui at between sw sym / sw sym+4 only for a TU-defined symbol; for an extern each store is its own lui/sw pair and the list scheduler lifts the [0] store (with andi 0xFFF) above andi 0xF000/lw oldCount. Needs prototype (s32,s32,s32,...) and statement order va1/oldCount/type/&=0xFFF/va2 (va1/va2/oldCount order: 265). Parked NON_MATCHING in .scratch/D7J/game_C8950.c; void + untagged pad local (frame word for the result slot) = twin of func_1509BE40
#include "types.h"
#include "../lib/ultralib/include/compiler/ido/stdarg.h"

s32 commandWords[44]; /* LEVER: .bss carve: commandWords (0x800D2F60, 0xB0) defined in game_C8950.c; shared with func_1509BE40; extern gives full=11 */
extern s32 commandWordCount;
extern s32 (*D_800884D4[])(s32, s32, s32 *);

void func_1509BFB0(s32 count, s32 descriptor, s32 first, ...) {
    va_list args;
    s32 type;
    s32 index;
    s32 pad;
    s32 oldCount;

    va_start(args, count);
    descriptor = va_arg(args, s32);
    oldCount = commandWordCount;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    first = va_arg(args, s32);
    commandWords[0] = descriptor;
    commandWords[1] = first;
    for (index = 0; index < count; index++) {
        commandWords[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    commandWordCount = count + 2;
    D_800884D4[type](descriptor, first, commandWords);
    commandWordCount = oldCount;
}
