// func_1519D454 (src/game/game_1CA420.c): stage 6: full=4 text=4 reloc=0 shape=4; frame 0xF8, regs and schedule match except the &data->transformed spill temp (target sw v0,0x6c / lw t4,0x6c; ours 0x68 because the inline ternary's cfe temp sits at 0x6C) and the post-randomU32 reload of stepX (target lwc1 f18,0x64 after addu t2). Target has an extra unused spill slot at 0x68 between previous and stepX; named spawnFlags / reused index or initialized put previous at 0x6C but drop that slot (stepX 0x68) and move 'move v0,zero' to the block start. Steers: do {} while (0) FAKE (uopt block boundary w/o as1 label), block-scoped u32 random in do-body (Q1775 bc1t;nop + addu order), block scope {dx,dy,dz} at bottom (keeps li s3 first for bc1fl fill), embedded (currentX = arg0->current.x) for load order.
s32 func_1519D454(Game1CA420Trail *arg0) {
    Game1CA420TrailData *data;
    Game1CA420Particle *particles;
    s32 initialized;
    f32 oldX;
    f32 oldZ;
    struct {
        Game1CA420TrailOwner *actor;
        u8 generation;
        u8 pad5[3];
        s32 value;
    } link;
    void *effect;
    s32 index;
    f32 time;
    f32 stepTime;
    Vec3f delta;
    f32 angleDelta;
    Vec3f position;
    f32 inverse;
    f32 currentX;
    f32 angle;
    Game1CA420Particle *particle;
    f32 stepX;
    Vec3f velocity;
    f32 stepY;
    f32 stepZ;
    f32 stepAngle;

    data = arg0->data;
    particles = arg0->particles;
    if (data->owner->active == 0) {
        return 0;
    }
    if (data->owner->generation != data->generation) {
        return 0;
    }
    initialized = 0;
    if (!(arg0->flags & 4)) {
        if (func_1519E304((struct Game1CA420Transform *)data, &arg0->current.x,
                          0.0f, 0.0f, 0.0f, 1.0f) != 0) {
            initialized = 1;
            data->transformed = arg0->current;
            arg0->flags |= 4;
        } else {
            return 1;
        }
    }
    currentX = arg0->current.x;
    oldX = currentX;
    oldZ = arg0->current.z;
    if (initialized == 0 &&
        func_1519E304((struct Game1CA420Transform *)data, &arg0->current.x,
                      currentX, arg0->current.y, arg0->current.z, data->field3C) == 0) {
        func_1519CFA0((Game1CA420Actor *)arg0);
        link.actor = data->owner;
        link.generation = data->owner->generation;
        link.value = data->field4C;
        effect = effectTimedCreateNoDraw(arg0->lifetime, -1, 8, (arg0->flags & 1) ? 1 : 0, 2, 0xC, 0xFF, 0);
        if (effect != 0) {
            func_10022EC0((u8 *)effect + 0x28, &link, sizeof(link));
            if (effectListFindByObject(data->owner->links, arg0, 0) != 0) {
                actorAddEffect((s32)effect, (s32)data->owner, 0x11);
            }
        }
        return 1;
    }
    data->field2C += data->field28 * frameDelta;
    if (data->field2C > 1.0f) {
        inverse = 1.0f / data->field2C;
        time = data->field20 + frameDelta;
        position = data->transformed;
        stepTime = time * inverse;
        angle = data->field38 + data->field34 * time;
        delta.x = (currentX = arg0->current.x) - data->transformed.x;
        delta.y = arg0->current.y - data->transformed.y;
        delta.z = arg0->current.z - data->transformed.z;
        angleDelta = data->field38 - angle;
        do {} while (0); // FAKE: uopt block boundary so frameDeltaInverse and stepX colour like the target (no as1 label)
        velocity.x = (currentX - oldX) * frameDeltaInverse;
        velocity.y = 0.0f;
        velocity.z = (arg0->current.z - oldZ) * frameDeltaInverse;
        stepX = delta.x * inverse;
        stepY = delta.y * inverse;
        stepZ = delta.z * inverse;
        stepAngle = angleDelta * inverse;
        do {
            u32 random;

            particle = &particles[arg0->tail];
            particle->position.x = position.x;
            particle->position.y = position.y;
            particle->position.z = position.z;
            particle->velocity = velocity;
            particle->shade = data->pad7;
            particle->angle = angle;
            particle->fade = data->field42;
            particle->delay = data->field44;
            random = randomU32();
            data->pad7 = data->pad7 + data->field48 + random % (data->field4A + 1);
            particle->active = 0xFF;
            particle->velocity.y += data->field24 * time;
            particle->position.x += particle->velocity.x * time;
            particle->position.y += particle->velocity.y * time;
            particle->position.z += particle->velocity.z * time;
            time -= stepTime;
            arg0->tail++;
            if (arg0->tail == arg0->capacity) {
                arg0->tail = 0;
            }
            arg0->count++;
            if (arg0->tail == arg0->head) {
                arg0->head++;
                if (arg0->head == arg0->capacity) {
                    arg0->head = 0;
                }
                arg0->count--;
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            angle += stepAngle;
            data->field2C -= 1.0f;
        } while (data->field2C > 1.0f);
        data->transformed = position;
        data->field20 = time;
    }
    {
        f32 dx;
        f32 dy;
        f32 dz;

        index = arg0->tail;
        dx = data->owner->position.x - data->origin.x;
        dy = data->owner->position.y - data->origin.y;
        dz = data->owner->position.z - data->origin.z;
        while (index != arg0->head) {
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            particle = &particles[index];
            particle->position.x += dx;
            particle->position.y += dy;
            particle->position.z += dz;
        }
    }
    data->origin.x = data->owner->position.x;
    data->origin.y = data->owner->position.y;
    data->origin.z = data->owner->position.z;
    return 1;
}
