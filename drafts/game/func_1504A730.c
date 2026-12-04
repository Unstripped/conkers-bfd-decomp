// func_1504A730 (src/game/game_77BE0.c): stage 6 -> matched in D9AF copy: full=0 text=0 reloc=0 shape=0 with 1 FAKE steer (j = 0 before loop 1 + D_800CC2BA = j: keeps the &D_800CC27C split piece uncoloured); natural parts: delta in a { } scope (as1 boundary before the clamp lbu), no player/handler/hook/playerData/camera locals (frame 0x70). Without the FAKE: full=12 (&D_800CC27C in v0)
/* declarations from src/game/game_77BE0.c used by func_1504A730 (moved above it in the D9AF copy) */
void func_100226F0(void *, s32);
extern s8 playerActorCount;
extern void **playerPadTable;
extern s8 currentActorIndex;
extern struct127 actors[];
extern void *currentControllerPad;
extern struct127 *currentActor;
extern s32 D_800CC2BC;
extern s32 currentLevel;
extern u8 D_800CC2B8;
extern s32 frameTicks;
extern f32 frameDelta;
extern f32 frameDeltaInverse;
extern u16 D_800CC2BA;
extern u8 D_800CC27C;
extern f32 actorFrameDelta;
extern s32 placedObjects;
extern u8 D_800BE9EC;
extern s32 D_800D1548;
extern s32 D_800CC250;
extern u8 D_800BE9A0;
extern u8 multiplayerActive;
extern u8 D_800D35DC;
extern s32 D_800CC280;
extern f32 D_800991A8;
extern f32 D_800991AC;
extern f32 D_800991B0;
extern u16 D_8008FDBC;
extern s16 actorFrameDeltaPercent;
extern void *levelSettings;
extern void (*D_80086004[])(struct127 *);
extern void (*actorKindUpdateHandlers[])();
extern void (*D_8008600C[])(struct127 *);
extern u8 D_800D18A8;
extern u32 *placedObjectActorMasks;
extern u16 actorPlacedObjectIndexPlusOne[];
void func_1508295C(s32, s32, s32);
void actorDestroy(u8 *, s32);
void func_1507D4F8(s32);
s32 func_1504C8BC(struct127 *);
void func_150A11C4(void *);
void func_150A278C(void *);
void func_1507E73C(s32 *);
void func_1504AF10(struct127 *actor, s32 destroying, s32 detach);
void func_15085710(s16, s16, s32);
void func_15061B4C(void);
void dialogueEndIfFinished(void);
typedef struct D9AFPlacedObject {
    u8 pad0[0x4F];
    u8 flags;
    u8 pad50[0x50];
} D9AFPlacedObject;

void func_1504A730(void) {
    s32 i;
    struct127 *actor;
    s32 status;
    u8 idlePad[6];
    f32 maxDelta;
    s32 j;

    D_800BE9EC = 0;
    D_800D1548++;
    D_800CC250 += D_800BE9A0;
    currentActorIndex = 0;
    D_800CC2BC = 0;
    func_1508295C(currentLevel, 0, 0);
    D_800CC2B8 ^= 1;
    j = 0; // FAKE: j (0) live across this loop, stored to D_800CC2BA below, keeps the &D_800CC27C split piece uncoloured (lui t8/lui at, not v0) at the clamp
    for (i = 0; i < 25; i++) {
        actor = &actors[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        actor->supportActorSlot = 0;
        actor->unk300 = 0;
        actor->moveFlags &= ~0x11A000;
        currentActorIndex = i;
        if (actor->y_position <= (f32)*(s16 *)&actor->unk38) {
            if (actor->playerIndex == 0xFF) {
                actorDestroy((u8 *)actor, 0);
                continue;
            }
            if (multiplayerActive == 0) {
                func_1507D4F8(i);
                continue;
            }
        }
        if (actor->unk2FA == 0) {
            continue;
        }
        currentActor = actor;
        (*(u16 *)&actor->unk12)++;
        D_800D35DC = i + 1;
        D_800CC2BA = j; // FAKE: see j = 0 above (a literal 0 lets uopt colour &D_800CC27C into v0)
        status = 0;
        if (multiplayerActive != 0) {
            status = func_1504C8BC(actor);
            if (status == 0) {
                continue;
            }
        }
        maxDelta = 2.0f;
        if (i < playerActorCount) {
            *(s8 *)&actor->playerData->unk195 -= frameTicks;
            if (*(s8 *)&actor->playerData->unk195 < 0) {
                actor->playerData->unk195 = 0;
            }
            actor->playerData->unk57 = 0;
            if (i < 4) {
                currentControllerPad = playerPadTable[i];
            } else {
                func_100226F0(idlePad, 6);
                currentControllerPad = idlePad;
            }
        }
        if (actor->camera != NULL) {
            if (D_800991A8 == actor->camera->unk384) {
                D_800CC280 = actor->camera->headingDegrees * D_800991AC;
            } else {
                D_800CC280 = actor->camera->unk384 * D_800991B0;
            }
        } else {
            D_800CC280 = 0;
        }
        if (actor->playerIndex != 0xFF) {
            func_150A11C4(actor);
        } else if (actor->unkF8 & 0x400000) {
            func_150A278C(actor);
        }
        actor->old_x_position = actor->x_position;
        actor->old_y_position = actor->y_position;
        actor->old_z_position = actor->z_position;
        D_800CC27C = ((u32)actor->unk184 >> 28) & 7;
        {
            f32 delta = frameDelta;

            if (multiplayerActive != 0 && (D_8008FDBC & 0x100)) {
                maxDelta = 5.0f;
            }
            if (maxDelta < delta) {
                delta = maxDelta;
            }
            actorFrameDelta = actor->unk48 * delta;
            actorFrameDeltaPercent = actorFrameDelta * 100.0f;
        }
        if (D_800CC27C >= 6) {
            D_800CC27C = 0;
        }
        if (((u8 *)levelSettings)[0x49] != 0) {
            D_80086004[((u8 *)levelSettings)[0x49]](actor);
        }
        if (!(actor->unk25C & 0x200)) {
            if (actorKindUpdateHandlers[actor->interaction_state] != NULL) {
                actorKindUpdateHandlers[actor->interaction_state](actor);
            }
        }
        if (actor->interaction_state != 0) {
            func_1507E73C((s32 *)actor);
            func_1504AF10(actor, 0, 0);
            if (i < playerActorCount && D_800D18A8 == 0) {
                func_15085710(actor->playerIndex, 5, actor->health);
            }
        }
        actor->unk2FF = 1;
        if (status == 2) {
            frameTicks = D_800CC2BA;
            frameDelta = (f32)frameTicks * 0.5f;
            if (frameDelta != 0.0f) {
                frameDeltaInverse = 1.0f / frameDelta;
            } else {
                frameDeltaInverse = 0.0f;
            }
        }
        if (actor->old_x_position != actor->x_position || actor->old_y_position != actor->y_position ||
            actor->old_z_position != actor->z_position) {
            actor->unk300 = 1;
        }
        if (((u8 *)levelSettings)[0x4A] != 0) {
            D_8008600C[((u8 *)levelSettings)[0x4A]](actor);
        }
    }
    for (j = 0; j < playerActorCount; j++) {
        if (actors[j].interaction_state == 0) {
            continue;
        }
        if (actors[j].playerData == NULL) {
            continue;
        }
        if (actors[j].unk137 != 0) {
            if (actorPlacedObjectIndexPlusOne[j] != 0) {
                ((D9AFPlacedObject *)placedObjects)[actorPlacedObjectIndexPlusOne[j] - 1].flags |= 0x84;
                placedObjectActorMasks[actorPlacedObjectIndexPlusOne[j] - 1] |= 1 << j;
            }
            actors[j].playerData->pad56 = 5;
        } else if (actors[j].playerData->pad56 != 0) {
            actors[j].playerData->pad56--;
        }
    }
    func_15061B4C();
    dialogueEndIfFinished();
    currentActor = actors;
    currentActorIndex = 0;
    D_800D35DC = 0;
}
