// func_150D942C (src/game/game_105FC0.c): stage 6 (text-identical except 2 reloc-only lines): full=32 text=2 reloc=30 shape=32. Needs ALL float constants as C literals (object .rodata = D_800A0B68..D_800A0B9C, 14 words in ROM order, verified by objdump -s); extern D_800A0B94/B98 makes uopt hoist &D_800A0B94 into s3; extern 1195 (B68) breaks colouring. Remaining text diff: expected lui at/addiu a2 carry HI16/LO16 relocs to splat D_7FFFC000 (0x80000000 u32-convert fixup and -0x4000), C emits plain lui 0x8000/addiu -16384. One FAKE if(1){} (+2 CFG nodes, 78->80; without it phaseSum takes f20 and every FP reg shifts); s32 pad[3] in loop body; sqrtf intrinsic pragma must move above this function (D9C7C's pair). Block-local dx/dz (0x251 arm) and u8 alpha (loop-3 arm) are .endb barriers the schedule needs.
typedef struct D9ACHalfBlock18 {
    u16 h[9];
} D9ACHalfBlock18;
typedef struct D9ACContact {
    struct127 *actor;
    f32 distance;
    Vec3f position;
    u8 pad14[0x30];
    D9ACHalfBlock18 points;
    u8 pad56[3];
    u8 type;
    u8 pad5A[2];
    u8 *placedObject;
    s32 field60;
} D9ACContact;
typedef struct D9ACState {
    struct127 *owner;
    u8 pad4[0x2C];
    u16 sound;
    u8 pad32[6];
    f32 phase;
    u8 pad3C[4];
    f32 splatTimer;
    f32 sprayTimer;
    f32 debrisTimer;
} D9ACState;
typedef struct D9ACTrail {
    u8 pad0[0x10];
    Vec3f origin;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 stop;
    s8 current;
    u8 pad2F[0x65];
    D2F1TrailRecord *records;
    D9ACState *state;
} D9ACTrail;
void func_150DA67C(u8 *effect, D9ACContact *contact, Vec3f *normal);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 func_150484A0(f32, f32);
s32 func_1505D024(void *, s32, u16, s32);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
f32 wrapFloatRange(f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 actors[];

s32 func_150D942C(D9ACTrail *trail) {
    D9ACState *state;
    D2F1TrailRecord *records;
    f32 total;
    struct127 *owner;
    s32 index;
    D2F1TrailRecord *prev;

    if (1) {} // FAKE: +2 CFG nodes so uopt's first-use FP callee-save cost reaches 20 (phaseSum caller-saved, -9999.0f uncoloured)

    state = trail->state;
    records = trail->records;
    owner = state->owner;
    if (trail->count >= 2) {
        total = 0.0f;
        index = trail->current;
        if (trail->flags & 2) {
            prev = (D2F1TrailRecord *)&trail->origin;
        } else {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            prev = &records[index];
        }
        do {
            Vec3f delta;
            D2F1TrailRecord *rec;
            f32 scale;
            Vec3f dir;
            struct127 *actor;
            D9ACContact contact;
            s32 pad[3];

            scale = -9999.0f;
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            rec = &records[index];
            delta.x = rec->pos.x - prev->pos.x;
            delta.y = rec->pos.y - prev->pos.y;
            delta.z = rec->pos.z - prev->pos.z;
            rec->unk18 = vec3Length(&delta);
            total += rec->unk18;
            if (1195.0f < total) {
                if (rec->unk18 != 0.0f) {
                    f32 cut;

                    scale = 1.0f / rec->unk18;
                    dir.x = delta.x * scale;
                    dir.y = delta.y * scale;
                    dir.z = delta.z * scale;
                    cut = (total - 1195.0f) * scale;
                    rec->pos.x -= delta.x * cut;
                    rec->pos.y -= delta.y * cut;
                    rec->pos.z -= delta.z * cut;
                    rec->unk18 *= 1.0f - cut;
                }
                total = 1195.0f;
                while (index != trail->stop) {
                    trail->stop++;
                    if (trail->stop == trail->capacity) {
                        trail->stop = 0;
                    }
                    trail->count--;
                }
            }
            if (rec->unk18) {
                if (scale == -9999.0f) {
                    scale = 1.0f / rec->unk18;
                    dir.x = delta.x * scale;
                    dir.y = delta.y * scale;
                    dir.z = delta.z * scale;
                }
                func_15081690(owner, prev->pos.x, prev->pos.y, prev->pos.z, dir.x, dir.y, dir.z, &contact, rec->unk18, 0, 0, 1, -1, 0, 0);
                if (contact.type != 0) {
                    func_150DA67C((u8 *)trail, &contact, &dir);
                    if (contact.type >= 2) {
                        actor = contact.actor;
                        actor->unk2EC = 1;
                        if (actor->id == 0x3A) {
                            actor->unk232 = 0xA;
                            actor->unk218 = NULL;
                        } else if (actor->id == 0x10 && actor->unk251 == 1) {
                            f32 dx = actor->x_position - contact.position.x;
                            f32 dz = actor->z_position - contact.position.z;

                            func_1505A250(dx, dz, (1.0f - (total - 50.0f) * 0.0010526315f) * 0.455f + 0.201f,
                                          &actor->unk164, &actor->unk168);
                            if (actor->unk232 == 0xF) {
                                actor->unk218 = NULL;
                            }
                        } else if (actor->id == 0x10) {
                            f32 dx = rec->pos.x - owner->x_position;
                            f32 dz = rec->pos.z - owner->z_position;

                            if (actor->unk232 == 0x10) {
                                f32 inv;

                                actor->xz_velocity *= 0.72f;
                                inv = 1.0f / (sqrtf(dx * dx + dz * dz) * -0.07f);
                                func_1505A250(dx * inv, dz * inv, 0.7f, &actor->unk164, &actor->unk168);
                            }
                            if (actor->immune == 0) {
                                actor->unk232 = 0xF;
                                actor->unk218 = NULL;
                            }
                        } else if (actor->id == 0x91) {
                            actor->unk232 = 3;
                            actor->unk218 = NULL;
                        } else if (actor->id == 0x90) {
                            actor->unk232 = 0x2C;
                            actor->unk218 = NULL;
                        } else {
                            func_1505D024(actor, 0xE0036, (u16)(func_150484A0(dir.x, dir.z) * 10430.378f) - 0x4000 | 1,
                                          ((u8 *)owner - actors) / 0x32C);
                        }
                    }
                    total -= rec->unk18;
                    rec->pos = contact.position;
                    rec->unk18 = contact.distance;
                    total += rec->unk18;
                    while (index != trail->stop) {
                        trail->stop++;
                        if (trail->stop == trail->capacity) {
                            trail->stop = 0;
                        }
                        trail->count--;
                    }
                    if (state->sound != 0) {
                        func_1000F91C(state->sound, 0x7FFF, 0, 0, 0, rec->pos.x, rec->pos.y, rec->pos.z, 500, 5000);
                    }
                }
            }
            prev = rec;
        } while (index != trail->stop);
    }
    if (trail->count >= 2) {
        s32 i;
        D2F1TrailRecord *rec;
        f32 phaseSum;

        state->phase += -395.0f * frameDelta;
        state->phase = wrapFloatRange(state->phase, 16383.0f, -16384.0f);
        phaseSum = 0.0f;
        i = trail->current;
        do {
            i--;
            if (i < 0) {
                i = trail->capacity - 1;
            }
            rec = &records[i];
            phaseSum += rec->unk18;
            rec->unk20 = wrapFloatRange(state->phase + phaseSum * 29.029999f, 16383.0f, -16384.0f);
        } while (i != trail->stop);
    }
    if (trail->count >= 2) {
        s32 j;
        D2F1TrailRecord *rec;
        f32 sum;
        f32 fade;
        f32 range;
        f32 inv;

        sum = 0.0f;
        fade = total * 0.80200005f;
        j = trail->current;
        range = total - fade;
        inv = 1.0f / range;
        do {
            j--;
            if (j < 0) {
                j = trail->capacity - 1;
            }
            rec = &records[j];
            sum += rec->unk18;
            if (fade < sum) {
                u8 alpha = (range - (sum - fade)) * inv * 155.0f;

                rec->alpha = alpha;
            } else {
                rec->alpha = 155;
            }
        } while (j != trail->stop);
    }
    return 1;
}
