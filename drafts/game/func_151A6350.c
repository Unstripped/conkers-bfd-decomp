// func_151A6350 (src/game/game_1D3800.c): stage 6: full=61 text=61 reloc=0 shape=7 (D7I, base 0144d7ad). Frame 0x50 matches: 7 named words = vertices, result, offsetZ, offsetX, s16 firstS+lastS packed in one word, current, u8 fresh last (0x37); arg1 is s16 (lh 0x56); if (vertices != 0) {copies} else return 0; (uopt hoists arg1*4 and 0x7C0 into the then-block); next pointer for vertex 2 is 'vertices = current + 1' (store forwarded, no variable). Two permuter passes (600s each) gave: firstS assigned before offsetZ (texture f0/scale f2 fixed) and vertex[3].z store right after .y. Remaining regalloc: target keeps the sine/cos table loads in f16/f18 (coloured, ours ring f6/f8), lastS a0/edge a1 (ours a1/a2), vertex[1] pointer t2 and vertex[3] pointer t5 (ours one 'current' in v0), and vertex[1] .t/.s stores scheduled early in ours. Next: uopt_trace why sine/cos become candidates in the target (two uses? a sine/cos variable sharing a frame word?), split current into two pointer variables.
Game1D3800Vertex *func_151A6350(Game1D3800Owner *owner, s16 arg1) {
    Game1D3800Vertex *vertices;
    Game1D3800Vertex *result;
    f32 offsetZ;
    f32 offsetX;
    s16 firstS;
    s16 lastS;
    Game1D3800Vertex *current;
    u8 fresh;

    doubleBufferAcquire(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh) {
            func_10022EC0(owner->buffers[arg1], owner->template, 0x40);
            func_10022EC0(owner->buffers[arg1] + 4, owner->template, 0x40);
        }
    } else {
        return NULL;
    }
    firstS = owner->textureStart;
    offsetZ = cameraAngleSine[arg1] * owner->scale;
    offsetX = cameraAngleCosine[arg1] * owner->scale;
    lastS = owner->textureStart + owner->textureLength;
    vertices->x = owner->x + offsetX;
    vertices->y = owner->y;
    vertices->z = owner->z - offsetZ;
    vertices->s = firstS;
    vertices->t = 0x7C0;
    vertices->alpha = owner->alpha;
    vertices->flag = 0;
    current = vertices + 1;
    vertices = current;
    current->x = owner->x - offsetX;
    current->y = owner->y;
    current->t = 0;
    current->s = firstS;
    current->z = owner->z + offsetZ;
    current->flag = 0;
    current->alpha = owner->alpha;
    vertices = current + 1;
    vertices->x = owner->x - offsetX;
    vertices->y = owner->y + owner->height;
    vertices->z = owner->z + offsetZ;
    vertices->s = lastS;
    vertices->t = 0;
    vertices->alpha = 0;
    vertices->flag = 0;
    current = vertices + 1;
    vertices = current;
    current->x = owner->x + offsetX;
    current->y = owner->y + owner->height;
    current->z = owner->z - offsetZ;
    current->t = 0x7C0;
    current->alpha = 0;
    current->flag = 0;
    current->s = lastS;
    return result;
}
