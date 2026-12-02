// func_151A6350 (src/game/game_1D3800.c): stage 6: full=13 text=13 reloc=0 shape=2 (D8A re-check, base fe06c7c9; D7N draft unchanged). DERIVED (uoptreg2 split/updatelivran + uoptcopy find_replacements): the 0x7C0 reglod lands at the start of the first block whose live unit holds an appearance; a split piece can only gain a reglod in an appearance-free block via updatelivran's reaching-bb units, i.e. when the constant ALSO appears in an earlier block (range split at the fresh-arm calls leaves the post-call piece starting at the then-tail join). A constant assignment (edge = 0x7C0, s16/s32/u16 tried) is always propagated and leaves no appearance. Next: look for a second natural 0x7C0 (or same-type constant) use before the fresh-if (e.g. template t values written in the fresh arm), which would split the range at the memcpy calls and put li a1,0x7C0 in the then-tail as in the target; (b) registers follow from (a); (c) one vertex[2] t-ring rotation.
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
    lastS = owner->textureStart + owner->textureLength;
    offsetZ = cameraAngleSine[arg1] * owner->scale;
    offsetX = cameraAngleCosine[arg1] * owner->scale;
    vertices->x = owner->x + offsetX;
    vertices->y = owner->y;
    vertices->z = owner->z - offsetZ;
    vertices->s = firstS;
    vertices->t = 0x7C0;
    vertices->alpha = owner->alpha;
    vertices->flag = 0;
    current = ++vertices;
    current->x = owner->x - offsetX;
    current->y = owner->y;
    current->z = owner->z + offsetZ;
    current->t = 0;
    current->s = firstS;
    current->alpha = owner->alpha;
    current->flag = 0;
    vertices = current + 1;
    vertices->x = owner->x - offsetX;
    vertices->y = owner->y + owner->height;
    vertices->z = owner->z + offsetZ;
    vertices->s = lastS;
    vertices->t = 0;
    vertices->alpha = 0;
    vertices->flag = 0;
    current = ++vertices;
    current->x = owner->x + offsetX;
    current->y = owner->y + owner->height;
    current->z = owner->z - offsetZ;
    current->t = 0x7C0;
    current->alpha = 0;
    current->flag = 0;
    current->s = lastS;
    return result;
}
