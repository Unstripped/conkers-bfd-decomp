#ifndef CONKER_GAME_FUNCTIONS_H
#define CONKER_GAME_FUNCTIONS_H

#include "types.h"
#include "game_command.h"
#include "game_vec.h"
#include "game_collision.h"
#include "game_actor.h"
#include "game_light.h"

struct Game15D730CopyBlock;
struct Game13AAE0ValueList;
struct CameraCameraTarget;
struct CameraCameraTargetState;
struct Game1D9F10Record;
struct EffectsSightActor;
struct CharacterFlamethrowerControl;
struct CharacterFlamethrowerDispatch;
struct CharacterFlamethrowerPanel;
struct Game142560Rotation;
struct Game18A8F0ValueNode;
struct Game18A8F0ListNode;
struct Game1BD8B0Inner;
struct Game1BD8B0Object;
struct Game1E2180Actor;
struct HoltenRopeEffect;
struct Game1865D0State;
struct Game1890A0State;
struct Game1944C0State;
struct Game196DB0Effect;
struct Game19A8B0Motion;
struct Game1A0100Actor;
struct Game11D830Inner;
struct Game11D830Object;
struct Game133190Color;
struct Game133190Object;
struct Game14F130Camera;
struct Game159940Object;
struct Game15F680TransformState;
struct Game182C30Effect;
struct Game1238B0Object;
struct Game3C230Actor;
struct Game64120InitState;
struct Game71240TransformSource;
struct Game83300Actor;
struct Game90840Actor;
struct Game1D2480Effect;
struct Game1944C0EffectB8;
struct Game1BA670State;
struct Game6C960Actor;
struct Game7FA40Owner;
struct GameAB760State;
struct LightEffectActor;

/* Reviewed shared interfaces from matched US definitions.
 * Include this header in both definitions and callers; do not redeclare locally.
 * See docs/decompilation-workflow.md, Shared function declarations.
 */
/* Main sound-record constructor, GAME execution alias of matched
 * soundRecordCreate (src/main/init_EB00.c). */
u16 func_1000FA64(u16 sound, s16 x, s16 y, s16 z, s32 volume, u16 farDistance,
                  s16 nearDistance, void *callback, s32 owner, s32 key, s32 flags,
                  s32 cents);
s32 pathProgressAllocExtra(u8 *);
GameCommand *func_150D8590(GameCommand *, s32);
void yawRadiusToXZOffset(s16, f32, f32 *, f32 *);
void func_151AB930(void *);
void func_151C1FB8(void *);
void func_151D0024(void *);
void effectNodeDestroy(void *);
void *func_15169968(void *);
void *effectTimedCreate(s16, s8, s8, s8, u8, u8, s32, u8, s32);
void *effectTimedCreateNoDraw(s16, s8, s8, u8, u8, s32, u8, s32);
void func_151494E0(void *, u8);
void func_15131D4C(void *, u8);
void *func_1515548C(void *, u8, s32, s32, s32, u8, s32);
void *func_1513C73C(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void *func_15167A68(s32, s32, s32, s32, u8, u8);
f32 byteAngleSin(u8);
f32 func_15048A40(u8);
f32 func_150489B0(u8);
void *placedObjectFindById(u8);
void effectNodeDestroyFree(void *);
void effectNodeDestroyDefault(void *);
void effectNodeFree(void *);
void effectNodeDestroyWithViewBuffers(void *);
void func_151478F4(void *);
void func_15147928(void *);
void effectNodeFreeWithViewBuffers(void *);
void effectGeneratedQuadDestroyDefault(void *);
void effectGeneratedQuadDestroyFreeDefault(void *);
void func_151411A4(void *);
void func_151411C4(void *);
void func_151346EC(void *);
void func_1513470C(void *);
void func_151352EC(void *);
void func_1513530C(void *);
void lightTypeDestroyDefault(void *);
void lightTypeDestroyFreeDefault(void *);
void func_1513173C(void *);
void func_1513175C(void *);
s32 cameraPushState(void *, s32, s32, s32, s32);
s32 cameraPopState(void *, s32);
f32 vec3Length(void *);
void *bloodDripCreate(void *, s32, u8, s32);
void matrixGetTranslation(void *, s32, f32 *);
void vec3Delta(void *, void *, void *);
f32 func_15048FC8(f32 *);
void *effectAttachmentSharedCreate(void);
void lightSetDisabledById(s32, u8);
void func_151D3F14(void *, u8, s32);
void *func_15167D84(void *, s32, s32, s8, u8, s32);
void lightBroadcastMessage(u8, u8, s32);
void func_151D5404(void *, f32, f32, f32, s16, s16, s32, s32);
void func_151D3FF4(f32 *, u8, s32);
void func_151DAB58(u8, f32, u8, f32 *, s32, u8, s32);
void hudLayoutSetPrimaryColor(u8, u8, u8, u8);
void effectEmbeddedQuadSetCallbacks(void *, u8, u8);
void effectBroadcastObjectColumn(s32, void *, u8);
s32 actorViewOpacity(u8 *, s32);
void actorSetScale(u8 *, f32, f32);
u8 func_151464B8(s16 *);
void effectGeneratedQuadSetCallbacks(void *, u8, u8, u8, u8);
void screenFadeStart(s32, s32, s32, s32, s8, s32);
s32 func_1502DB20(s32);
void func_1503F7B8(void *);
void func_15165F80(s32, s32, s32, s32, s32, s32, s32, u8, s32);
f32 actorDistanceXZ(void *, void *);
void impactBurstEmit(u8, void *, s32, f32, f32);
void yawPitchRadiusToVectorRadians(f32, f32, f32, f32 *);
s32 screenFadeIsOpaque(s32);
s32 func_1518E298(void *, s32, s32, s32);
s32 actorAddEffect(s32, s32, s16);
void *func_15190770(void *, s32, u8, s32);
s32 findActorIndexByUniqueId(u8);
void actorRemoveEffectsByObject(void *, void *);
s32 effectListFindByObject(void *, void *, void **);
void *func_15130280(void *, u8, struct Game15D730CopyBlock *, s32, u8, s32);
void *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, u8, s32);
void modelEffectDestroy(void *);
void func_1513259C(void *);
void *bloodTrailCreate(void *, s32, u8, s32);
void *func_150335C8(void *, void *, s32, s32, s32, s32);
s32 actorGetOverrideOrBaseModel(void *);
void func_1503DE70(void *, s32, s32);
void func_151D74B0(void *, u8, s8, u8, s32);
void func_1502EA98(void *, s32, s32, s32, s32, s32, s32);
void cameraUpdateTargetYawDelta(struct108 *);
void func_15052590(struct Game7FA40Owner *);
struct Game1944C0EffectB8 *func_15168800(void *, u8, s32);
void actorRestoreDefaultExpression(struct GameAB760State *);
void func_1518E308(struct Game1BA670State *);
void func_1516D2E0(void *);
void func_1515C244(void *, void *, f32 *, f32 *);
f32 actorDistance3D(void *, void *);
void func_1503F5B8(struct Game6C960Actor *, s32, s32, f32, f32, s32);
s32 func_15161E24(struct LightEffectActor *, u8, u8, s16, s32, s32, s32, s32, s32, s32);
struct Game1D2480Effect *func_151A4FD0(s32, s32, s32, s32, s32, s32, u8, s32);
void *func_1518AADC(s32, s16, u8);
void func_15011A78(void *, u8, s32);
void func_150BA4C0(void *, u8, s32);
void func_150E0348(void *, u8, s32);
void func_150F2230(void *, u8, s32);
s32 func_150FDDA0(void *, u8, s32);
s32 func_150FE320(void *, u8, s32);
void saveRequestSaveGame(s32);
s32 textureResourceFindByAddress(s32);
s32 func_15012720(void);
void func_1500EE18(struct Game3C230Actor *, s32, s32);
void func_15036C70(struct Game64120InitState *);
void func_15043FF0(Vec3f *, struct Game71240TransformSource *);
s32 func_150490A8(void *);
void func_1504C854(struct127 *);
void actorResetAnimationState(struct Game83300Actor *);
struct127 *findActorByState(s32, s32 *);
void recordAttackerOnHitActor(struct127 *);
void actorSetDefaultExpressionZero(struct GameAB760State *);
void func_150F0A24(void *);
void func_150F6400(struct Game1238B0Object *);
void func_150FB240(u8 *, s16, s16, s16, s16);
void func_150FDF38(void *, u8, s32, Vec3f *, Vec3f *);
s32 lookupResourceDependencies(s32, s32, s32 *, s32 *);
void func_150E2EA4(s32, u8, s16, s32, f32, f32, f32, f32, f32, f32, s16, s16, u16, f32, f32, u8, f32);
struct Game11D830Inner *func_150F0380(struct Game11D830Object *);
void func_150FE49C(void *, u8, s32, Vec3f *, Vec3f *);
void func_151036B4(Vec3f *, u8, s32);
struct Game133190Object *func_15107C1C(void *, u8, f32 *, s16, s16, s16, s32, f32, f32, s16, s16, struct Game133190Color *, u8, s32);
void func_1511F31C(u8 *);
void func_15121C80(struct Game14F130Camera *, f32);
void func_1512868C(u8 *);
void func_1512D2E4(struct Game159940Object *, s32);
s32 func_15133760(s32, struct Game15F680TransformState *);
void *func_1513C4EC(void *, s32, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
void *func_1513D668(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, u8, s32, u8, s32);
void func_1513FA70(void *, s16);
void matrixBuildFixedScaledRotationAxes(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 func_1514BC08(void *, void *);
struct Game182C30Effect *func_15155780(s32, s32);
void func_15157DEC(void *, void *);
s32 func_1515A920(struct Game1865D0State *, s32 *);
s32 func_1515C0F8(struct Game1890A0State *, u8 **);
s32 func_1515D088(void *);
void *func_1515D5AC(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
void *func_1516127C(s32, u8, s32);
void *func_15161334(s32, u8, s32);
void *lightNodeCreateFollowPlacedObject(s32, u8, s32);
void *func_15161494(s32, u8, s32);
void *func_15161540(s32, u8, s32);
void func_151669A0(s32, s32, s32, f32, u8, s32);
void effectListMove(void *, s32);
void func_15168BE4(struct Game1944C0State *, u8, s32);
struct Game196DB0Effect *func_15169900(void *, s32);
void func_1516F864(struct Game19A8B0Motion *);
void warpsReset(s32);
void warpUpdate(s32);
void warpStart(struct Game1A0100Actor *, s32, s32);
struct Game1BD8B0Inner *func_15190454(struct Game1BD8B0Object *);
void func_15192800(void *, s32);
void func_151937F4(void *, s32, s32);
void textureScrollControlSetSpeed(struct CharacterFlamethrowerControl *, s32, s32);
struct CharacterFlamethrowerPanel *func_15195FB0(struct CharacterFlamethrowerDispatch *, s32, s32, s32, s32, s32, s32);
void func_15138BC0(s32, u8, s32);
void func_1514BF50(void *);
void func_151150BC(struct Game142560Rotation *);
void func_151B2060(void *);
struct Game18A8F0ValueNode *func_1515F1B0(s32);
void lightListRemove(struct Game18A8F0ListNode *);
void func_151C04F8(f32 *, u8, s32);
void func_151C05A4(f32 *, u8, s32);
void func_151C05F0(f32 *, u8, s32);
void func_151A561C(s32, u8);
struct HoltenRopeEffect *func_151B30B0(void *, f32, s32, u8, s32);
void *func_151B4CD0(struct Game1E2180Actor *, u8, s32);
void func_151B6320(void *, u8, s32);
void func_1518F45C(s32, u8);
void func_151C9AC0(struct EffectsSightActor *, u8, s32);
s32 func_151CEC10(void *, void *, void *);
void func_151D0058(void *, u8, u8, s32);
void func_151D0F60(void *, u8, u8, s32);
s32 particleUpdateWobble(void *, void *);
void hudLayoutQueueAt(s32, s32, u8, u8 *, ...);
void hudLayoutQueue(u8 *, ...);
f32 scenePointVolumeSize(void *);
void func_1510D630(struct Game13AAE0ValueList *);
void func_15128774(struct CameraCameraTargetState *, struct CameraCameraTarget *);
s32 tunableParamMidpoint(s32, void *, s32, s32, void *, s32);
s32 tunableParamInt(s32, void *, s32, s32, s32, void *, s32);
void collisionSetBegin(s32);
void collisionSetAddCommands(s32);
struct Game1D9F10Record *actorCurveFollowCreate(void *, f32, s32);
/* Game RNG. The raw callee overwrites $a0 at 0x150ADA20 and takes no input.
 * Most callers pass nothing, but some matched callers pass a value, and
 * idleAdvancePhase and idleRollDelay (game_AC030.c) match only with it, so this
 * declaration is deliberately unprototyped to fit that call contract. A (void)
 * prototype was rejected: docs/evidence/matching/rng_shared_prototype.md.
 */
u32 randomU32();

#endif
