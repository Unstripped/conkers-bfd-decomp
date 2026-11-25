## Summary

Describe the function, tooling, or documentation change.

## Verification

`tools/dk make -j4` must exit 0 and print both gate lines:

```text
build/game-integrated/us/conker.game.us.integrated.bin: OK
build/us/original-assets/conker.us.z64: OK
```

Record the tested commit and those two lines. For function work, also report
`tools/dk make progress`. For tooling-only work, name the test command you ran.
Do not attach ROMs, objects, generated assembly or private build logs.

Tested commit:

## Checklist

- [ ] `tools/dk make -j4` prints both gate lines; `tools/dk make progress` reports the counts.
- [ ] This change does not add ROMs, extracted assets, generated assembly, or build output.
- [ ] I did not copy C sources, symbols, comments, or generated material from another decompilation project.
- [ ] Any issue recorded for this work item is claimed by me, or no issue is recorded.
