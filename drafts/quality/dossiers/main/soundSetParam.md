# soundSetParam (main, src/main/init_EB00.c)
## Sites
main:8000F85C:punned-cast:ue29df (removed 2026-12-05): value = *(s32 *)&pitch, f32 bits passed as the s32 event data word.
## Attempts
2026-11-27/12-03 PolishmainEB00(b): review only.
2026-12-05 continue unit CleanEB00 claude-opus: block-scoped union { f32 value; s32 bits; } pitch (soundUpdateRecords' spelling) -> fdiff 0.
## Untried ideas
none.
## Evidence
0xDBC-0xDCC: swc1 $f0,28(sp); lw t9,28(sp); sw t9,40(sp) (pitch home 28, value home 40). Callee func_80017714 = libultrare sndp_post_event(struct sndstate *, s16 type, s32 data) (n_sndplayer.c, +0x2174 from 0x800155A0); _n_handleEvent reads AL_SNDP_PITCH_EVT data as ConkerSoundEvent.pitch.pitch (f32). Callers pass ints (8 volume, 4 pan, 0x100 fxmix, 0x10 cents) and f32 bits (0x11 from soundUpdateRecords).
