import os
import sys
from pathlib import Path
import pytest

# Ensure repository root is on sys.path so tools.objdiff can be imported
REPO_ROOT = Path(__file__).resolve().parent.parent.parent
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

import tools.objdiff as objdiff

RODATA_VRAM = 0x15058000
RODATA_SIZE = 0x1000
DATA_VRAM = 0x15059000
DATA_SIZE = 0x1000
BSS_VRAM = 0x1505A000
BSS_SIZE = 0x1000
FAKE_OBJ_PATH = "fake_object.o"
REAL_SECTION_VRAMS = objdiff.object_section_vrams
REAL_TEXT_RELOCS = objdiff.get_text_relocs


@pytest.fixture(autouse=True)
def mock_sections(monkeypatch):
    """Supply real section sizes and vrams for fake object paths without requiring ELF binaries."""
    sec_sizes = {".rodata": RODATA_SIZE, ".data": DATA_SIZE, ".bss": BSS_SIZE}
    vrams = {".rodata": RODATA_VRAM, ".data": DATA_VRAM, ".bss": BSS_VRAM}
    monkeypatch.setattr(objdiff, "get_section_sizes", lambda obj_path: sec_sizes)
    monkeypatch.setattr(objdiff, "object_section_vrams", lambda obj_path, absolute, named=None: vrams)
    return {"sec_sizes": sec_sizes, "vrams": vrams}


def test_paired_hi16_lo16_to_own_rodata():
    """Case 1: Paired HI16/LO16 to an absolute symbol inside own .rodata.

    The reloc target becomes '.rodata' and the immediates encode the section offset;
    the same address expressed as '.rodata'+addend in the 'built' style normalises
    to identical text+relocs.
    """
    offset = 0x0040
    sym_name = "D_15058040"
    absolute = {sym_name: RODATA_VRAM + offset}

    # Expected style (asm): relocations target absolute symbol D_15058040 with 0 immediates:
    # lui $at, 0x0000; lw $v0, 0x0000($at)
    text_exp = (0x3C010000).to_bytes(4, "big") + (0x8C220000).to_bytes(4, "big")
    relocs_exp = [
        (0, "R_MIPS_HI16", sym_name),
        (4, "R_MIPS_LO16", sym_name),
    ]

    # Built style (C / IDO output): relocations target .rodata directly,
    # instructions already encode section offset 0x0040:
    # lui $at, 0x0000; lw $v0, 0x0040($at)
    text_built = (0x3C010000).to_bytes(4, "big") + (0x8C220040).to_bytes(4, "big")
    relocs_built = [
        (0, "R_MIPS_HI16", ".rodata"),
        (4, "R_MIPS_LO16", ".rodata"),
    ]

    # Normalise expected style
    norm_text_exp, norm_relocs_exp = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_exp, relocs_exp, absolute
    )

    # Reloc targets become .rodata
    assert norm_relocs_exp == [(0, "R_MIPS_HI16", ".rodata"), (4, "R_MIPS_LO16", ".rodata")]
    # Immediates encode the section offset (HI16: 0x0000, LO16: 0x0040)
    assert norm_text_exp == text_built

    # Normalise built style
    norm_text_built, norm_relocs_built = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_built, relocs_built, absolute
    )

    # Both styles normalise to identical text bytes and relocs
    assert norm_text_exp == norm_text_built
    assert norm_relocs_exp == norm_relocs_built


def test_differing_hi16_immediate():
    """Case 2: Two inputs differing ONLY in the HI16 immediate (addend differs by 0x10000).

    Normalised outputs must differ. (This tests the bug fixed in commit 0e86b1cc;
    pre-fix code 7e40c10c ignored the HI16 immediate and collapsed both to identical output).
    """
    offset = 0x0040
    sym_name = "D_15058040"
    absolute = {sym_name: RODATA_VRAM + offset}

    # Input A: HI16 immediate 0x0000, LO16 immediate 0x0000 (addend = 0x0)
    # lui $at, 0x0000; lw $v0, 0x0000($at)
    text_a = (0x3C010000).to_bytes(4, "big") + (0x8C220000).to_bytes(4, "big")
    relocs_a = [
        (0, "R_MIPS_HI16", sym_name),
        (4, "R_MIPS_LO16", sym_name),
    ]

    # Input B: HI16 immediate 0x0001, LO16 immediate 0x0000 (addend = 0x10000)
    # lui $at, 0x0001; lw $v0, 0x0000($at)
    text_b = (0x3C010001).to_bytes(4, "big") + (0x8C220000).to_bytes(4, "big")
    relocs_b = [
        (0, "R_MIPS_HI16", sym_name),
        (4, "R_MIPS_LO16", sym_name),
    ]

    norm_text_a, norm_relocs_a = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_a, relocs_a, absolute
    )
    norm_text_b, norm_relocs_b = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_b, relocs_b, absolute
    )

    # Reloc targets both become .rodata
    assert norm_relocs_a == [(0, "R_MIPS_HI16", ".rodata"), (4, "R_MIPS_LO16", ".rodata")]
    assert norm_relocs_b == [(0, "R_MIPS_HI16", ".rodata"), (4, "R_MIPS_LO16", ".rodata")]

    # Normalised outputs must differ
    assert norm_text_a != norm_text_b

    # Verify exact returned text bytes:
    # Input A value = offset + 0x0 = 0x0040 -> HI16 field = 0x0000, LO16 field = 0x0040
    assert norm_text_a == (0x3C010000).to_bytes(4, "big") + (0x8C220040).to_bytes(4, "big")
    # Input B value = offset + 0x10000 = 0x10040 -> HI16 field = 0x0001, LO16 field = 0x0040
    assert norm_text_b == (0x3C010001).to_bytes(4, "big") + (0x8C220040).to_bytes(4, "big")


def test_unpaired_hi16_preserves_immediate():
    """Case 3: Unpaired HI16 (no matching LO16).

    Its own immediate is preserved in the computed value (output differs when HI16
    immediate differs).
    """
    offset = 0x0040
    sym_name = "D_15058040"
    absolute = {sym_name: RODATA_VRAM + offset}

    # Input 1: HI16 immediate = 0x0000
    text_1 = (0x3C010000).to_bytes(4, "big")
    relocs_1 = [(0, "R_MIPS_HI16", sym_name)]

    # Input 2: HI16 immediate = 0x0007
    text_2 = (0x3C010007).to_bytes(4, "big")
    relocs_2 = [(0, "R_MIPS_HI16", sym_name)]

    norm_text_1, norm_relocs_1 = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_1, relocs_1, absolute
    )
    norm_text_2, norm_relocs_2 = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_2, relocs_2, absolute
    )

    # Relocs target .rodata
    assert norm_relocs_1 == [(0, "R_MIPS_HI16", ".rodata")]
    assert norm_relocs_2 == [(0, "R_MIPS_HI16", ".rodata")]

    # Outputs differ because HI16 immediate is preserved
    assert norm_text_1 != norm_text_2

    # Verify exact returned text bytes:
    # Input 1: value = offset + 0x0 = 0x0040 -> field = 0x0000
    assert norm_text_1 == (0x3C010000).to_bytes(4, "big")
    # Input 2: value = offset + (7 << 16) = 0x70040 -> field = ((0x70040 + 0x8000) >> 16) & 0xFFFF = 0x0007
    assert norm_text_2 == (0x3C010007).to_bytes(4, "big")


def test_extern_target_left_untouched():
    """Case 4: A target outside own sections (an extern) is left untouched."""
    # Target address outside .rodata and .data
    extern_addr = 0x15001000
    sym_name = "D_15001000"
    absolute = {sym_name: extern_addr}

    input_text = (0x3C010002).to_bytes(4, "big") + (0x8C220003).to_bytes(4, "big")
    input_relocs = [
        (0, "R_MIPS_HI16", sym_name),
        (4, "R_MIPS_LO16", sym_name),
    ]

    norm_text, norm_relocs = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, input_text, input_relocs, absolute
    )

    # Returned text bytes and relocs are completely untouched
    assert norm_text == input_text
    assert norm_relocs == input_relocs

    # Also verify with a named extern symbol not present in absolute map
    named_extern_relocs = [
        (0, "R_MIPS_HI16", "some_extern_symbol"),
        (4, "R_MIPS_LO16", "some_extern_symbol"),
    ]
    norm_text_named, norm_relocs_named = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, input_text, named_extern_relocs, absolute
    )
    assert norm_text_named == input_text
    assert norm_relocs_named == named_extern_relocs


def test_alias_in_bss_vs_symbol_plus_addend():
    """Case 5: An alias inside .bss (absolute/splat) vs defined symbol + addend.

    When expected asm references an interior alias (e.g. D_1505A062 defined in
    undefined_syms) while C references a base symbol with an addend (e.g.
    D_1505A060 + 0x2), both resolve to the same VRAM address inside .bss and
    normalise to identical .bss-relative text bytes and relocs.
    """
    base_offset = 0x0060
    addend = 0x0002
    alias_offset = base_offset + addend  # 0x0062

    sym_base = f"D_{BSS_VRAM + base_offset:08X}"
    sym_alias = f"D_{BSS_VRAM + alias_offset:08X}"
    absolute = {sym_alias: BSS_VRAM + alias_offset}

    # Expected style: relocations target interior alias with 0 addend in instruction
    text_exp = (0x3C010000).to_bytes(4, "big") + (0xA02F0000).to_bytes(4, "big")
    relocs_exp = [
        (0, "R_MIPS_HI16", sym_base),
        (4, "R_MIPS_LO16", sym_alias),
    ]

    # Built style: relocations target base symbol, instruction encodes addend
    text_built = (0x3C010000).to_bytes(4, "big") + (0xA02F0000 | addend).to_bytes(4, "big")
    relocs_built = [
        (0, "R_MIPS_HI16", sym_base),
        (4, "R_MIPS_LO16", sym_base),
    ]

    norm_text_exp, norm_relocs_exp = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_exp, relocs_exp, absolute
    )
    norm_text_built, norm_relocs_built = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_built, relocs_built, absolute
    )

    # Both targets become .bss
    assert norm_relocs_exp == [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]
    assert norm_relocs_built == [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]

    # Both encode identical section offsets
    assert norm_text_exp == norm_text_built
    assert norm_relocs_exp == norm_relocs_built


def test_different_bss_addresses_differ():
    """Case 6: References to different addresses in .bss must remain different.

    Genuine differences in .bss targets (e.g. D_1505A062 vs D_1505A060 + 0x3)
    must produce different normalised text immediates.
    """
    base_offset = 0x0060
    sym_base = f"D_{BSS_VRAM + base_offset:08X}"
    alias_offset = base_offset + 0x0002
    sym_alias = f"D_{BSS_VRAM + alias_offset:08X}"
    absolute = {sym_alias: BSS_VRAM + alias_offset}

    # Input 1 targets alias at offset 0x0062
    text_1 = (0x3C010000).to_bytes(4, "big") + (0xA02F0000).to_bytes(4, "big")
    relocs_1 = [
        (0, "R_MIPS_HI16", sym_base),
        (4, "R_MIPS_LO16", sym_alias),
    ]

    # Input 2 targets base symbol + addend 0x0003 (offset 0x0063)
    text_2 = (0x3C010000).to_bytes(4, "big") + (0xA02F0003).to_bytes(4, "big")
    relocs_2 = [
        (0, "R_MIPS_HI16", sym_base),
        (4, "R_MIPS_LO16", sym_base),
    ]

    norm_text_1, norm_relocs_1 = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_1, relocs_1, absolute
    )
    norm_text_2, norm_relocs_2 = objdiff.normalise_own_section_relocs(
        FAKE_OBJ_PATH, text_2, relocs_2, absolute
    )

    # Both targets become .bss
    assert norm_relocs_1 == [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]
    assert norm_relocs_2 == [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]

    # But normalised text must differ due to differing offsets (0x0062 vs 0x0063)
    assert norm_text_1 != norm_text_2


def _reloc_objects(monkeypatch, built, expected, syms=None):
    """Fake objects: {path: (text, relocs)}; .data/.rodata empty in both."""
    objs = {"built.o": built, "expected/build/game-integrated/us/src/game/x.o": expected}
    monkeypatch.setattr(objdiff, "get_section_bytes",
                        lambda p, sec: objs[p][0] if sec == ".text" else b"")
    monkeypatch.setattr(objdiff, "get_text_relocs", lambda p: objs[p][1])
    monkeypatch.setattr(objdiff, "symbol_addresses", lambda p: dict(syms or {}))
    return "built.o", "expected/build/game-integrated/us/src/game/x.o"


def _hi_lo(hi, lo):
    # lui $at, hi; lbu $v0, lo($at)
    return (0x3C010000 | hi).to_bytes(4, "big") + (0x90220000 | (lo & 0xFFFF)).to_bytes(4, "big")


def test_reloc_equivalent_split_splat_label(monkeypatch):
    """`D_150506D0 + 5` (C indexes the array) vs expected's split label `D_150506D5`."""
    b, e = _reloc_objects(monkeypatch,
                          (_hi_lo(0, 5), [(0, "R_MIPS_HI16", "D_150506D0"), (4, "R_MIPS_LO16", "D_150506D0")]),
                          (_hi_lo(0, 0), [(0, "R_MIPS_HI16", "D_150506D5"), (4, "R_MIPS_LO16", "D_150506D5")]))
    assert objdiff.reloc_equivalent(b, e)


def test_reloc_equivalent_named_symbol(monkeypatch):
    b, e = _reloc_objects(monkeypatch,
                          (_hi_lo(0, 5), [(0, "R_MIPS_HI16", "gTable"), (4, "R_MIPS_LO16", "gTable")]),
                          (_hi_lo(0, 0), [(0, "R_MIPS_HI16", "D_150506D5"), (4, "R_MIPS_LO16", "D_150506D5")]),
                          {"gTable": 0x150506D0})
    assert objdiff.reloc_equivalent(b, e)


REAL_SYMBOL_ADDRESSES = objdiff.symbol_addresses


def test_reloc_equivalent_resolves_the_other_segments_link_symbols(monkeypatch):
    """Game C naming main's `frameSteps` (config/symbols/us.txt, which the game link PROVIDEs too)
    against expected's `D_800BE9A0`: resolved through the real symbol files, not the game file alone."""
    b, e = _reloc_objects(monkeypatch,
                          (_hi_lo(0, 0), [(0, "R_MIPS_HI16", "frameSteps"), (4, "R_MIPS_LO16", "frameSteps")]),
                          (_hi_lo(0, 0), [(0, "R_MIPS_HI16", "D_800BE9A0"), (4, "R_MIPS_LO16", "D_800BE9A0")]))
    monkeypatch.setattr(objdiff, "symbol_addresses", REAL_SYMBOL_ADDRESSES)
    monkeypatch.setattr(objdiff, "absolute_symbols", lambda: {})
    assert objdiff.reloc_equivalent(b, e)
    game_only = objdiff.project.symbols("game")
    monkeypatch.setattr(objdiff, "symbol_addresses", lambda p: dict(game_only))
    assert not objdiff.reloc_equivalent(b, e)
    main_syms = REAL_SYMBOL_ADDRESSES("expected/build/us/src/done/main/init_1050.o")
    assert main_syms.items() >= objdiff.project.symbols("game").items() - objdiff.project.symbols("main").items()


@pytest.mark.parametrize("built_lo, syms", [(4, {}), (5, None)])
def test_reloc_equivalent_rejects_other_address_or_unknown_symbol(monkeypatch, built_lo, syms):
    name = "D_150506D0" if syms is not None else "gUnknown"
    b, e = _reloc_objects(monkeypatch,
                          (_hi_lo(0, built_lo), [(0, "R_MIPS_HI16", name), (4, "R_MIPS_LO16", name)]),
                          (_hi_lo(0, 0), [(0, "R_MIPS_HI16", "D_150506D5"), (4, "R_MIPS_LO16", "D_150506D5")]),
                          syms)
    assert not objdiff.reloc_equivalent(b, e)


def test_reloc_equivalent_rejects_different_instruction(monkeypatch):
    text_b = (0x3C010000).to_bytes(4, "big") + (0x8C220005).to_bytes(4, "big")  # lw, not lbu
    b, e = _reloc_objects(monkeypatch,
                          (text_b, [(0, "R_MIPS_HI16", "D_150506D0"), (4, "R_MIPS_LO16", "D_150506D0")]),
                          (_hi_lo(0, 0), [(0, "R_MIPS_HI16", "D_150506D5"), (4, "R_MIPS_LO16", "D_150506D5")]))
    assert not objdiff.reloc_equivalent(b, e)


W = lambda *xs: b"".join(x.to_bytes(4, "big") for x in xs)


def test_reloc_equivalent_pairs_hi16_in_table_order(monkeypatch):
    """Three `lui`s of one symbol precede their LO16s; the relocation table keeps each HI16 right before
    its LO16 (0x0/0x14, 0x4/0x10, 0x8/0xC), and the a0 pair carries +0x1C, which expected reaches
    through the split label D_1502EC4C (= gTable + 0x1C)."""
    # lui v1; lui a0; lui a2; addiu a2,a2,0; addiu a0,a0,lo; addiu v1,v1,0
    built = W(0x3C030000, 0x3C040000, 0x3C060000, 0x24C60000, 0x2484001C, 0x24630000)
    exp = W(0x3C030000, 0x3C040000, 0x3C060000, 0x24C60000, 0x24840000, 0x24630000)
    sym = lambda a0: [(0, "R_MIPS_HI16", "gTable"), (20, "R_MIPS_LO16", "gTable"), (4, "R_MIPS_HI16", a0),
                      (16, "R_MIPS_LO16", a0), (8, "R_MIPS_HI16", "gTable"), (12, "R_MIPS_LO16", "gTable")]
    b, e = _reloc_objects(monkeypatch, (built, sym("gTable")), (exp, sym("D_1502EC4C")),
                          {"gTable": 0x1502EC30})
    assert objdiff.pair_addends(built, sym("gTable"))[4] == 0x1C
    assert objdiff.reloc_equivalent(b, e)


# A switch, scaled down: cases 1 and 2 both load gPitchTable through t2. Case 1's `lui` (-> 0) and
# case 2's (-> 4) both precede case 1's `lh t2, %lo(gPitchTable)(t2)` (-> 8); case 2's `%lo(+2)` is
# at 12. Table order (as both IDO objects emit it): 0/8, then 4/12.
PITCH = {"gPitchTable": 0x1502F498}


def _case_loads(case2_lo):
    return W(0x3C0A0000, 0x3C0A0000, 0x854A0000, 0x854A0000 | case2_lo)


def _case_relocs(case2_tgt):
    return [(0, "R_MIPS_HI16", "gPitchTable"), (8, "R_MIPS_LO16", "gPitchTable"),
            (4, "R_MIPS_HI16", case2_tgt), (12, "R_MIPS_LO16", case2_tgt)]


def _objdump_relocs(monkeypatch, tables):
    """The real get_text_relocs, reading `objdump -r` output that lists TABLES[path] in table order."""
    def check_output(cmd, **kwargs):
        rows = "".join(f"{off:08x} {rtype:<17} {tgt}\n" for off, rtype, tgt in tables[cmd[-1]])
        return (f"\n{cmd[-1]}:     file format elf32-tradbigmips\n\nRELOCATION RECORDS FOR [.text]:\n"
                f"OFFSET   TYPE              VALUE\n{rows}").encode()
    monkeypatch.setattr(objdiff, "get_text_relocs", REAL_TEXT_RELOCS)
    monkeypatch.setattr(objdiff.subprocess, "check_output", check_output)


@pytest.mark.parametrize("case2_lo, ok", [(2, True), (4, False)])
def test_reloc_equivalent_pairs_switch_case_lui_in_table_order(monkeypatch, case2_lo, ok):
    """A copy retiring the split label D_1502F49A as `gPitchTable[1]`: relocations sorted by offset
    paired case 2's HI16 with case 1's `%lo` (+0: 0x1502F498 vs 0x1502F49A) and failed `--reloc-ok`."""
    built = _case_loads(case2_lo)
    assert objdiff.pair_addends(built, _case_relocs("gPitchTable"))[4] == case2_lo
    b, e = _reloc_objects(monkeypatch, (built, None), (_case_loads(0), None), PITCH)
    _objdump_relocs(monkeypatch, {b: _case_relocs("gPitchTable"), e: _case_relocs("D_1502F49A")})
    assert objdiff.get_text_relocs(b) == _case_relocs("gPitchTable")
    assert objdiff.reloc_equivalent(b, e) is ok


@pytest.mark.parametrize("case2_lo, ok", [(2, True), (4, False)])
def test_text_matches_pairs_switch_case_lui_in_table_order(monkeypatch, case2_lo, ok):
    b, e = _text_objects(monkeypatch, (_case_loads(case2_lo), None), (_case_loads(0), None), {}, PITCH)
    _objdump_relocs(monkeypatch, {b: _case_relocs("gPitchTable"), e: _case_relocs("D_1502F49A")})
    assert objdiff.text_matches(b, e) is ok


def test_pair_addends_shared_lui_and_grouped_hi16():
    """A LO16 without its own HI16 (a second load through a shared `lui`) takes the latest HI16 of its
    target; several HI16s before one LO16 (gas's grouping) all pair with it."""
    text = W(0x3C010001, 0x8C220010, 0x8C230014, 0x3C040002, 0x3C050002, 0x24A5FFF0)
    relocs = [(0, "R_MIPS_HI16", "x"), (4, "R_MIPS_LO16", "x"), (8, "R_MIPS_LO16", "x"),
              (12, "R_MIPS_HI16", "y"), (16, "R_MIPS_HI16", "y"), (20, "R_MIPS_LO16", "y")]
    assert objdiff.pair_addends(text, relocs) == {0: 0x10010, 4: 0x10010, 8: 0x10014,
                                                  12: 0x1FFF0, 16: 0x1FFF0, 20: 0x1FFF0}


# game_20AE20 (a D4L probe copy vs the merged TU, 2026-11-30): one `lui at` shared by three byte stores
# to S+2, S+1, S. The copy names split labels and its table pairs the HI16 with the S+2 store; the
# merged TU names S everywhere and its table pairs the HI16 with the S store. Both link to the same
# `lui` (%hi(S+2) == %hi(S)), so a HI16 compares %hi, not the full address of its table partner.
def _shared_lui(los):
    return W(0x3C010000, 0xA02F0000 | los[0], 0xA02E0000 | los[1], 0xA02D0000 | los[2])


def _split(s):
    """The copy's table: split labels D_<S+2>, D_<S+1> and gFlags; the HI16 pairs with the S+2 store."""
    return [(0, "R_MIPS_HI16", f"D_{s + 2:08X}"), (4, "R_MIPS_LO16", f"D_{s + 2:08X}"),
            (8, "R_MIPS_LO16", f"D_{s + 1:08X}"), (12, "R_MIPS_LO16", "gFlags")]


MERGED = [(0, "R_MIPS_HI16", "gFlags"), (12, "R_MIPS_LO16", "gFlags"), (4, "R_MIPS_LO16", "gFlags"),
          (8, "R_MIPS_LO16", "gFlags")]


@pytest.mark.parametrize("labels, ok", [(0x1502F498, True), (0x1502F499, False)])
def test_reloc_equivalent_shared_lui_hi16_compares_its_hi_half(monkeypatch, labels, ok):
    """gFlags = 0x1502F498; split labels of another address (0x1502F499) still fail through the LO16s."""
    b, e = _reloc_objects(monkeypatch, (_shared_lui((0, 0, 0)), _split(labels)), (_shared_lui((2, 1, 0)), MERGED),
                          {"gFlags": 0x1502F498})
    assert objdiff.reloc_equivalent(b, e) is ok


@pytest.mark.parametrize("flags, ok", [(0x1502F498, True), (0x15037FFE, False)])
def test_text_matches_shared_lui_hi16_compares_its_hi_half(monkeypatch, flags, ok):
    """At 0x15037FFE every LO16 still resolves alike, but %hi(S + 2) = 0x1504 and %hi(S) = 0x1503."""
    b, e = _text_objects(monkeypatch, (_shared_lui((0, 0, 0)), _split(flags)), (_shared_lui((2, 1, 0)), MERGED),
                         {}, {"gFlags": flags})
    assert objdiff.text_matches(b, e) is ok


def _data_offsets(monkeypatch, built, expected):
    tables = {"built.o": built, "expected/build/game-integrated/us/src/game/x.o": expected}
    monkeypatch.setattr(objdiff, "data_symbol_offsets", lambda p: tables[p])


def _sw_pair(lo):
    # lui $at, 0; sw $v0, lo($at)
    return (0x3C010000).to_bytes(4, "big") + (0xAC220000 | (lo & 0xFFFF)).to_bytes(4, "big")


def test_reloc_equivalent_function_local_static_bss(monkeypatch):
    """A function-local `static u64 D_150655E8` relocates against `.bss + 0x4598`; expected names
    the file-scope symbol it defines at that .bss offset."""
    b, e = _reloc_objects(monkeypatch,
                          (_sw_pair(0x4598), [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]),
                          (_sw_pair(0), [(0, "R_MIPS_HI16", "D_150655E8"), (4, "R_MIPS_LO16", "D_150655E8")]))
    _data_offsets(monkeypatch, {".bss": (".bss", 0)},
                  {".bss": (".bss", 0), "D_150655E8": (".bss", 0x4598)})
    assert objdiff.reloc_equivalent(b, e)


def test_reloc_equivalent_bss_offset_past_0x8000(monkeypatch):
    """A HI16/LO16 pair whose LO16 is negative (`lui 1; sw -0x7FF8`) still resolves to .bss + 0x8008."""
    text_b = (0x3C010001).to_bytes(4, "big") + (0xAC228008).to_bytes(4, "big")
    b, e = _reloc_objects(monkeypatch,
                          (text_b, [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]),
                          (_sw_pair(8), [(0, "R_MIPS_HI16", "D_x"), (4, "R_MIPS_LO16", "D_x")]))
    _data_offsets(monkeypatch, {".bss": (".bss", 0)}, {".bss": (".bss", 0), "D_x": (".bss", 0x8000)})
    assert objdiff.reloc_equivalent(b, e)


@pytest.mark.parametrize("built_lo, exp_offsets", [
    (0x4590, {".bss": (".bss", 0), "D_150655E8": (".bss", 0x4598)}),   # other .bss offset
    (0x4598, {".bss": (".bss", 0), "D_150655E8": (".data", 0x4598)}),  # same offset, other section
    (0x4598, {".bss": (".bss", 0)}),                                   # expected symbol is an extern
])
def test_reloc_equivalent_rejects_other_data_location(monkeypatch, built_lo, exp_offsets):
    b, e = _reloc_objects(monkeypatch,
                          (_sw_pair(built_lo), [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]),
                          (_sw_pair(0), [(0, "R_MIPS_HI16", "D_150655E8"), (4, "R_MIPS_LO16", "D_150655E8")]))
    _data_offsets(monkeypatch, {".bss": (".bss", 0)}, exp_offsets)
    assert not objdiff.reloc_equivalent(b, e)


def _text_objects(monkeypatch, built, expected, vrams, syms=None):
    """Fake objects for text_matches: {path: (text, relocs)} and {path: section bases}."""
    objs = {"built.o": built, "expected/build/game-integrated/us/src/game/x.o": expected}
    monkeypatch.setattr(objdiff, "get_section_bytes", lambda p, sec: objs[p][0] if sec == ".text" else b"")
    monkeypatch.setattr(objdiff, "get_text_relocs", lambda p: objs[p][1])
    monkeypatch.setattr(objdiff, "object_section_vrams", lambda p, absolute, named=None: vrams.get(p, {}))
    monkeypatch.setattr(objdiff, "symbol_addresses", lambda p: dict(syms or {}))
    monkeypatch.setattr(objdiff, "absolute_symbols", lambda: {})
    monkeypatch.setattr(objdiff, "text_symbols", lambda p: {})
    monkeypatch.setattr(objdiff, "resolve_branches", lambda p, t, r: (t, r))
    return "built.o", "expected/build/game-integrated/us/src/game/x.o"


BSS = [(0, "R_MIPS_HI16", ".bss"), (4, "R_MIPS_LO16", ".bss")]


@pytest.mark.parametrize("built_lo, built_base, ok", [
    (0x9D8, 0x15070560, True),   # a carve moved the .bss base: the same static at 0x15070F38
    (0x9D0, 0x15070560, False),  # another address
    (0x148, 0x15070560, False),  # the old section offset in the moved section: another address
    (0x148, None, True),         # no built base known: expected's (an unmoved section), same offset
    (0x9D8, None, False),
])
def test_text_matches_own_bss_by_final_address(monkeypatch, built_lo, built_base, ok):
    vrams = {"expected/build/game-integrated/us/src/game/x.o": {".bss": 0x15070DF0}}
    if built_base is not None:
        vrams["built.o"] = {".bss": built_base}
    b, e = _text_objects(monkeypatch, (_sw_pair(built_lo), BSS), (_sw_pair(0x148), BSS), vrams)
    assert objdiff.text_matches(b, e) is ok


@pytest.mark.parametrize("addr, ok", [(0x15070F38, True), (0x15070F3C, False)])
def test_text_matches_named_global_vs_expected_static(monkeypatch, addr, ok):
    """A static of expected (`.bss + 0x148`) the copy defines as a named global in the symbol file."""
    named = [(0, "R_MIPS_HI16", "gPitch"), (4, "R_MIPS_LO16", "gPitch")]
    b, e = _text_objects(monkeypatch, (_sw_pair(0), named), (_sw_pair(0x148), BSS),
                         {"built.o": {".bss": 0x15070560}, "expected/build/game-integrated/us/src/game/x.o": {".bss": 0x15070DF0}},
                         {"gPitch": addr})
    assert objdiff.text_matches(b, e) is ok


def test_section_vrams_from_symbol_file_names(monkeypatch):
    """A section whose labels were all renamed takes its base from the symbol file; splat labels win."""
    readelf = ("    29: 0000002c     4 OBJECT  GLOBAL DEFAULT    7 gAmbientAudioLevels\n"
               "     6: 00000010     1 OBJECT  GLOBAL DEFAULT    6 sSfxMode\n"
               "     5: 00000000   352 OBJECT  GLOBAL DEFAULT    6 D_150454F0\n")
    monkeypatch.setattr(objdiff.subprocess, "check_output", lambda *a, **k: readelf.encode())
    monkeypatch.setattr(objdiff, "section_name_map", lambda p: {6: ".data", 7: ".bss"})
    named = {"gAmbientAudioLevels": 0x1507058C, "sSfxMode": 0x90000000}
    assert REAL_SECTION_VRAMS("x.o", {}, named) == {".bss": 0x15070560, ".data": 0x150454F0}
    assert REAL_SECTION_VRAMS("x.o", {}) == {".data": 0x150454F0}
