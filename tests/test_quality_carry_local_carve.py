"""`quality.py carry`: layout-keeping carves of a .c file's own records (`scope_equivalent` ->
`local_carve`, `carve_guard`, `pointee_only`). Needs libclang (`clang.cindex`, as the tool's own
`uv run`); skipped without it:

  uv run --with libclang==18.1.1 python -m unittest discover -s tests -p test_quality_carry_local_carve.py
"""
from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
try:
    from clang.cindex import CursorKind, TokenKind
    import quality
except ImportError:  # no libclang bindings (the build container)
    quality = None

PATH = "src/game/_carry_local_carve_test.c"  # virtual: parsed from unsaved text only
HDR = "_carry_local_carve_test.h"  # written to a temporary include directory per version

INNER = """typedef struct Inner {
    unsigned char pad0[8];
    short a;
} Inner;
"""
INNER_GROWN = """typedef struct Inner {
    unsigned char pad0[8];
    short a;
    unsigned char tail;
} Inner;
"""
STATE = """typedef struct State {
    int x;
    unsigned char pad4[12];
    float y;
    union {
        struct { short s0; short s1; } pair;
        int word;
    } u;
    Inner *inner;
} State;
"""
FUNCS = """extern State *gState;
typedef struct Holder { int w; Inner in; int z; } Holder;
extern Holder *gHolder;
#define INNER_OF(s) ((s)->inner)

void untouched(void) { gState->y = 1.0f; }
void padAccess(void) { gState->pad4[3] = 1; }
int sizeofState(void) { return sizeof(State); }
void unionWord(void) { gState->u.word = 0; }
void innerIndex(void) { gState->inner[1].a = 0; }
void innerArith(void) { gState->x = (int)(gState->inner + 1); }
int sizeofInner(void) { return sizeof(Inner); }
void innerByValue(void) { Inner copy; copy.a = 0; gState->x = copy.a; }
void holderTail(void) { gHolder->z = 0; }
void innerMacro(void) { INNER_OF(gState)->a = 1; }
typedef Inner InnerAlias;
int sizeofAlias(void) { return sizeof(InnerAlias); }
"""


def text(inner=INNER, state=STATE):
    return inner + state + FUNCS


@unittest.skipIf(quality is None, "libclang bindings (clang.cindex) not installed")
class LocalCarveTests(unittest.TestCase):
    def equivalent(self, old, new, func, hdr_old=None, hdr_new=None):
        """`scope_equivalent` of FUNC between the texts OLD and NEW of PATH, as `_carry_job` calls it;
        HDR_OLD / HDR_NEW: the text of a header HDR each version includes."""
        def side(src, hdr, tmp):
            extra = ()
            if hdr is not None:
                Path(tmp, HDR).write_text(hdr, encoding="utf-8")
                extra = (f"-I{tmp}",)
            tu = quality.clint.parse(PATH, extra=extra, unsaved=[(PATH, src)])
            self.assertEqual(tu.diagnostics_errors, 0, [str(d) for d in tu.diagnostics])
            scope = quality.Scope(tu, [(PATH, src)])
            fn = next(c for c in tu.cursor.get_children()
                      if c.kind == CursorKind.FUNCTION_DECL and c.spelling == func and c.is_definition())
            lo, hi = fn.extent.start.line, fn.extent.end.line
            body = [t for t in quality.file_tokens(tu, PATH) if lo <= t.location.line <= hi]
            names = [t.spelling for t in body if t.kind == TokenKind.IDENTIFIER]
            return body, scope, scope.closure(names, pastes=True)

        with tempfile.TemporaryDirectory() as otmp, tempfile.TemporaryDirectory() as ntmp:
            ob, oscope, ocl = side(old, hdr_old, otmp)
            nb, nscope, ncl = side(new, hdr_new, ntmp)
            return quality.scope_equivalent(PATH, ob, nb, ocl, ncl, oscope, nscope, rev=(oscope, ocl))

    def assertCarried(self, res, *how):
        moved, why = res
        self.assertIsNone(why)
        self.assertIsNotNone(moved)
        for h in how:
            self.assertIn(h, {m for m in moved.values() if m})

    def assertSkipped(self, res, why_part):
        moved, why = res
        self.assertIsNone(moved)
        self.assertIn(why_part, why)

    # padding carved into named fields, the padding array shortened around them
    CARVED = STATE.replace("    unsigned char pad4[12];\n",
                           "    unsigned char pad4[4];\n    float z;\n    unsigned char pad12[4];\n")

    def test_carve_carries_untouched_body(self):
        self.assertCarried(self.equivalent(text(), text(state=self.CARVED), "untouched"),
                           "record State carved, same layout")

    def test_carve_carries_body_indexing_shortened_pad(self):
        # gState->pad4[3]: same address after pad4[12] -> pad4[4]; the body text is unchanged
        self.assertCarried(self.equivalent(text(), text(state=self.CARVED), "padAccess"),
                           "record State carved, same layout")

    def test_carve_with_sizeof_skips(self):
        self.assertSkipped(self.equivalent(text(), text(state=self.CARVED), "sizeofState"),
                           "array State.pad4 resized and sizeof reached")

    def test_union_variant_that_fits_carries(self):
        new = STATE.replace("        int word;\n", "        int word;\n        struct { unsigned char b[4]; } bytes;\n")
        self.assertCarried(self.equivalent(text(), text(state=new), "unionWord"),
                           "record State carved, same layout")

    def test_union_variant_that_grows_skips(self):
        new = STATE.replace("        int word;\n", "        int word;\n        struct { int a, b; } big;\n")
        self.assertSkipped(self.equivalent(text(), text(state=new), "untouched"), "layout changed: ")

    def test_surviving_field_moved_skips(self):
        new = STATE.replace("pad4[12]", "pad4[16]")
        self.assertSkipped(self.equivalent(text(), text(state=new), "untouched"), "State y offset 0x10 -> 0x14")

    def test_surviving_field_retyped_skips(self):
        new = STATE.replace("    float y;\n", "    int y;\n")
        self.assertSkipped(self.equivalent(text(), text(state=new), "untouched"), "State y type float -> int")

    def test_body_using_carved_field_skips(self):
        # the body respelled to the new field: a real re-review (its tokens changed)
        new = text(state=self.CARVED).replace("gState->pad4[3] = 1;", "gState->z = 1.0f;")
        moved, why = self.equivalent(text(), new, "padAccess")
        self.assertIsNone(moved)

    # tail growth of a record reached only through a pointer field (`pointee_only`)
    def test_tail_growth_behind_unused_pointer_carries(self):
        self.assertCarried(self.equivalent(text(), text(inner=INNER_GROWN), "untouched"),
                           "record Inner size 0xA -> 0xC, only behind pointers the function does not name")

    def test_tail_growth_pointer_indexed_skips(self):
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "innerIndex"),
                           "State.inner (a pointer to Inner) is used")

    def test_tail_growth_pointer_arithmetic_skips(self):
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "innerArith"),
                           "State.inner (a pointer to Inner) is used")

    def test_tail_growth_sizeof_skips(self):
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "sizeofInner"), "the body names Inner")

    def test_tail_growth_by_value_local_skips(self):
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "innerByValue"), "the body names Inner")

    def test_tail_growth_held_by_value_skips(self):
        # Holder's text is unchanged but its layout moves with Inner's size
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "holderTail"),
                           "Holder holds Inner by value")

    def test_tail_growth_sizeof_through_alias_skips(self):
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "sizeofAlias"),
                           "the body names InnerAlias (Inner)")

    def test_tail_growth_through_macro_skips(self):
        self.assertSkipped(self.equivalent(text(), text(inner=INNER_GROWN), "innerMacro"),
                           "State.inner (a pointer to Inner) is used")

    def test_tail_growth_with_moved_field_skips(self):
        grown = INNER_GROWN.replace("pad0[8]", "pad0[6]")
        self.assertSkipped(self.equivalent(text(), text(inner=grown), "untouched"), "Inner a offset 0x8 -> 0x6")

    def test_header_record_carve_is_not_local(self):
        # plain carry parses both versions against the current headers; a carve of a header record stays
        # `carry --header-carve`'s (and only for an unchanged fp_local)
        src = '#include "_carry_local_carve_test.h"\n' + FUNCS
        self.assertSkipped(self.equivalent(src, src, "untouched", hdr_old=INNER + STATE, hdr_new=INNER + self.CARVED),
                           "")


if __name__ == "__main__":
    unittest.main()
