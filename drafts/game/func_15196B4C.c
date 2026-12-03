// func_15196B4C (src/game/effects/characterflamethrower.c): stage 3 (n=390 vs 392): full=53 text=53 reloc=0 shape=50; D8BH (base 2d5ec0f1): D3Y draft adapted to current names (matrixTransformOffset, randomU32, characterFlamethrowerJetSpawnBurst/EmissionParticles, needs the file's extern f32 frameDelta) + the three wrap compares spelled point_end == point_capacity / point_end == point_index / point_index == point_capacity (bnel/bne operand order, 57->53). Derived (uopt -l5/-l6): FP candidates colour in adjsave order (ties by bit); the one-block baseSpin CSE (spin and spinDelta) scores 3.0 and always takes f2 before the pendingPoints CSE (bb7-8, 1.5), but the target has pendingPoints f2 / baseSpin f12 / ez f2 / dx f16 / dy f18, so the target's pendingPoints key is >= baseSpin's; no init order changes either key (spin and spinDelta across the varreflimit cut kill the CSE: two lwc1 0x5C; a named base local also scores 3.0). Spill items (Q0553 ascending-bit slots): target puts the pos/anchor copy-address items at -144/-148 (3 slots before them vs 1 here) and spinDelta*inv (0x74) above sizeDelta*inv (0x70) while the loop-tail FP FIFO (f8 <- 0x70 into size, f6 <- 0x74 into spin) proves the size update is emitted first: swapping the two updates fixes the slots and breaks the ring (verified), so the original must create the spinDelta*inv item earlier than the loop tail. dz uncoloured needs its def before the cut (D3Y W4 order) which then exposes the f2 conflict (full 120). Notes .scratch/D8BH/ (tr_*.txt traces), D3Y notes .scratch/D3Y/notes-15196B4C.md D8BL (base f6e652df): unchanged score full=53 text=53 (390 vs 392). Rechecked statement orders: D3Y W4 = 120 (393 lines, dz homed but baseSpin f2/pendingPoints f14 and anchor copy late); W4 with the anchor copy right after pos (target position) = 143 (390 lines: the moved jet load shifts the varreflimit cut so dz is coloured again). Derived: pendingPoints (compare in bb7, div in bb8) must be coloured before the one-block baseSpin CSE to get f2, i.e. its adjsave must reach baseSpin's 3.0 or baseSpin's two uses must straddle a cut without killing the CSE; no statement order tried does both.
typedef struct D8BLJetPoint {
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
} D8BLJetPoint;

s32 func_15196B4C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerJet *jet;
    D8BLJetPoint *points;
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
    points = (D8BLJetPoint *)arg0->points;
    if (*(s32 *)((u8 *)jet->owner + 0x1D4) == 0) {
        return 0;
    }
    if (jet->velocityScaleIndex != -1) {
        jet->targetVelocityScale = ((f32 (*)(void *))jetVelocityScaleFns[jet->velocityScaleIndex])(arg0);
    }
    matrix = *(s32 *)((u8 *)jet->owner + 0x1D4) + (jet->boneIndex << 6);
    matrixTransformOffset(&jet->baseOffset.x, arg0->position, matrix);
    matrixTransformOffset(&jet->tipOffset.x, &tmp.x, matrix);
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
                characterFlamethrowerJetSpawnBurstParticles(arg0, &tmp);
            }
            jet->pendingEmissions += jet->emissionRate;
            if (jet->pendingEmissions > 1.0f) {
                characterFlamethrowerJetSpawnEmissionParticles(arg0, &tmp);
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
            jet->textureOffset += randomU32() % 6 + 3;
            points[arg0->point_end].vy += jet->gravity * time;
            points[arg0->point_end].x += points[arg0->point_end].vx * time;
            points[arg0->point_end].y += points[arg0->point_end].vy * time;
            points[arg0->point_end].z += points[arg0->point_end].vz * time;
            time -= total * inv;
            arg0->point_end++;
            if (arg0->point_end == arg0->point_capacity) {
                arg0->point_end = 0;
            }
            arg0->pointCount++;
            if (arg0->point_end == arg0->point_index) {
                arg0->point_index++;
                if (arg0->point_index == arg0->point_capacity) {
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
