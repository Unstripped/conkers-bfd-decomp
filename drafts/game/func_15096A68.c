// func_15096A68 (src/game/game_C3E20.c): stage 6: full=51 text=49 reloc=2 shape=11; D7H first pass. Frame 0x30 and every stack slot match: no entry variable (the CSE'd &cmds[arg0] expression spills to the spill temp at sp+0x18), function-scope pose+flags, one block-scoped actor per case (0x24/0x20); pose computed right after actor (puts the 0x2 index load and cameraPoses load early), case 2 computes actor before timer -= frameSteps (lui cameras fills the case-2 beq slot), case 1 ends with '}' then 'break' (.endb keeps the sb out of the b delay slot so li v0,1 is pulled from the target). Remaining: entry expression a3 vs target v1 and the hoisted &D_800C3600 lda v1 vs target a3 (uopt colours the lda, adjsave 4.5, before entry, adjsave 3.4: target needs entry first), cameraPoses loaded into t5 instead of straight into pose's v0, FP temps around the 0.0f time store; frameSteps vs D_800BE9A0 is a reloc name only (same address). deadsweep sweep 1 round: no improving statement. Next: diagnose entry/lda priority (uopt_trace -l 5, .scratch/D7H/trace_v10.txt).
s32 func_15096A68(s32 arg0) {
    GameC3E20Pose *pose;
    s32 flags;

    switch (((GameC3E20Command *)&cameraMoveCommands)[arg0].state) {
    case 1: {
        GameC3E20Actor *actor;

        actor = (GameC3E20Actor *)(cameras + ((GameC3E20Command *)&cameraMoveCommands)[arg0].actor * 0x9A0);
        pose = &((GameC3E20Pose *)cameraPoses)[((GameC3E20Command *)&cameraMoveCommands)[arg0].pose];
        D_800D2DB8 = actor->value;
        scriptedCameraActive = 1;
        D_800DBFF4[((GameC3E20Command *)&cameraMoveCommands)[arg0].actor] = 3;
        D_800C3600.enabled = 1;
        D_800C3600.state = 0;
        D_800C3600.x = pose->x;
        D_800C3600.y = pose->y;
        D_800C3600.z = pose->z;
        D_800C3600.value20 = pose->value14;
        D_800C3600.value24 = pose->valueC;
        D_800C3600.time = 0.0f;
        D_800C3600.value28 = pose->value10;
        cameraQueueCommand(actor, 5, 0);
        cameraQueueCommand(actor, 7, (s32)&D_800C3600);
        if (!(((GameC3E20Command *)&cameraMoveCommands)[arg0].flags & 1)) {
            actor->child->mode = 0;
            actor->child->flags |= 0x200;
        }
        D_800D2E30[arg0] = ((GameC3E20Command *)&cameraMoveCommands)[arg0].duration;
        ((GameC3E20Command *)&cameraMoveCommands)[arg0].state = 2;
    }
        break;
    case 2: {
        GameC3E20Actor *actor;

        actor = (GameC3E20Actor *)(cameras + ((GameC3E20Command *)&cameraMoveCommands)[arg0].actor * 0x9A0);
        ((GameC3E20Command *)&cameraMoveCommands)[arg0].timer -= frameSteps;
        if (actor->child->active == 0) {
            ((GameC3E20Command *)&cameraMoveCommands)[arg0].timer = 0;
        }
        if (((GameC3E20Command *)&cameraMoveCommands)[arg0].timer <= 0) {
            actor->speed = ((GameC3E20Command *)&cameraMoveCommands)[arg0].finalSpeed;
            flags = ((GameC3E20Command *)&cameraMoveCommands)[arg0].flags;
            if (!(flags & 2)) {
                cameraQueueCommand(actor, 6, 0);
                flags = ((GameC3E20Command *)&cameraMoveCommands)[arg0].flags;
            }
            scriptedCameraActive = 0;
            if (!(flags & 1)) {
                actor->child->flags &= ~0x200;
                actor->child->mode = 0xFF;
            }
            ((GameC3E20Command *)&cameraMoveCommands)[arg0].timer = 0;
            ((GameC3E20Command *)&cameraMoveCommands)[arg0].state = 0;
            actor->value = D_800D2DB8;
            return 0;
        }
        break;
    }
    }
    return 1;
}
