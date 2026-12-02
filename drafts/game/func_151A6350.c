// func_151A6350 (src/game/game_1D3800.c): stage 6: full=9 text=9 reloc=0 shape=2 with 1 FAKE (deadsweep 'if (firstS && firstS) {}' after vertex[1].x; without it full=13; D8I lever pass, base 23821116). The FAKE fixes the registers (lastS a0, 0x7C0 a1, firstS renamed t3 by as1, as in the target). Remaining: (a) the 0x7C0 reglod must end its own node: as1probe try --insert 70:label (a block boundary right after 'li $5,1984' at the join $34) gives full=7 shape=0, so as1 then hoists it into the then-tail lh stall like the target; confirms D8A's rule (constant appearance in the then-tail join or earlier); do { main } while (0) is deleted by uopt (no change). (b) vertex[2] tail ring: backward FIFO reconstruction from the target names needs the queue before vertex[2].x = [9,11,8,12,13,14,15,24,25,10] (ours [9,11,12,10,13,14,15,24,25,8]): t2 (current) freed last in vertex[1] and t0 freed before vertex[1]'s x mfc1; no vertex[2] statement order (with <=1 hidden event) reproduces it (.scratch/D8I/v2perm.py exhaustive); early 'vertices = current + 1', a next pointer, 'current = vertices + 1' all worse (49-80 difflines). Next: a vertex[1] form where the stores use the addu temp (not a uopt current) and t0 dies early, plus a natural then-tail appearance of 0x7C0.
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
    if (firstS && firstS) {}  // FAKE: deadsweep dead statement (steers uopt; replace with natural C)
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
