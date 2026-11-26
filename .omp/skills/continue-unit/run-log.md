# Continue-unit run log

One row per unit (keep the last ~10). Debt from `bash autoresearch.sh` at start and end; stream deltas
from `uv run tools/debt.py --from .scratch/autoresearch/quality.json --progress .scratch/autoresearch/progress.json`.

|Date|Start → end debt|decomp|hack|polish|names|Slots (model)|Lesson|
|---|---|---|---|---|---|---|---|
|2026-11-25/26|153423 → 142184 (−11239)|71544 → 63844 (−7700)|7845 → 7155 (−690)|25611 → 25608 (−3)|48423 → 45577 (−2846)|2 (good: opus-5-5 xhigh decomp/types/tooling; fast: sonnet-5-5 high hack/polish/names)|File holds coordinated by lead acks; big global name windows exceed 1h tool limits on Windows/Docker, so split them; carry for 72aec5bc deferred, so polish may read high until it runs.|
