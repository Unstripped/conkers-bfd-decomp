// func_1505DADC (src/game/game_83300.c): stage 6: full=21 text=21 reloc=0 shape=2; frame 0xF0 and every stack slot match (locals u8 priority,u8 result,u16 angle,f32 x,y,z,hSq,vertical,distance,s32 hit,s16 vertices[9],f32 hitX..hitDistance,bestDistance,u8 index,other; K&R u8 params; no excludeIndex local). Remaining: regalloc only: target s4=priority s5=lda actors s6=812 s7=excluded fp=result; mine s6/s5/s4/s8/s7 (adjsave priority 3.0 < lda/812 3.33), and 'multu s1,s6' vs 'move v0,zero; multu v0'. Permuter hint: (u32)index in the self-index compare and 'index*0x32C+(u8*)&actors' operand order.
s32 func_1505DADC(self, angleOut, pitch, excluded, range)
Game83300AimActor *self;
u16 *angleOut;
u8 pitch;
u8 excluded;
u8 range;
{
    u8 priority;
    u8 result;
    u16 angle;
    f32 x;
    f32 y;
    f32 z;
    f32 horizontalSquared;
    f32 vertical;
    f32 distance;
    s32 hit;
    s16 vertices[9];
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 hitDistance;
    f32 bestDistance;
    u8 index;
    Game83300AimActor *other;

    bestDistance = D_80099534;
    priority = 0;
    result = 0xFF;
    if (excluded == 0xFE) {
        bestDistance = D_80099538;
    }
    index = 0;
    do {
        other = (Game83300AimActor *)(index * 0x32C + (u8 *)&actors);
        if ((other->state != 0) && (other->active != 0) &&
            ((((s32)self - (s32)&actors) / 812) & 0xFF) != (u32)index &&
            (other->flags & 0x40) && (excluded != index) &&
            (other->enabled != 0)) {
            distance = func_1505DF10(self, index, (s16 *)&angle,
                                      &horizontalSquared, &vertical, 0);
            if ((distance < bestDistance) || ((other->priority == 0) && (priority != 0))) {
                if ((((s32)((u16)angle - self->heading) >> 8) +
                     range & 0xFF) < range * 2) {
                    if (((((func_1505A630(sqrtf(horizontalSquared), -vertical, 0) >> 8) &
                           0xFF) - pitch + 0x10) & 0xFF) < 0x20) {
                        y = self->y;
                        z = self->z;
                        x = self->x;
                        if ((func_150AC9C0(x, y + 80.0f, z, other->x - x,
                                             other->y - y, other->z - z, &hit,
                                             vertices, &hitX, &hitY, &hitZ, &hitDistance,
                                             0, 0, 0.0f) == 0) ||
                            (hitDistance *= hitDistance, !(hitDistance < distance))) {
                            priority = other->priority;
                            result = index;
                            bestDistance = distance;
                            *angleOut = angle;
                        }
                    }
                }
            }
        }
        index++;
    } while (index < 0x19);
    return result;
}
