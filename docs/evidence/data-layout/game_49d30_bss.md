# US game_49D30 `.bss` (`0x800C3510:0x800C3D50`)

[Data and section layout](README.md) · [TU evidence](../boundaries/game/families/game_raw_core_state_groups.md)

`src/game/game_49D30.c` defines the cutscene state that its functions from `func_1501CDC0` (`0x1CDC0`) on use:
78 objects, `0x838` bytes and 8 bytes of end pad. `func_15020EC4` stores the look-at point of camera focus modes 2
(actor) and 3 (placed object) into the camera command record `D_800C3600` at `+0x20` and `+0x24` through ONE
`lui $at` per mode (`0x150212EC` for the stores at `0x150212F0`/`0x15021324`, `0x15021380` for `0x15021390`/
`0x150213C4`); `+0x28` takes its own `lui` (`0x1502132C`, `0x150213CC`). IDO shares a `lui` between two offsets only
inside an object its own TU defines (an extern record gets one `lui` per store), so the TU defines `D_800C3600`, and
with it its whole `.bss`, at file scope in address order above every function and every `extern` of these objects
(an earlier `extern` would move its object to the front, Q1879). `config/game/us-rodata.ld` places it:

```
.game_bss_49d30 0x800C3510 (NOLOAD) : SUBALIGN(16) { *game_49D30.o(.bss) }
ASSERT(SIZEOF(.game_bss_49d30) == 0x840, ...)
```

NOLOAD emits no image byte. The labels other code uses inside these objects (`D_800C3614`, `D_800C3618`,
`D_800C361C`, `D_800C3620`, `D_800C3624`, `D_800C3628` in the record, `D_800C3A64`/`D_800C3A68` in
`cutsceneViewedBits`, the end address `D_800C3D48`) keep resolving through the integrated link's PROVIDE lines.

## Extent

- **Start `0x800C3510`.** The label below is `D_800C1060` (an RSP microcode buffer; no label between it and
  `0x800C3510`). In this file's text, the `.bss` labels `0x800BEAD0:0x800C3510` (`D_800BEAD0`, `D_800BEAD4`
  (`gfxTask`), `gfxTasks`, `D_800BEB98`, `D_800BEB9C`, `D_800BEBA0`, `D_800BEBB0`, `D_800C1060`) are referenced only
  by `func_1501C880` and `levelRomRangesLoad` (`0x1C880:0x1CDC0`; outside it by game_45B80 `func_1501878C`,
  game_138B40 `func_1510B9D0`), which reference nothing in `0x800C3510:0x800C3D50`, and no function from
  `func_1501CDC0` on references a label below `0x800C3510`. Both `0x1CDC0` and `0x800C3510` are 16-aligned. The
  file's two `.bss` groups have disjoint users; this section is the cutscene group, the one `func_15020EC4`'s shared
  `lui` needs. The graphics-task group (which starts at the 16-aligned `0x800BEAD0` behind a 12-byte gap after
  `D_800BEAC3`, and has 8 unreferenced bytes at `0x800BEBA8`) stays extern here.
- **End `0x800C3D50`.** The last object, `cutsceneResourceSlots` (three 0x38-byte slots: `cutsceneResourceSlotsClear`
  clears `0xA8` bytes, `cutsceneResourceSlotsFree` and game_34F20 `cutsceneStateReset` stop at `0x800C3D48`), ends at
  `0x800C3D48`. The next label, `cutsceneEventQueue` (`0x800C3D50`, an `s32` that game_49D30 `func_1501D348` and
  `cutsceneReset` store and game_49D30 `cutsceneFreeTracks` and game_50D80 `func_15024130`/`func_150242F8` use), would follow at
  `0x800C3D48` in this TU; at the next 16-aligned address it starts the next unit's `.bss` (game_50D80, the later
  unit in link order that uses it; its pad runs to game_57FA0's `romPairCacheStamp`, `0x800C3D60`). `0x838` bytes
  of objects plus 8 bytes of pad give `0x840`.
- **No split inside.** Objects only game_49D30 references sit at both ends and in the middle (`D_800C3510` ..
  `cutsceneKeepsPlayerState`, `cutsceneTrackKeyCounts`, `D_800C35D0`, `cutsceneResource` `0x800C3668`, `D_800C3778`,
  `trackSplines` `0x800C3A50`; `cutsceneResourceSlots` is shared only with the earlier-linked game_34F20), so no
  16-aligned address inside can start another unit's `.bss`. The only labels no game_49D30 function references are
  `cutsceneHidesSky`/`cutsceneSkyFill` (`0x800C3681`/`0x800C3682`, in one word with game_49D30's
  `cutsceneSkipsCameraRestore` and `cutscenePauseDisabled`) and the interior labels. Every gap is the alignment of the
  next object (scalars align to their size, 4..7-byte arrays and structs to 4, 8 bytes and more to 8; Q0395, Q0967):
  `0x800C354C`, `0x800C3592`, `0x800C359E`, `0x800C35AB`, `0x800C35C6`, `0x800C35EC`, `0x800C35F9`, `0x800C3639`,
  `0x800C363C`, `0x800C3664`, `0x800C3673`, `0x800C3684`, `0x800C3A59`, `0x800C3C91`.

## Objects

Defined in address order with their symbol-file names. Per-set objects (`set` 0 or 1) are `[2]` arrays: the sizes
prove it (`cutsceneSpawnedActorIndices`, `set * 25 + i`, fills `0x32` bytes up to `D_800C354A`;
`cutsceneSuspendedObjectIds[set][30]` fills `0x3C` up to `D_800C358C`); `D_800C35E8` and
`cutsceneRunsNormalActorUpdate` were declared as scalars indexed through `(&x)[set]`. The slot column runs to the next
object. References: reference split, `%lo`/`.word` sites by unit and function (`49D30` = game_49D30).

| address | slot | object | references |
|---|---|---|---|
| 0x800c3510 | 0x8 | `u8 D_800C3510[2]` | 49D30 `cutsceneSpawnedActorAdd` addiu, `cutsceneSpawnedActorsClear` sb, `cutsceneSpawnedActorsDestroy` addiu |
| 0x800c3518 | 0x32 | `u8 cutsceneSpawnedActorIndices[2 * 25]` | 49D30 `cutsceneSpawnedActorAdd` addiu/sb, `cutsceneSpawnedActorsDestroy` addiu |
| 0x800c354a | 0x6 | `u8 D_800C354A[2]` | 49D30 `cutsceneRestoreSuspendedObjects` addiu, `cutsceneSuspendedObjectAdd` addiu, `cutsceneSuspendedObjectsClear` sb |
| 0x800c3550 | 0x3c | `u8 cutsceneSuspendedObjectIds[2][30]` | 49D30 `cutsceneRestoreSuspendedObjects` addiu, `cutsceneSuspendedObjectAdd` addiu/sb |
| 0x800c358c | 0x8 | `Game49D30Position D_800C358C` | 49D30 `cutsceneRestoreAfterEnd` addiu, `func_15022190` addiu, `func_15022BA4` addiu |
| 0x800c3594 | 0x4 | `f32 D_800C3594` | 49D30 `cutsceneRestoreAfterEnd` swc1, `func_15022190` swc1, `func_15022BA4` lwc1 |
| 0x800c3598 | 0x8 | `s16 D_800C3598[3]` | 49D30 `cutsceneRestoreAfterEnd` addiu, `func_150221E8` addiu |
| 0x800c35a0 | 0x4 | `f32 D_800C35A0` | 49D30 `cutsceneRestoreAfterEnd` lwc1, `func_150221E8` swc1 |
| 0x800c35a4 | 0x4 | `f32 cutsceneHeadingOffset` | 49D30 `cutsceneReset` swc1, `func_1501EC38` lwc1, `func_15022BA4` swc1 |
| 0x800c35a8 | 0x1 | `u8 D_800C35A8` | 49D30 `func_1501D348` sb |
| 0x800c35a9 | 0x1 | `u8 D_800C35A9` | 49D30 `cutsceneSkip` lbu, `func_1501DAAC` sb |
| 0x800c35aa | 0x6 | `u8 cutsceneKeepsPlayerState` | 49D30 `func_1501DAAC` sb, `func_150235DC` lbu |
| 0x800c35b0 | 0x8 | `s32 cutsceneTime[2]` | 49D30 `cutsceneAdvanceTime` addiu, `cutsceneEnd` sw, `cutsceneEndIfFinished` addiu, `cutsceneJumpToEnd` sw, `cutsceneReset` sw, `cutsceneSkipRequested` lw, `cutsceneUpdateSkip` lw, `func_1501D348` sw, `func_1501DAAC` sw, `func_1501EC38` lw, `func_15020EC4` lw; 1A20A0 `func_15175958`; 50D80 `func_150238D8`, `func_15023DE0`, `func_150242F8`, `func_15029BB8` |
| 0x800c35b8 | 0x8 | `s32 cutscenePreviousTime[2]` | 49D30 `cutsceneAdvanceTime` addiu, `cutsceneEnd` sw, `cutsceneReset` sw; 50D80 `func_150242F8` |
| 0x800c35c0 | 0x2 | `u8 cutsceneEventsDispatched[2]` | 49D30 `cutsceneAdvanceTime` lbu, `cutsceneReset` sb; 50D80 `func_150242F8` |
| 0x800c35c2 | 0x1 | `u8 followUpCutscene` | 49D30 `cutsceneEnd` lbu, `cutsceneReset` sb, `cutsceneRestoreAfterEnd` lbu; 50D80 `func_1502460C`; C98F0 `func_1509C440` |
| 0x800c35c3 | 0x1 | `u8 followUpCutsceneLevel` | 49D30 `cutsceneEnd` lbu; 50D80 `func_1502460C`; C98F0 `func_1509C440` |
| 0x800c35c4 | 0x1 | `u8 pendingCutscene` | 49D30 `cutsceneSkip` addiu, `func_1501D348` addiu; 34F20 `cutsceneRequestClear`, `pendingCutsceneStart`; C8950 `saveGameOnLevelChange`; C98F0 `func_1509C7C8` |
| 0x800c35c5 | 0x3 | `u8 pendingCutsceneFromIdle` | 49D30 `func_1501D348` sb; 34F20 `pendingCutsceneStart` |
| 0x800c35c8 | 0x8 | `u16 *cutsceneTrackKeyCounts[2]` | 49D30 `cutsceneActorHasTrack` lw, `cutsceneApplyTrackToActor` addiu, `cutsceneComputeDuration` lw, `cutsceneFreeTracks` addiu, `cutsceneObjectHasTrack` lw, `cutsceneSpawnTrackActor` lw, `cutsceneSuspendTrackObject` lw, `cutsceneTrackBuildKeySamples` lw, `cutsceneTrackBuildLengths` addiu, `cutsceneTrackHeading` addiu, `cutsceneTrackPosition` lw, `cutsceneTrackSampleAtTime` addiu, `func_1501D348` addiu, `func_1501EC38` addiu, `func_15020EC4` lw, `func_15021DB8` lw, `func_15022024` lw, `func_150222E0` lw, `func_15022528` addiu, `func_15022BA4` addiu |
| 0x800c35d0 | 0x8 | `u16 *D_800C35D0[2]` | 49D30 `cutsceneComputeDuration` addiu, `cutsceneFreeTracks` addiu, `func_1501D348` addiu, `func_1501EC38` addiu, `func_15020EC4` addiu, `func_15022528` addiu, `func_15022BA4` addiu |
| 0x800c35d8 | 0x8 | `u16 *cutsceneTrackEventCounts[2]` | 49D30 `cutsceneComputeDuration` lw, `cutsceneCountEvents` lw, `cutsceneFreeTracks` addiu, `func_1501D348` addiu, `func_15022BA4` addiu; 50D80 `func_15023BB0`, `func_15023DE0`, `func_150242F8` |
| 0x800c35e0 | 0x8 | `s32 D_800C35E0[2]` | 49D30 `cutsceneFreeTracks` addiu, `func_1501D348` addiu; 50D80 `func_1502460C`, `func_150265CC` |
| 0x800c35e8 | 0x2 | `u8 D_800C35E8[2]` | 49D30 `cutsceneEnd` addiu, `cutsceneSkipRequested` lbu, `func_1501D348` sb; 14 functions in 10 other units |
| 0x800c35ea | 0x6 | `u8 D_800C35EA[2]` | 49D30 `cutsceneAdvanceTime` lbu, `cutsceneApplyTrackToActor` lbu, `cutsceneEnd` addiu, `cutsceneEndIfFinished` addiu, `cutsceneReset` sb, `cutsceneUpdateSkip` lbu, `func_1501D348` addiu, `func_1501EC38` lbu, `func_15020EC4` lbu, `func_15021DB8` lbu, `func_15022024` lbu, `func_15022848` lbu; 94 functions in 63 other units |
| 0x800c35f0 | 0x8 | `Game49D30Selection *cutsceneTrackTargets[2]` | 49D30 `cutsceneActorHasTrack` addiu, `cutsceneApplyTrackToActor` lw, `cutsceneObjectHasTrack` addiu, `cutsceneSpawnTrackActor` addiu, `cutsceneSuspendTrackObject` lw, `func_1501D348` sw, `func_1501E73C` addiu, `func_1501EC38` addiu, `func_15020EC4` addiu, `func_15021DB8` addiu, `func_15022024` addiu, `func_150222E0` lw, `func_15022528` addiu, `func_15022BA4` addiu, `func_15023264` lw; 50D20 `func_15023870`; 50D80 `func_1502460C`, `func_1502A8A0` |
| 0x800c35f8 | 0x8 | `u8 cutsceneCameraTrack` | 49D30 `cutsceneReset` sb, `func_15020EC4` lbu/sb; 50D80 `func_1502460C` |
| 0x800c3600 | 0x38 | `Game49D30CameraCommand D_800C3600` | 49D30 `cutsceneRestoreAfterEnd` addiu, `func_15020EC4` addiu; camera_camera `func_15125A6C`; 32740 `func_15005818`; C3E20 `cameraCommandHandler`, `func_15096A68` <br> `D_800C3614` (+0x14): camera_camera `func_15125A6C` <br> `D_800C3618` (+0x18): camera_camera `func_15125A6C` <br> `D_800C361C` (+0x1c): camera_camera `func_15125A6C` <br> `D_800C3620` (+0x20): 49D30 `func_15020EC4` swc1 <br> `D_800C3624` (+0x24): 49D30 `func_15020EC4` swc1; camera_camera `func_15125A6C` <br> `D_800C3628` (+0x28): 49D30 `func_15020EC4` swc1 |
| 0x800c3638 | 0x2 | `u8 cutsceneTrackedActorsOnly` | 49D30 `cutsceneApplyTrackToActor` sb, `cutsceneEnd` sb, `cutsceneReset` sb, `func_1501D348` sb, `func_1501EC38` sb, `func_15020EC4` sb, `func_15022848` sb; 12 functions in 7 other units |
| 0x800c363a | 0x6 | `u8 cutsceneTrackCount[2]` | 49D30 `cutsceneActorHasTrack` lbu, `cutsceneApplyTrackToActor` lbu, `cutsceneComputeDuration` lbu, `cutsceneCountEvents` lbu, `cutsceneObjectHasTrack` lbu, `cutsceneReset` sb, `cutsceneSuspendTrackObjects` addiu, `func_1501CDC0` addiu, `func_1501D348` addiu, `func_1501DAAC` addiu, `func_1501E73C` addiu, `func_1501EC38` addiu, `func_15020EC4` addiu, `func_15021DB8` lbu, `func_15022024` lbu, `func_15022528` addiu, `func_15022848` addiu, `func_15022BA4` addiu, `func_15023264` addiu; 50D80 `func_150242F8`, `func_1502460C` |
| 0x800c3640 | 0x8 | `s32 cutsceneDuration[2]` | 49D30 `cutsceneAdvanceTime` lw, `cutsceneComputeDuration` addiu, `cutsceneEndIfFinished` addiu, `cutsceneJumpToEnd` lw, `cutsceneSkipRequested` lw, `cutsceneUpdateSkip` lw; 50D80 `func_150238D8`, `func_15023BB0`, `func_15023DE0` |
| 0x800c3648 | 0x4 | `f32 cutsceneFovOffset` | 49D30 `cutsceneEnd` swc1, `cutsceneReset` swc1; 138520 `viewSetFov`; 156160 `func_15128CB0` |
| 0x800c364c | 0x4 | `f32 cutsceneNearClip` | 49D30 `cutsceneEnd` swc1, `cutsceneReset` swc1; 138520 `viewSetFov`; 50D80 `func_1502460C` |
| 0x800c3650 | 0x4 | `f32 cutsceneFarClip` | 49D30 `cutsceneEnd` swc1, `cutsceneReset` swc1; 138520 `viewSetFov`; 50D80 `func_1502460C` |
| 0x800c3654 | 0x2 | `u8 cutsceneRunsNormalActorUpdate[2]` | 49D30 `cutsceneReset` sb, `func_1502378C` lbu; 50D80 `func_1502460C`; 7FA40 `func_15052590`; 83300 `actorStartAnimation`; A9260 `func_1507C22C` |
| 0x800c3656 | 0x2 | `u8 cutsceneUntrackedActorsVisible[2]` | 49D30 `cutsceneReset` sb; 50D80 `func_1502460C`; 58F80 `func_1502C1A4`, `func_1502C974`, `func_1502E4C4` |
| 0x800c3658 | 0x2 | `u8 cutsceneUntrackedObjectsActive[2]` | 49D30 `cutsceneReset` sb; 13F9D0 `func_15112A80`, `placedObjectsUpdateEffects`; 50D80 `func_1502460C` |
| 0x800c365a | 0x2 | `u8 cutsceneKeepsSpawnedActors[2]` | 49D30 `cutsceneReset` sb, `cutsceneRestoreAfterEnd` lbu; 50D80 `func_1502460C` |
| 0x800c365c | 0x2 | `u8 D_800C365C[2]` | 49D30 `cutsceneReset` sb; camera_camera `func_15125A6C`; 50D80 `func_1502460C`; C3E20 `cameraCommandHandler` |
| 0x800c365e | 0x2 | `u8 cutsceneActorEventsRun[2]` | 49D30 `cutsceneReset` sb; 50D80 `func_1502460C`; 981E0 `actorRunEventTimeline`; A9260 `func_1507BDB0` |
| 0x800c3660 | 0x2 | `u8 D_800C3660[2]` | 49D30 `cutsceneReset` sb; 50D80 `func_1502460C`; 58F80 `func_1502E4C4` |
| 0x800c3662 | 0x1 | `u8 cutsceneHidesLevel` | 49D30 `cutsceneEnd` sb, `cutsceneReset` sb; 138B40 `func_1510B9D0`; 50D80 `func_1502460C` |
| 0x800c3663 | 0x5 | `s8 cutsceneStartOverrideSet` | 49D30 `cutsceneRestoreAfterEnd` sb, `cutsceneSkip` sb, `func_15022190` sb, `func_15022BA4` lbu; 34F20 `cutsceneStateReset` |
| 0x800c3668 | 0x8 | `s32 cutsceneResource[2]` | 49D30 `cutsceneFreeTracks` addiu, `cutsceneLoadResource` sw, `func_1501D348` lw |
| 0x800c3670 | 0x1 | `u8 cutsceneViewedOverride` | 49D30 `cutsceneEnd` sb, `cutsceneIsViewed` lbu, `cutsceneMarkViewed` lbu, `cutsceneReset` sb; 34F20 `cutsceneStateReset`; A9D90 `func_1507DFE4` |
| 0x800c3671 | 0x1 | `s8 D_800C3671` | 49D30 `cutsceneEnd` sb, `cutsceneRestoreAfterEnd` lbu, `func_15020EC4` lbu; 9 functions in 6 other units |
| 0x800c3672 | 0x2 | `s8 cutsceneWasSkipped` | 49D30 `cutsceneReset` sb, `cutsceneSkip` sb; 156160 `func_15128CB0`; C98F0 `func_1509C7C8` |
| 0x800c3674 | 0x4 | `f32 D_800C3674` | 49D30 `cutsceneReset` swc1, `cutsceneRestoreAfterEnd` lwc1; 50D80 `func_1502460C` |
| 0x800c3678 | 0x4 | `f32 D_800C3678` | 49D30 `cutsceneReset` swc1, `cutsceneRestoreAfterEnd` lwc1; 156160 `func_15128CB0`; 50D80 `func_1502460C` |
| 0x800c367c | 0x4 | `s32 D_800C367C` | 49D30 `cutsceneReset` sw, `cutsceneRestoreAfterEnd` lw; 156160 `func_15128CB0`; 50D80 `func_1502460C` |
| 0x800c3680 | 0x1 | `u8 cutsceneSkipsCameraRestore` | 49D30 `cutsceneReset` sb, `cutsceneRestoreAfterEnd` addiu; 50D80 `func_1502460C` |
| 0x800c3681 | 0x1 | `u8 cutsceneHidesSky` | 13D350 `viewDrawSky`; 50D80 `func_1502460C`; 34F20 `cutsceneStateReset` |
| 0x800c3682 | 0x1 | `u8 cutsceneSkyFill` | 13D350 `viewDrawSky`; 50D80 `func_1502460C`; 34F20 `cutsceneStateReset` |
| 0x800c3683 | 0x5 | `s8 cutscenePauseDisabled` | 49D30 `cutsceneEnd` sb; 20AE20 `func_151DDC20`; 50D80 `func_1502460C`; 34F20 `cutsceneStateReset` |
| 0x800c3688 | 0xf0 | `void *cutsceneTrackEvents[2][30]` | 49D30 `cutsceneComputeDuration` addiu, `func_1501D348` addiu, `func_1501DAAC` addiu, `func_15021DB8` lw, `func_15022BA4` addiu, `func_15023264` addiu; 50D80 `func_15023BB0`, `func_15023DE0`, `func_150242F8` |
| 0x800c3778 | 0xf0 | `Func1501CE54Pair *D_800C3778[2][30]` | 49D30 `cutsceneComputeDuration` addiu, `func_1501D348` addiu, `func_1501EC38` addiu, `func_15022BA4` addiu/lw |
| 0x800c3868 | 0xf0 | `Game1FFE8Key *cutsceneTrackKeys[2][30]` | 49D30 `cutsceneTrackBuildKeySamples` lw, `cutsceneTrackBuildLengths` addiu, `cutsceneTrackHeading` lw, `cutsceneTrackPosition` lw, `cutsceneTrackSampleAtTime` lw, `func_1501D348` addiu, `func_1501EC38` addiu, `func_15022BA4` addiu/lw; 50D80 `func_150265CC` |
| 0x800c3958 | 0x8 | `u8 *D_800C3958[2]` | 49D30 `cutsceneApplyTrackToActor` addiu, `cutsceneFreeTracks` addiu, `func_1501D348` sw, `func_1501EC38` addiu, `func_15020EC4` addiu/lw, `func_15021DB8` addiu, `func_15022024` addiu; 135D00 `func_15108BC0`; light `lightUpdateCutsceneTrack`; effects_sight `sightZoomLevel`; 50D80 `func_150238D8`, `func_1502460C`, `func_150265CC`, `func_1502A8A0` |
| 0x800c3960 | 0xf0 | `u8 *D_800C3960[2][30]` | 49D30 `cutsceneFreeTracks` addiu, `func_1501CDC0` addiu, `func_1501D348` addiu, `func_1501EC38` addiu, `func_15021DB8` lw; 50D80 `func_150265CC` |
| 0x800c3a50 | 0x8 | `Game49D30Spline *trackSplines[2]` | 49D30 `cutsceneFreeTracks` addiu, `cutsceneTrackBuildKeySamples` addiu, `cutsceneTrackBuildLengths` addiu, `cutsceneTrackHeading` lw, `cutsceneTrackPosition` addiu, `cutsceneTrackSampleAtTime` addiu/lw, `func_1501D348` addiu |
| 0x800c3a58 | 0x8 | `u8 postCutsceneFrames` | 49D30 `cutsceneAdvanceTime` addiu, `cutsceneReset` sb, `cutsceneRestoreAfterEnd` sb; 90840 `func_15065A5C` |
| 0x800c3a60 | 0x228 | `u64 cutsceneViewedBits[69]` | 49D30 `cutsceneIsViewed` lw, `cutsceneMarkViewed` addiu; 33990 `gameDataClear`, `saveGameLoad`, `saveGameWrite` <br> `D_800C3A64` (+0x4): 49D30 `cutsceneIsViewed` lw; 33990 `gameDataClear` <br> `D_800C3A68` (+0x8): 33990 `gameDataClear` |
| 0x800c3c88 | 0x1 | `u8 cutsceneSkipState` | 49D30 `cutsceneApplyTrackToActor` lbu, `cutsceneUpdateSkip` addiu/sb; 50D80 `func_150238D8`, `func_1502A8A0`; 33990 `gameDataClear`; 34F20 `cutsceneRequestClear` |
| 0x800c3c89 | 0x1 | `u8 cutsceneSkipTimer` | 49D30 `cutsceneUpdateSkip` addiu; 50D80 `func_150238D8` |
| 0x800c3c8a | 0x1 | `s8 cutsceneLastFadeToBlack` | 49D30 `cutsceneReset` sb, `cutsceneSkip` lb; 50D80 `func_15029BB8` |
| 0x800c3c8b | 0x1 | `u8 D_800C3C8B` | 49D30 `cutsceneEnd` lbu, `cutsceneReset` sb; 50D80 `func_1502460C` |
| 0x800c3c8c | 0x1 | `u8 cutsceneEndHoldState` | 49D30 `cutsceneEndIfFinished` addiu, `cutsceneReset` sb; 20AE20 `func_151E43DC`; 50D80 `func_150242F8`, `func_1502460C` |
| 0x800c3c8d | 0x1 | `u8 D_800C3C8D` | 49D30 `cutsceneReset` sb, `cutsceneSkip` lbu; 50D80 `func_1502460C` |
| 0x800c3c8e | 0x2 | `u16 cutsceneStartTime` | 49D30 `cutsceneAdvanceTime` lhu, `cutsceneEnd` lhu, `cutsceneReset` sh, `func_1501DAAC` lhu/sh; 50D80 `func_15029BB8` |
| 0x800c3c90 | 0x4 | `u8 cutsceneStartMode` | 49D30 `cutsceneEnd` lbu, `func_1501D348` sb; 34F20 `pendingCutsceneStart` |
| 0x800c3c94 | 0x4 | `s32 D_800C3C94` | 49D30 `cutsceneEnd` lw, `func_1501D348` sw; 34F20 `pendingCutsceneStart` |
| 0x800c3c98 | 0x1 | `u8 D_800C3C98` | 49D30 `func_1501D348` sb; C98F0 `func_1509C7C8` |
| 0x800c3c99 | 0x1 | `u8 cutsceneHasFollowUp` | 49D30 `cutsceneSkip` addiu, `cutsceneSkipRequested` lbu, `func_1501DAAC` sb; C98F0 `func_1509C440` |
| 0x800c3c9a | 0x2 | `u16 D_800C3C9A` | 49D30 `func_1501D348` addiu; 50D80 `func_150241B4`, `func_150242F8` |
| 0x800c3c9c | 0x1 | `u8 cutsceneSkipBlocked` | 49D30 `cutsceneSkipRequested` lbu, `func_1501DAAC` sb; C98F0 `func_1509C440` |
| 0x800c3c9d | 0x1 | `u8 D_800C3C9D` | 49D30 `cutsceneReset` sb; 50D80 `func_1502460C`; 68C70 `func_1503B9BC` |
| 0x800c3c9e | 0x2 | `s16 D_800C3C9E` | 49D30 `cutsceneReset` sh; 215960 `func_151EB06C`; 50D80 `func_1502460C` |
| 0x800c3ca0 | 0xa8 | `Game49D30Record cutsceneResourceSlots[3]` | 49D30 `cutsceneResourceSlotAcquire` addiu, `cutsceneResourceSlotsClear` addiu, `cutsceneResourceSlotsFree` addiu; 34F20 `cutsceneStateReset` |

`D_800C3600` is the camera command record queued with `cameraQueueCommand` commands 7 (`func_15020EC4`,
`cutsceneRestoreAfterEnd`, camera_camera `func_15125A6C`, game_C3E20), 8 and 0xA (`cutsceneRestoreAfterEnd`, game_32740
`func_15005818`): `+0x00` 1 when `+0x20..+0x28` hold angles, 0 for a look-at point; `+0x04` the cutscene set; `+0x08`
the track's FOV offset; `+0x0C`/`+0x10` the parameters of commands 8 and 0xA; `+0x14` the position; `+0x20..+0x34`
the angles or look-at point followed by the roll and zoom parameters (`func_15020EC4`: 3 angles and 2 parameters, or a
point and 3 parameters). camera_camera's `CameraFixedViewState`, game_32740's `Game5818FixedView` and game_C3E20's
`GameC3E20Packet` describe its first `0x2C` bytes at the same offsets.

## Check

`mips-linux-gnu-nm -n` of the compiled object lists the 78 objects at `.bss` offsets `0x0..0x7F0`, each at its
symbol-file address minus `0x800C3510`; `objdump -h` gives a `0x840`-byte `.bss` with 16-byte alignment. With the
definitions (and `func_15020EC4` still `GLOBAL_ASM`), the object's `.text` disassembly and relocations are identical
to the build's: no matched function changes.

Other units' `extern`s disagree with these definitions only in type, which the link does not see: scalars for the
`[2]` arrays (`D_800C35EA` in about fifty units, `D_800C35E8`, `D_800C3958` (`void *`, `s32`),
`cutsceneRunsNormalActorUpdate`, `cutsceneUntrackedActorsVisible`, `cutsceneUntrackedObjectsActive`,
`cutsceneActorEventsRun`, `D_800C365C`, `D_800C3660`), element types (game_50D80 `u8 cutsceneTrackEvents[]`,
`cutsceneTrackTargets` as `void *`/`Game50D80DispatchEntry *`) and signedness (`s8` for `followUpCutscene`,
`followUpCutsceneLevel`, `cutsceneViewedOverride`, `cutsceneHidesSky`, `cutsceneSkyFill`, `cutsceneSkipState`,
`cutsceneHasFollowUp`, `cutsceneSkipBlocked`, `D_800C365C`; `u8` for `D_800C3671`, `cutsceneWasSkipped`).
Continue unit 2026-12-05 (D10U carve; supersedes the W10P/D10P sub-object window `0x800C3620`).
