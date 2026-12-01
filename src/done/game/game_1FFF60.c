#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1FFF60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void *func_1502B5C8(u32 *, s32, s32, u16);
extern u8 D_800E0950[];
extern s32 D_800E0990[];
extern u16 D_800AB140[];
extern s16 D_800E0968[];

void func_151D2AB0(s32 index) {
    u32 size;

    if (++D_800E0950[index] < 2) {
        D_800E0990[index] = (s32)func_1502B5C8(&size, 2, 9,
            *(u16 *)((u8 *)D_800AB140 + index * 2));
        *(s16 *)((u8 *)D_800E0968 + index * 2) = (s16)(size >> 4);
    }
}
void func_100043B4(void *, s32);
extern u8 D_800E0950[];
extern s32 D_800E0990[];

void func_151D2B4C(s32 index) {
    u8 *refcount;

    refcount = &D_800E0950[index];
    if (*refcount != 0) {
        if (--*refcount == 0) {
            func_100043B4((void *)D_800E0990[index], 4);
        }
    }
}
typedef struct Game1FFF60MotionSource {
    s32 valid;
    u8 id;
    u8 pad5[0x36];
    u8 owner;
    u8 pad3C[0x38];
    u8 flags;
    u8 pad75[0x15F];
    u8 *frames;
} Game1FFF60MotionSource;

struct Game1FFF60Attachment;

typedef struct Game1FFF60Motion {
    u8 pad0[0x10];
    Game1FFF60MotionSource *source;
    u8 owner;
    u8 pad15[3];
    f32 position[3];
    u8 frame;
    u8 pad25;
    s16 timer;
    u8 flags;
    s8 updateCallback;
    s8 endCallback;
    u8 pad2B;
    s32 state;
    struct Game1FFF60Attachment *parent;
    Vec3f result;
    struct Game1FFF60Motion *next;
    struct Game1FFF60Motion *prev;
} Game1FFF60Motion;

typedef struct Game1FFF60Attachment {
    u8 pad0[0x10];
    Game1FFF60MotionSource *source;
    u8 owner;
    u8 pad15;
    s16 timer;
    u8 flags;
    s8 updateCallback;
    s8 enterCallback;
    s8 leaveCallback;
    s8 endCallback;
    u8 kind;
    u8 pad1E[2];
    s16 count;
    u8 pad22[2];
    Game1FFF60Motion *head;
    Game1FFF60Motion *tail;
} Game1FFF60Attachment;

void *func_10022EC0(void *, const void *, u32);
void motionLinkToParent(Game1FFF60Motion *);

void *func_151D2BA4(s32 data, void *position, s32 extraSize, u8 arg3, s32 arg4) {
    Game1FFF60Motion *motion;

    motion = func_15167A68(0x3D, arg4, extraSize + 0x48, 1, arg3, 1);
    if (motion == 0) {
        return 0;
    }
    func_10022EC0((u8 *)motion + 0x10, (void *)data, 0x24);
    motion->result = *(Vec3f *)position;
    motionLinkToParent(motion);
    return motion;
}

void matrixTransformOffset(f32 *, f32 *, s32);
extern s32 frameTicks;
extern s32 (*D_8008FC40[])(void *, void *);
extern void (*D_8008FC48[])(void *, void *);

void func_151D2C40(Game1FFF60Motion *motion) {
    s32 frame;
    Vec3f position;
    Game1FFF60MotionSource *source;

    source = motion->source;
    if ((source->valid == 0) || (source->id == 0xFF) || (source->owner != motion->owner) ||
        (source->frames == 0) || ((source->flags & 0xF) == 0xF)) {
        effectNodeDestroy(motion);
        return;
    }
    frame = (s32)(source->frames + (motion->frame << 6));
    matrixTransformOffset(motion->position, &position.x, frame);
    if (motion->flags & 1) {
        motion->timer -= frameTicks;
        if (motion->timer < 0) {
            if (motion->endCallback != -1) {
                D_8008FC48[motion->endCallback](motion, &position);
            }
            motion->state = 0;
            effectNodeDestroy(motion);
            return;
        }
    }
    if ((motion->updateCallback != -1) && (D_8008FC40[motion->updateCallback](motion, &position) == 0)) {
        effectNodeDestroy(motion);
        return;
    }
    motion->result = position;
}
void motionUnlink(Game1FFF60Motion *);

void func_151D2DAC(Game1FFF60Motion *motion) {
    motionUnlink(motion);
}

void func_151D2DCC(void *effect) {
    Game1FFF60Motion *obj = effect; // FAKE: obj copy of arg0 steers the argument register

    func_151D2DAC(obj);
    if (obj->state != 0) {
        effectNodeDestroy((void *)obj->state);
    }
    effectNodeDestroyDefault(obj);
}

void func_151D2E14(void *effect) {
    Game1FFF60Motion *obj = effect; // FAKE: obj copy of arg0 steers the argument register

    func_151D2DAC(obj);
    if (obj->state != 0) {
        effectNodeDestroyFree((void *)obj->state);
    }
    effectNodeFree(obj);
}
void func_151D2E5C(void *effect, void *payload, u8 code) {
    s32 temp_v0;
    s32 temp_v1;
    s32 owner_id;
    s32 message_id;

    if (code == 0) {
        temp_v0 = *(s32 *)((u8 *)effect + 0x10);
        temp_v1 = *(s32 *)payload;
        owner_id = *(u8 *)((u8 *)effect + 0x14);
        message_id = *(u8 *)((u8 *)payload + 4);
        if ((temp_v0 == temp_v1) || (message_id == owner_id)) {
            effectNodeDestroy(effect);
        }
    } else if (code == 0x2D) {
        temp_v0 = *(s32 *)payload;
        if (temp_v0 == *(s32 *)((u8 *)effect + 0x10)) {
            *(s32 *)((u8 *)effect + 0x10) = *(s32 *)((u8 *)payload + 4);
            *(u8 *)((u8 *)effect + 0x14) = *(u8 *)((u8 *)payload + 9);
            return;
        }
        if (*(s32 *)((u8 *)payload + 4) == *(s32 *)((u8 *)effect + 0x10)) {
            *(s32 *)((u8 *)effect + 0x10) = temp_v0;
            *(u8 *)((u8 *)effect + 0x14) = *(u8 *)((u8 *)payload + 8);
        }
    }
}
void *func_151D2F00(void *data, s32 extraSize, u8 arg2, s32 arg3) {
    Game1FFF60Attachment *attachment;

    attachment = func_15167A68(0x3E, arg3, extraSize + 0x30, 1, arg2, 1);
    if (attachment == 0) {
        return 0;
    }
    func_10022EC0((u8 *)attachment + 0x10, data, 0x10);
    attachment->count = 0;
    attachment->head = 0;
    attachment->tail = 0;
    attachment->flags &= ~2;
    return attachment;
}
extern s32 (*D_8008FC4C[])(void *);
extern void (*D_8008FC50[])(void *);
extern void (*D_8008FC54[])(void *);
extern void (*D_8008FC58[])(void *);

void func_151D2F90(Game1FFF60Attachment *attachment) {
    Game1FFF60MotionSource *actor;
    s32 flags;
    u8 previousMode;
    u8 currentMode;
    s8 callback;

    actor = attachment->source;
    flags = attachment->flags;
    previousMode = flags & 2;
    if (actor->valid == 0 || actor->id == 0xFF || actor->owner != attachment->owner) {
        effectNodeDestroy(attachment);
        return;
    }
    if (actor->frames != 0 && (actor->flags & 0xF) != 0xF) {
        flags |= 2;
        attachment->flags = flags;
    } else {
        flags &= ~2;
        attachment->flags = flags;
    }
    if (attachment->flags & 1) {
        attachment->timer -= frameTicks;
        if (attachment->timer < 0) {
            callback = attachment->endCallback;
            if (callback != -1) {
                D_8008FC58[callback](attachment);
            }
            effectNodeDestroy(attachment);
            return;
        }
    }
    currentMode = attachment->flags & 2;
    if (previousMode != currentMode) {
        if (currentMode != 0) {
            D_8008FC50[attachment->enterCallback](attachment);
        } else {
            D_8008FC54[attachment->leaveCallback](attachment);
        }
    }
    callback = attachment->updateCallback;
    if (callback != -1 && D_8008FC4C[callback](attachment) == 0) {
        effectNodeDestroy(attachment);
    }
}
extern void (*D_8008FC48[])(void *, void *);
extern void (*D_8008FC5C[])(s32);

void func_151D3130(Game1FFF60Attachment *attachment) {
    Game1FFF60Motion *node;
    void (*fn)(s32);

    fn = D_8008FC5C[attachment->kind];
    if (fn != 0) {
        fn((s32)attachment);
    }
    node = attachment->head;
    while (node != 0) {
        Game1FFF60Motion *next = node->next;
        if (node->endCallback != -1) {
            D_8008FC48[node->endCallback](node, &node->result);
        }
        node->state = 0;
        effectNodeDestroy(node);
        node = next;
    }
    actorRemoveEffectsByObject(attachment, attachment->source);
}
void func_151D3130(Game1FFF60Attachment *arg0);

void func_151D31F4(Game1FFF60Attachment *attachment) {
    func_151D3130(attachment);
    effectNodeDestroyDefault(attachment);
}
void func_151D3220(Game1FFF60Attachment *attachment) {
    func_151D3130(attachment);
    effectNodeFree(attachment);
}
extern void (*D_8008FC64[])(void *, void *, u8);
void func_151D33FC(void *, void *);

void func_151D324C(void *effect, void *payload, u8 code) {
    void (*callback)(void *, void *, u8);

    if (code == 0) {
        void *self = effect;

        func_151D33FC(self, payload);
    } else if (code == 0x2D) {
        if (*(s32 *)payload == *(s32 *)((u8 *)effect + 0x10)) {
            *(s32 *)((u8 *)effect + 0x10) = *(s32 *)((u8 *)payload + 4);
            *(u8 *)((u8 *)effect + 0x14) = *(u8 *)((u8 *)payload + 9);
        } else if (*(s32 *)((u8 *)payload + 4) == *(s32 *)((u8 *)effect + 0x10)) {
            *(s32 *)((u8 *)effect + 0x10) = *(s32 *)payload;
            *(u8 *)((u8 *)effect + 0x14) = *(u8 *)((u8 *)payload + 8);
        }
    }
    callback = D_8008FC64[*(u8 *)((u8 *)effect + 0x1D)];
    if (callback != 0) {
        callback(effect, payload, code);
    }
}
void motionLinkToParent(Game1FFF60Motion *motion) {
    Game1FFF60Attachment *parent;
    Game1FFF60Motion *head;

    parent = motion->parent;
    if (parent != 0) {
        motion->next = parent->head;
        head = parent->head;
        if (head != 0) {
            head->prev = motion;
        } else {
            parent->tail = motion;
        }
        motion->prev = 0;
        parent->head = motion;
        parent->count = parent->count + 1;
        motion->parent = parent;
    }
}

void motionUnlink(Game1FFF60Motion *motion) {
    Game1FFF60Attachment *parent;

    if (motion->parent != NULL) {
        parent = motion->parent;
        if (motion->prev != NULL) {
            motion->prev->next = motion->next;
        } else {
            parent->head = motion->next;
        }
        if (motion->next != NULL) {
            motion->next->prev = motion->prev;
        } else {
            parent->tail = motion->prev;
        }
        parent->count--;
    }
}

void func_151D33B8(Game1FFF60Attachment *attachment) {
    if (attachment->count > 0) {
        do {
            effectNodeDestroy(attachment->head);
        } while (attachment->count > 0);
    }
}

void func_151D33FC(void *effect, void *payload) {
    s32 source;
    s32 messageActor;
    u8 owner;
    u8 messageOwner;

    source = *(s32 *)((u8 *)effect + 0x10);
    messageActor = *(s32 *)payload;
    owner = *(u8 *)((u8 *)effect + 0x14);
    messageOwner = *(u8 *)((u8 *)payload + 4);
    if ((source == messageActor) || (owner == messageOwner)) {
        effectNodeDestroy(effect);
    }
}
extern void effectBroadcastMessage(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);
typedef struct {
    s32 value;
} Game1FFF60DispatchDescriptor;
extern Game1FFF60DispatchDescriptor D_800AB168;

void func_151D343C(s32 arg0, u8 arg1) {
    Game1FFF60DispatchDescriptor descriptor;

    descriptor = D_800AB168;
    effectBroadcastMessage(&descriptor.value, 1, arg0, arg1);
}
