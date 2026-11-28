# Continue-unit run log

One row per unit (keep the last ~10). Debt from `bash autoresearch.sh` at start and end; stream deltas
from `uv run tools/debt.py --from .scratch/autoresearch/quality.json --progress .scratch/autoresearch/progress.json`.

|Date|Start → end debt|decomp|hack|polish|names|Slots (model)|Lesson|
|---|---|---|---|---|---|---|---|
|2026-11-25/26|153423 → 142184 (−11239)|71544 → 63844 (−7700)|7845 → 7155 (−690)|25611 → 25608 (−3)|48423 → 45577 (−2846)|2 (good: opus-5-5 xhigh decomp/types/tooling; fast: sonnet-5-5 high hack/polish/names)|File holds coordinated by lead acks; big global name windows exceed 1h tool limits on Windows/Docker, so split them; carry for 72aec5bc deferred, so polish may read high until it runs.|
|2026-11-26/27|142184 → 137076 (−5108)|63844 → 61960 (−1884)|7155 → 7350 (+195)|25608 → 23443 (−2165)|45577 → 44323 (−1254)|2 (good: opus-5-5 xhigh decomp/carves/names window/knowledge; fast: sonnet-5-5 high carry/names research/polish)|Re-tries of the same near-misses yielded ~0 while one lever batch (lead applies the identified declaration/placement levers, then one agent per file group) matched 3/7, so run it at each file's stop rule; matches kept with residual FAKEs raise hack debt (+195) as decomp falls.|
|2026-11-27|137076 → 124348 (−12728)|61960 → 57960 (−4000)|7350 → 8280 (+930)|23443 → 18032 (−5411)|44323 → 40076 (−4247)|2 (good: opus-5-5 xhigh decomp/knowledge/names windows/tooling; fast: sonnet-5-5 high polish 10 files)|Polish workers chose placeholder names (paramA, option, extra) that only moved the m2c counter: reverted 149; polish names need confirmed roles. Near-miss lever passes after each first pass matched 11/18 vs 5/20 first passes.|
