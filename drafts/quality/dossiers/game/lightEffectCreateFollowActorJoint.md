# lightEffectCreateFollowActorJoint (game, src/game/effects/light.c)
## Sites
game:15160A58:punned-cast:ue13b7 punned-cast: (s32 *)&s.h2 passed a 3-word Header2 member of a Stk locals wrapper as lightEffectCreate's s32 *position (addiu a1,sp,56 at 0x814). Removed.
## Attempts
2026-12-02: cleanup Cleanfunc_15160A58 Cleanfunc_15160A58 anthropic/claude-opus-5-5: Stk wrapper + Header2 replaced by locals effect, descriptor, payload, s32 position[3] in that declaration order (first-declared highest home, Q0007/Q0251) -> fdiff 0
## Untried ideas
(none open) retype the offset parameter Vec3f * (needs every caller file's declaration; not needed for the match)
## Evidence
homes: position sp+0x38..0x40 (sw zero at 0x844-0x84C), payload sp+0x44 (sw t1,68(sp) 0x7E4; sb 72/73(sp) 0x7F4/0x7F8; Vec3f word copy 0x7FC-0x820), descriptor sp+0x5C (sb 92/93, sh 94, sb 96 at 0x7D4-0x7E0), effect spill sp+0x64 (0x898/0x89C).
payload uses: +4 vs actor 0x3B (unique_id) and +5 << 6 joint matrix, +0x14 D_8008B1F8 selector in lightUpdateFollowActorJoint; +0x15 = effect+0x2D handler index in lightFollowActorJointHandleMessage.
