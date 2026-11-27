// func_15196B4C (src/game/effects/characterflamethrower.c): stage 5: full=57 text=57 reloc=0 shape=50 n=390/392 (was 167); statement order of the 15 delta/spin/size init lines hill-climbed/annealed (order = ex,dx?... see file); pads padA-F kept (7 pads incl. padG variants worse). Left: 2-insn short, div.s/addiu/lwc1 order in prologue, dz still in a register not sp+0xF8, last bnel operand order swap at the point_index wrap. Local vector-struct for dz not yet tried
extern f32 frameDelta;
typedef struct FxCfMidPoint {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 spin;
    s16 life;
    s8 delay;
    u8 alpha;
    u8 unk20;
    u8 emitted;
    u8 pad22[2];
} FxCfMidPoint;


void func_15198D88(CharacterFlamethrowerActor *arg0, Vec3f *arg1);
void func_151990AC(CharacterFlamethrowerActor *arg0, Vec3f *arg1);

s32 func_15196B4C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerJet *jet;
    FxCfMidPoint *points;
    Vec3f tmp;
    s32 matrix;
    s32 padA;
    s32 padB;
    s32 padC;
    f32 dz;
    f32 dx;
    f32 dy;
    f32 ez;
    f32 ey;
    f32 ex;
    f32 spinDelta;
    f32 sizeDelta;
    Vec3f pos;
    Vec3f anchor;
    f32 inv;
    f32 total;
    f32 time;
    f32 size;
    f32 spin;
    s32 padD;
    s32 padE;
    s32 padF;

    jet = (CharacterFlamethrowerJet *)arg0->state;
    points = (FxCfMidPoint *)arg0->points;
    if (*(s32 *)((u8 *)jet->owner + 0x1D4) == 0) {
        return 0;
    }
    if (jet->velocityScaleIndex != -1) {
        jet->targetVelocityScale = ((f32 (*)(void *))D_8008F870[jet->velocityScaleIndex])(arg0);
    }
    matrix = *(s32 *)((u8 *)jet->owner + 0x1D4) + (jet->boneIndex << 6);
    func_15143134(&jet->baseOffset.x, arg0->position, matrix);
    func_15143134(&jet->tipOffset.x, &tmp.x, matrix);
    jet->pendingPoints += jet->pointRate * frameDelta;
    if (jet->pendingPoints > 1.0f) {
        total = jet->carryTime + frameDelta;
        inv = 1.0f / jet->pendingPoints;
        pos = jet->worldPosition;
        anchor = jet->worldTipPosition;
        dy = arg0->position[1] - jet->worldPosition.y;
        time = total;
        spin = jet->baseSpin + jet->spinRate * time;
        dx = arg0->position[0] - jet->worldPosition.x;
        size = jet->velocityScale;
        spinDelta = jet->baseSpin - spin;
        sizeDelta = jet->targetVelocityScale - size;
        ex = tmp.x - jet->worldTipPosition.x;
        ey = tmp.y - jet->worldTipPosition.y;
        ez = tmp.z - jet->worldTipPosition.z;
        dz = arg0->position[2] - jet->worldPosition.z;
        do {
            jet->pendingBursts += jet->burstRate;
            if (jet->pendingBursts > 1.0f) {
                func_15198D88(arg0, &tmp);
            }
            jet->pendingEmissions += jet->emissionRate;
            if (jet->pendingEmissions > 1.0f) {
                func_151990AC(arg0, &tmp);
            }
            points[arg0->point_end].emitted = 0;
            points[arg0->point_end].x = pos.x;
            points[arg0->point_end].y = pos.y;
            points[arg0->point_end].z = pos.z;
            points[arg0->point_end].vx = (anchor.x - pos.x) * size;
            points[arg0->point_end].vy = (anchor.y - pos.y) * size;
            points[arg0->point_end].vz = (anchor.z - pos.z) * size;
            points[arg0->point_end].spin = spin;
            points[arg0->point_end].life = jet->pointLife;
            points[arg0->point_end].delay = jet->pointDelay;
            points[arg0->point_end].alpha = 0xFF;
            points[arg0->point_end].unk20 = jet->unk50;
            jet->unk50 += func_150ADA20() % 6 + 3;
            points[arg0->point_end].vy += jet->gravity * time;
            points[arg0->point_end].x += points[arg0->point_end].vx * time;
            points[arg0->point_end].y += points[arg0->point_end].vy * time;
            points[arg0->point_end].z += points[arg0->point_end].vz * time;
            time -= total * inv;
            arg0->point_end++;
            if (arg0->point_capacity == arg0->point_end) {
                arg0->point_end = 0;
            }
            arg0->unk2C++;
            if (arg0->point_index == arg0->point_end) {
                arg0->point_index++;
                if (arg0->point_capacity == arg0->point_index) {
                    arg0->point_index = 0;
                }
                arg0->unk2C--;
            }
            pos.x += dx * inv;
            pos.y += dy * inv;
            pos.z += dz * inv;
            anchor.x += ex * inv;
            anchor.y += ey * inv;
            anchor.z += ez * inv;
            size += sizeDelta * inv;
            spin += spinDelta * inv;
            jet->pendingPoints -= 1.0f;
        } while (jet->pendingPoints > 1.0f);
        jet->worldPosition = pos;
        jet->worldTipPosition = anchor;
        jet->velocityScale = size;
        jet->carryTime = time;
    }
    return 1;
}
