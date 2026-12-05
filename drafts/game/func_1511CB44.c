// func_1511CB44 (src/game/game_1483E0.c): stage 6: full=40 text=36 reloc=4 shape=26; 533/533 insns, callee-saved s0-s2+f20/f22 match, frame 0xA8 match but declared locals 2 words short of target (target homes isLevel13 0x60/first 0x88 need 2 more declared words; this build has 2 extra coloured temp slots instead); float literals 0.81f/12000.0f own D_800A3200/D_800A3204 (hoisted into f22/f20); remaining: state->angle load colours a0 not v0 (so pre-loop shift a2 vs a0, frameTicks addr v0 vs a1), post-loop angle>>8 computed early into a2 vs target t2 after lhu, phaseAdd ring t2 vs target v1 (target looks like a u8 local sharing speed's v1: try add=state->phaseAdd with inline (state->angle>>8)+add, which fixes order but costs L colour), add.s operand order K+x at 12000 lerp and half+prod (Q2090 non-leaf left operand); tried s32/u8 angle var forms, copy-then-shift, inline post-loop, permuter 600s (merges depth/sine vars)
typedef struct D10AFlameVertex {
    s16 x, y, z, flag, s, t;
    u8 color[4];
} D10AFlameVertex;

typedef struct D10AFlameCoord {
    s16 s, t;
} D10AFlameCoord;

typedef struct D10AFlameState {
    u8 *phases;
    u16 angle;
    u16 speed;
    f32 amplitude;
    struct CharacterFlamethrowerPanel *handle;
    u8 alphaPhase;
    u8 alphaBase;
    u8 pulsing;
    u8 phaseAdd;
    f32 rotation;
    D10AFlameCoord *coords;
} D10AFlameState;

typedef struct D10AFlameMesh {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    D10AFlameVertex *buffers[2];
    D10AFlameVertex *source;
    u8 pad2C[0x46];
    u8 kind;
    u8 pad73[9];
    D10AFlameState *state;
    u8 pad80[0xA];
    u8 alpha;
} D10AFlameMesh;

extern f32 D_800A31F8;
extern f32 D_800A31FC;
extern s32 D_800902D8;
void func_15094AB8(s32, s32, s32, f32, s32, s32);

void func_1511CB44(D10AFlameMesh *mesh) {
    D10AFlameVertex *dst;
    D10AFlameVertex *src;
    s32 i;
    D10AFlameState *state;
    f32 scale;
    f32 level;
    s32 first;
    f32 wave;
    f32 y;
    f32 z;
    f32 squash;
    u16 speed;
    u16 half;
    u8 color;
    f32 floor;
    s32 pad;
    s32 isLevel13;
    s32 pad2;
    f32 rotationSpeed;
    s32 sound;
    s32 mid;
    s32 angle;

    rotationSpeed = 0.0f;
    if (currentLevel == 4) {
        isLevel13 = 0;
    } else if (currentLevel == 0x13) {
        isLevel13 = 1;
        if (mesh->kind == 0xFE) {
            rotationSpeed = D_800A31F8;
            sound = 0x20;
            mid = 0x20;
        }
    } else {
        return;
    }
    func_1511CB2C((s32)mesh, &level);
    level -= mesh->z;
    if (mesh->state == NULL) {
        first = 1;
        mesh->state = func_10003C40(0x1C, 1, 0, 0);
        state = mesh->state;
        state->phases = func_10003C40(mesh->count, 1, 0, 0);
        if (rotationSpeed != 0.0f) {
            state->coords = func_10003C40(mesh->count * 4, 1, 0, 0);
            for (i = 0; i < mesh->count; i++) {
                state->coords[i].s = mesh->source[i].s - 0x2000;
                state->coords[i].t = mesh->source[i].t - 0x2000;
            }
            state->rotation = 0.0f;
        }
        i = 0;
    } else {
        first = 0;
        i = 0;
    }
    state = mesh->state;
    if (first) {
        if (!isLevel13) {
            state->speed = 0x1DA;
            state->phaseAdd = 0x6D;
            state->amplitude = 100.0f;
            scale = D_800A31FC;
        } else {
            scale = 1.0f;
            state->speed = 0x259;
            state->phaseAdd = 0x6D;
            state->amplitude = 36.0f;
        }
        state->angle = 0;
        dst = mesh->buffers[drawBufferIndex];
        src = mesh->source;
        for (i = 0; i < mesh->count; i++) {
            squash = level - mesh->source[i].z;
            state->phases[i] = squash * scale;
            dst->x = src->x + mesh->x;
            dst->z = src->z + mesh->z;
            dst++;
            src++;
        }
        state->pulsing = 0;
        state->alphaPhase = 0;
        if (currentLevel == 4) {
            if (mesh->kind != 0xF2) {
                if (mesh->kind == 0xF1) {
                    state->alphaBase = 0;
                } else {
                    state->alphaBase = 0x80;
                }
                state->pulsing = 1;
            }
        }
        if (isLevel13 == 1) {
            state->handle = func_15195FB0((struct CharacterFlamethrowerDispatch *)mesh, D_800902D8, 0, 0, 0, 0, 8);
        }
    }
    dst = mesh->buffers[drawBufferIndex];
    src = mesh->source;
    angle = state->angle >> 8;
    angle &= 0xFF;
    squash = 0.81f;
    floor = 12000.0f;
    for (i = 0; i < mesh->count; i++) {
        wave = func_150489B0(state->phases[i] + angle);
        y = (f32)(src->y + mesh->y) + wave * state->amplitude;
        if (!isLevel13) {
            z = src->z + mesh->z;
            if (z < floor) {
                wave += 1.0f;
                wave *= 0.5f;
                z = floor + (z - floor) * ((1.0f - squash) * wave + squash);
                dst->z = z;
            }
        }
        dst->y = y;
        if (state->pulsing == 0) {
            wave += 1.0f;
            color = 32.5f * wave + 190.0f;
            dst->color[0] = color;
            dst->color[1] = color;
            dst->color[2] = color;
        }
        dst++;
        src++;
    }
    angle = state->angle >> 8;
    speed = state->speed;
    if (!isLevel13) {
        half = state->speed >> 1;
        speed = (func_150489B0(angle + state->phaseAdd) + 1.0f) * 0.5f * half + half;
    }
    state->angle -= speed * frameTicks;
    if (state->pulsing != 0) {
        state->alphaPhase += frameTicks * 2;
        mesh->alpha = (func_150489B0(state->alphaPhase + state->alphaBase) + 1.0f) * 0.5f * 205.0f + 50.0f;
    }
    if (rotationSpeed != 0.0f) {
        func_15094AB8((s32)mesh->buffers[drawBufferIndex], (s32)state->coords, mesh->count, state->rotation, sound, mid);
        state->rotation += rotationSpeed;
        if (state->rotation >= 360.0f) {
            state->rotation -= 360.0f;
        } else if (state->rotation < 0.0f) {
            state->rotation += 360.0f;
        }
    }
}
