// func_1507F640 (src/game/game_AC030.c): stage 1: score=none; not attempted (time). m2c fails without jtbl_8009BBFC_game (64-entry switch on u8 field 0x78 - 2); dump the table from ROM rodata and feed m2c first.
/*
 * func_1507F640 (game_AC030.c, 379 insns): not yet decompiled (D3J first pass ran out of time).
 * Facts from the asm: frame 0x48, ra at 0x24; fa1 = 1.0f, fv1 = 4.0f literals hoisted at entry;
 * early exit when D_800C35EA == 1; reads currentActor / currentActorIndex; a 64-case switch on
 * (u8 field 0x78 - 2) through jtbl_8009BBFC_game (0x40 entries) whose arms set v0 (e.g. 0x3E),
 * default v0 = -1. m2c needs the jtbl: dump jtbl_8009BBFC_game (0x8009BBFC, 64 words) from ROM
 * rodata (scripts/verify_game_rodata.py rom_game_data) and pass it to m2c.
 */
s32 func_1507F640(void);
