// func_15196B4C (src/game/effects/characterflamethrower.c): stage 3 (n=390 vs 392): full=57 text=57 reloc=0 shape=50 (D3Y: adapted to the current struct names: textureOffset, pointCount, jetVelocityScaleFns; needs the file's extern f32 frameDelta above it). uopt -l5: the init block is cut by varreflimit (Q0556) into bb8/bb9; target colouring = dx f16, dy f18 (bb8 def, bb9 use), dz ex ey spinDelta sizeDelta uncoloured (stored 0xF8/0xE4/0xE8/0xE0/0xDC), ez f2 (bb9 only). This draft puts dz+ez after the cut (dz coloured f14). Order total,inv,pos,time,spin,size,dx,dy,dz,ex,ey,spinDelta,sizeDelta,anchor,ez (cut right after sizeDelta) reproduces that colouring and the dz store/reload (n=393) but full=120; with it, writing the three wrap compares as point_end == point_capacity, point_end == point_index, point_index == point_capacity fixes the bnel/bne operand order (-4). Left there: pendingPoints CSE f14 (target f2), baseSpin CSE f2 (target f12, total holds f12), anchor copy emitted late, spill slots 0x98/0x9C vs 0x90/0x8C and products from 0x84 (target 0x88): padA-F probably stand for CSE temp words. Notes: .scratch/D3Y/notes-15196B4C.md, order file .scratch/D3Y/f4c_W4.c
typedef struct D3YJetPoint {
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
} D3YJetPoint;


void func_15198D88(CharacterFlamethrowerActor *arg0, Vec3f *arg1);
void func_151990AC(CharacterFlamethrowerActor *arg0, Vec3f *arg1);

s32 func_15196B4C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerJet *jet;
    D3YJetPoint *points;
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
    points = (D3YJetPoint *)arg0->points;
    if (*(s32 *)((u8 *)jet->owner + 0x1D4) == 0) {
        return 0;
    }
    if (jet->velocityScaleIndex != -1) {
        jet->targetVelocityScale = ((f32 (*)(void *))jetVelocityScaleFns[jet->velocityScaleIndex])(arg0);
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
            points[arg0->point_end].unk20 = jet->textureOffset;
            jet->textureOffset += func_150ADA20() % 6 + 3;
            points[arg0->point_end].vy += jet->gravity * time;
            points[arg0->point_end].x += points[arg0->point_end].vx * time;
            points[arg0->point_end].y += points[arg0->point_end].vy * time;
            points[arg0->point_end].z += points[arg0->point_end].vz * time;
            time -= total * inv;
            arg0->point_end++;
            if (arg0->point_capacity == arg0->point_end) {
                arg0->point_end = 0;
            }
            arg0->pointCount++;
            if (arg0->point_index == arg0->point_end) {
                arg0->point_index++;
                if (arg0->point_capacity == arg0->point_index) {
                    arg0->point_index = 0;
                }
                arg0->pointCount--;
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
