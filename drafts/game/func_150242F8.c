// func_150242F8 (src/game/game_50D80.c): stage 2: full=115 text=115 reloc=0 shape=29; retired-tool candidate only (232 vs 223 lines), not worked this unit (budget went to 150238D8/1517685C/15176DF0/151094FC).
void func_150242F8(s32 mode, s32 owner) {
    u8 *record;
    s32 time;
    s32 track;
    s32 queued;

    if (cutsceneEndHoldState != 2 && D_800C35EA[owner] == 1 && D_800C3C9A != 0) {
        cutsceneTrackedActorsOnly = 0;
        queued = 0;
        for (track = 0; track < cutsceneTrackCount[owner]; track++) {
            if (*(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4) != NULL &&
                cutscenePreviousTime[owner] != cutsceneTime[owner]) {
                record = *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4) + 0x20;
                time = ((Game50D80Record *)*(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4))->value;
                while ((u32)(((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3)) < cutsceneTrackEventCounts[owner][track]) {
                    if (((Game50D80Record *)record)->step == 0 && ((Game50D80Record *)record)->kind == 0) {
                        time = ((Game50D80Record *)record)->value;
                    } else {
                        if (cutsceneTime[owner] >= time && cutscenePreviousTime[owner] < time) {
                            while (1) {
                                if ((u32)(((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3)) >= cutsceneTrackEventCounts[owner][track]) break;
                                if ((mode == 0 && ((Game50D80Record *)record)->kind != 0x11) || (mode == 1 && ((Game50D80Record *)record)->kind == 0x11)) {
                                    func_150241B4((u8 *)cutsceneEventQueue, &queued, (s32)record, track,
                                        ((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3), time, owner);
                                }
                                if (((Game50D80Record *)record)->step != 0 || (((Game50D80Record *)record)->step == 0 && ((Game50D80Record *)record)->kind == 0)) break;
                                record += 8;
                            }
                        }
                        if (cutsceneTime[owner] < time) break;
                        while (((Game50D80Record *)record)->step == 0) {
                            if (((Game50D80Record *)record)->kind == 0) {
                                time = ((Game50D80Record *)record)->value;
                                break;
                            }
                            record += 8;
                            if ((u32)(((s32)(record - *(u8 **)(cutsceneTrackEvents + owner * 0x78 + track * 4)) >> 3)) >= cutsceneTrackEventCounts[owner][track]) break;
                        }
                        time += ((Game50D80Record *)record)->step;
                    }
                    record += 8;
                }
            }
        }
        func_15024130(queued, owner);
        cutsceneTrackedActorsOnly = 1;
        if (mode == 0) cutsceneEventsDispatched[owner] = 1;
    }
}
