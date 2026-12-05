// func_1511CB44 (src/game/game_1483E0.c): stage 6: full=4 text=0 reloc=4 shape=4; TEXT MATCH (D10H, base 95d309d3), only relocs = owned literals 0.81f (D_800A3200) / 12000.0f (D_800A3204). u8 angle (one statement) + inline post-loop (state->angle >> 8) in the arm (no PRE temp across the loop) + u8 phase local fix colours; wave = call; speed = half + (wave + 1)*0.5*half and depth = (z - floor)*k; z = floor + depth fix the add.s orders; pad0/pad1/pad2 unused frame words.
typedef struct D10HFlameVertex {
    s16 x, y, z, flag, s, t;
    u8 color[4];
} D10HFlameVertex;

typedef struct D10HFlameCoord {
    s16 s, t;
} D10HFlameCoord;

typedef struct D10HFlameState {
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
    D10HFlameCoord *coords;
} D10HFlameState;

typedef struct D10HFlameMesh {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    D10HFlameVertex *buffers[2];
    D10HFlameVertex *source;
    u8 pad2C[0x46];
    u8 kind;
    u8 pad73[9];
    D10HFlameState *state;
    u8 pad80[0xA];
    u8 alpha;
} D10HFlameMesh;

extern f32 D_800A31F8;
extern f32 D_800A31FC;
extern s32 D_800902D8;
void func_15094AB8(s32, s32, s32, f32, s32, s32);

void func_1511CB44(D10HFlameMesh *mesh) {
    D10HFlameVertex *dst;
    D10HFlameVertex *src;
    s32 i;
    D10HFlameState *state;
    f32 scale;
    f32 level;
    s32 pad0;
    s32 first;
    f32 wave;
    f32 y;
    f32 z;
    f32 squash;
    u16 speed;
    u16 half;
    u8 color;
    u8 angle;
    u8 phase;
    f32 floor;
    f32 depth;
    s32 pad1;
    s32 isLevel13;
    s32 pad2;
    f32 rotationSpeed;
    s32 sound;
    s32 mid;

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
    } else {
        first = 0;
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
            depth = level - mesh->source[i].z;
            state->phases[i] = depth * scale;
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
                depth = (z - floor) * ((1.0f - squash) * wave + squash);
                z = floor + depth;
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
    speed = state->speed;
    if (!isLevel13) {
        phase = state->phaseAdd;
        half = state->speed >> 1;
        wave = func_150489B0((state->angle >> 8) + phase);
        speed = half + (wave + 1.0f) * 0.5f * half;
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
