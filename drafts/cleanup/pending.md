# Cleanup: pending units
- quality carry for names window 72aec5bc (18 data globals; killed before it wrote anything, ~1.5 min/file on Windows): from the repo root run
  `uv run tools/quality.py carry --rev 72aec5bc^ --unit "2026-11-26: names window globals (decomp-lead)" $(git diff --name-only 72aec5bc^ 72aec5bc -- src | xargs grep -lE '^[A-Za-z_][^;=]*\)\s*\{?\s*$')`
  (336 files with functions), then, because include/game_view.h changed,
  `uv run tools/quality.py carry --rev 72aec5bc^ --unit "2026-11-26: names window globals (decomp-lead)" --header-carve`;
  no func renames or data_inc rows, so no asm/inc aliases are needed. Commit `drafts/quality`, then remove this item.
