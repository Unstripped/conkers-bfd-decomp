# US game_33990 `.bss` (`0x800BE2F0:0x800BE430`)

[Data and section layout](README.md) · [TU mapping](../boundaries/game/mapping/game_early_callback_state_groups.md)

`src/game/game_33990.c` is one original TU (game code `0x64E0:0x7830`, 18 functions; 2 nops of
16-byte padding before `entrypoint` at `0x7830`, and its `.rodata` is its own block at
`0x80095A00:0x80095A30` ahead of entrypoint's `0x80095A30` and game_34F20's `0x80095A50`).
func_15007778 stores -1 to `D_800BE3D8[3..0]` through one `lui $at` (`0x150077FC`, then four
`sb` at `0x15007810..0x1500781C`), which IDO emits only when the TU defines the array
(Q0184/Q1855; an extern array, even a complete one, gets one `lui` per store). So the file defines
its `.bss`, and `config/game/us-rodata.ld` places it:

```
.game_bss_33990 0x800BE2F0 (NOLOAD) : SUBALIGN(16) { *game_33990.o(.bss) }
ASSERT(SIZEOF(.game_bss_33990) == 0x140, ...)
```

As for [game_20AE20](game_20ae20_bss.md): the placement script is read before the generated
integrated script, so it claims the object's `.bss` (otherwise it would land in `.game_bss` after
the game code); the section is NOLOAD and adds no image byte. The ROM check proves the layout
through the text relocations of the matched functions; the GLOBAL_ASM functions keep their
absolute labels.

## Extent

Scan: every `%hi`/`%lo` reference of the all-asm reference split (`reference/game/us/asm/*.s`,
`reference/us/asm/**`) to `0x800BE2C0:0x800BE460`, per function and file, plus every group of
`$at` stores sharing one `lui`.

- **Start `0x800BE2F0`** (16-aligned). The previous TU in link order, done/game_33660
  (`0x61B0`), references `D_800BE2C0` (4 controller-status words, 0x10) and `D_800BE2D0`, which
  func_150061B0 passes to func_10023790 with count 8 next to the queue `D_800BE900` (the
  queue/buffer/count shape of `osCreateMesgQueue`: 8 messages, 0x20 bytes), so its objects end
  exactly at `0x800BE2F0`. No label in `0x800BE2D1:0x800BE2F0` is referenced.
- **End `0x800BE430`** (16-aligned). The last object, `D_800BE3F8`, holds 3 records of 0x10:
  func_15006BEC loops over it up to the end label `D_800BE428`. `0x800BE430` and `0x800BE438`
  are referenced only by game_36680 (`0x91D0`: func_1500B3B0, func_1500AD84, func_1500AF08), the
  first TU after game_33990 that references this area. `0x800BE429:0x800BE430` is the 16-byte
  end pad of the section.
- game_33990 references every object start from `0x800BE2F0` to `0x800BE3F8` and `0x800BE428`.

### One TU, not two

The thirteen TUs linked between game_33990 and game_36680 (entrypoint, 34ED0, 34F20, 357F0,
35CF0, 35D20, 35E80, 35EC0, 36040, 360A0, 36280, 362B0, 36600; each ends on 16-byte text padding)
reference only `D_800BE3E0` (`sb`) and `D_800BE3E4` (`lw`), both from game_34F20 func_15007B3C;
none references anything else in `0x800BE2F0:0x800BE430`. Their other `.bss` references go to
`0x800BE615` and later, owned by later TUs. So only game_33990 or one of them could define the
range, and `.bss` follows link order (`0x800BE2C0` 33660, `0x800BE2F0` 33990, `0x800BE430`
36680, ..., `0x800E0A80` 20AE20).

A second TU's `.bss` would start 16-aligned (IDO gives a TU's `.bss` 16-byte alignment and pads
its size to 16: this object's is `0x140` for `0x138` bytes of objects, align `2**4`; game_20AE20's
likewise). Inside the range the 16-aligned addresses not covered by a proven object are only
`0x800BE3E0` and `0x800BE3F0`:
`0x300..0x350` lie in `D_800BE2F0` (one 0x68 clear and checksum loop), `0x360..0x3D0` in
`D_800BE358` (one 0x80 transfer and checksum), `0x400..0x420` in `D_800BE3F8` (loop to
`0x428`).
- A split at `0x3E0` needs the later owner to define `D_800BE3E0..D_800BE3F8`. The only
  intermediate user, game_34F20, touches 3E0 and 3E4 and never 3E8, 3EC, 3F0 or 3F8; it would
  define four objects it never uses, while game_33990 uses all of them. The fields on both sides
  of `0x3E0` are also one record of game_33990: func_150064E0 resets 3DF and 3E8 together,
  func_15006BEC serialises 3DF, 3E0, 3E4 and 3E8 back to back into the save buffer, and
  func_15006590 reads them back from it in the same order (`0x150067FC..0x15006868`).
- A split at `0x3F0` needs an owner of `D_800BE3F0` and `D_800BE3F8` among TUs that never
  reference either; game_33990 allocates 3F0 (func_15006BEC) and fills 3F8.

The extent is therefore one TU's: game_33990, `0x800BE2F0:0x800BE430`.

## Objects

Defined at file scope above every function and before any extern of them, in address order,
non-static, with their splat names (Q1841: a used symbol takes its `.bss` sort number at its
first declaration, so forward externs would reorder them; Q0565/Q1470). Types follow the access
widths of the reference asm and the matched C; sizes run to the next object, constrained by
IDO's `.bss` alignment (Q0395: `[4..7]` aligns 4, 8 bytes and more align 8; scalars their
size).

| address | object | evidence |
|---|---|---|
| 0x800BE2F0 | `u8 D_800BE2F0[0x68]` | cleared to `0x358` (func_15007168); checksum `lhu` +0, `lbu` +2/+3, loop from +4 to 0x68 (func_1500727C, func_15007360); only game_33990. Its EEPROM transfers pass 0x70 bytes (`li a3,0x70`), 8 bytes into the next object; it is still 0x68 because `D_800BE358` is addressed as its own object at `0x358` |
| 0x800BE358 | `u8 D_800BE358[0x80]` | 0x80-byte EEPROM buffer (func_15006590 `li a3,0x80`; func_15006BEC transfer and checksum to 0x80, `sh` +0); +2..+4 and +8 are element labels (`D_800BE35A..35C`, fill end `D_800BE360`); only game_33990 |
| 0x800BE3D8 | `u8 D_800BE3D8[4]` | shared-`lui` `sb` -1 to +3..+0 (func_15007778); 4-entry `lb` loop (func_1500707C); `sb` (func_15006590); only game_33990 |
| 0x800BE3DC | `s16 D_800BE3DC` | `sh` (func_15007778, func_151DFF38); address (func_15006590) |
| 0x800BE3DE | `s8 D_800BE3DE` | `sb` (func_15006590, func_15007778); `lbu` (func_151DF574) |
| 0x800BE3DF | `s8 D_800BE3DF` | `sb` (func_150064E0, func_15006590, func_151DFF38, func_1509C3A0); `lb` (func_15006590, func_15006BEC, func_1507D4F8, func_1507E114, func_1509FE0C, func_151E327C) |
| 0x800BE3E0 | `u8 D_800BE3E0` | `sb` (func_15006590, func_15007B3C, func_1509F850, func_151DFF38); `lbu` (func_15006BEC, func_1507D4F8, func_1507E114, func_1509FE0C, func_151E327C) |
| 0x800BE3E4 | `u32 D_800BE3E4` | address, `sw` through it and `lw` (func_15006590), address (func_15006BEC, func_1510AA44); `lw` (func_15007B3C); `sw` (func_15097A8C, func_151DFF38, func_151E2834, func_151E30C4); 4-aligned after 0x3E1 |
| 0x800BE3E8 | `s32 D_800BE3E8` | `sw` (func_150064E0, func_15006590), `lw` (func_15006590), address (func_15006BEC, func_151DDC20) |
| 0x800BE3EC | `s8 D_800BE3EC` | `sb` only by game_33990's seven setters (func_1500764C..func_15007750); `lb` (func_1501C57C) |
| 0x800BE3F0 | `u8 *D_800BE3F0` | address in `fp`, `lw`/`sw` through it (func_15006590, func_15006BEC: allocated by func_1502B5C8); `lw`/`sw` (func_1501C57C); 4-aligned after 0x3ED |
| 0x800BE3F8 | `u8 D_800BE3F8[0x30]` | 3 records of 0x10 (func_15006BEC loop end `D_800BE428`; func_15007778 stores +8/+0x18/+0x28 and +0xE/+0x1E/+0x2E); address (func_15006590, func_151DFF38, func_151EC3E8); 8-aligned after 0x3F4 |

The gaps `0x3E1..0x3E3`, `0x3ED..0x3EF`, `0x3F4..0x3F7` are alignment padding of the next object,
`0x428..0x42F` the 16-byte section end.

## Check

`mips-linux-gnu-nm -n` of the compiled object lists the 12 objects at offsets `0x0..0x108`
(address - `0x800BE2F0` for each); `objdump -h` gives a `0x140`-byte `.bss` with 16-byte
alignment, which the `ASSERT` pins. In the integrated map `.game_bss_33990` starts at
`0x800BE2F0`. With the definitions, func_15007778 compiles text-identical to the target (its four
`sb` share one `lui at`) and every other function of the file keeps its bytes.
