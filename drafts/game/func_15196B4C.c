// func_15196B4C (src/game/effects/characterflamethrower.c): stage 5: full=167 text=167 reloc=0 shape=62; frame 0x120 and fs0-fs5/s0-s6 set match, loop-invariant steps written in-loop (uopt hoists them to stack temps, fs4=total*inv fs5=dx*inv as target); left: dz not memory resident, as1 prologue schedule (div.s/copies), 7 padding locals in FAKE slots; D_8008F870 called with 1 arg via cast (prototype has 2)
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
    if (jet->unk7 != -1) {
        jet->unk44 = ((f32 (*)(void *))D_8008F870[jet->unk7])(arg0);
    }
    matrix = *(s32 *)((u8 *)jet->owner + 0x1D4) + (jet->unk5 << 6);
    func_15143134(&jet->unk8.x, arg0->position, matrix);
    func_15143134(&jet->unk14.x, &tmp.x, matrix);
    jet->unk4C += jet->unk48 * frameDelta;
    if (jet->unk4C > 1.0f) {
        inv = 1.0f / jet->unk4C;
        pos = jet->worldPosition;
        total = jet->unk3C + frameDelta;
        anchor = jet->unk2C;
        time = total;
        size = jet->unk38;
        spin = jet->unk5C + jet->unk58 * time;
        dx = arg0->position[0] - jet->worldPosition.x;
        ex = tmp.x - jet->unk2C.x;
        ey = tmp.y - jet->unk2C.y;
        spinDelta = jet->unk5C - spin;
        sizeDelta = jet->unk44 - size;
        dy = arg0->position[1] - jet->worldPosition.y;
        ez = tmp.z - jet->unk2C.z;
        dz = arg0->position[2] - jet->worldPosition.z;
        do {
            jet->pendingBursts += jet->unk78;
            if (jet->pendingBursts > 1.0f) {
                func_15198D88(arg0, &tmp);
            }
            jet->pendingEmissions += jet->unk84;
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
            points[arg0->point_end].life = jet->unk53;
            points[arg0->point_end].delay = jet->unk54;
            points[arg0->point_end].alpha = 0xFF;
            points[arg0->point_end].unk20 = jet->unk50;
            jet->unk50 += func_150ADA20() % 6 + 3;
            points[arg0->point_end].vy += jet->unk40 * time;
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
            jet->unk4C -= 1.0f;
        } while (jet->unk4C > 1.0f);
        jet->worldPosition = pos;
        jet->unk2C = anchor;
        jet->unk38 = size;
        jet->unk3C = time;
    }
    return 1;
}
