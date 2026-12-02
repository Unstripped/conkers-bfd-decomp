// func_151A6350 (src/game/game_1D3800.c): stage 6: full=13 text=13 reloc=0 shape=2 (D7N, base db0ba63f; was 61). Fixes: (1) ugen FP ring (Q1710): f16/f18 are ring temps in the target (they recur later), handed out round-robin in emission order, so lastS = textureStart + textureLength is computed BEFORE offsetZ/offsetX (four FP temps f4-f10 precede the table loads; one reorder fixed every FP register); (2) current = ++vertices; (permuter hint, natural C) makes the vertex[1]/[3] pointer the stored expression in ring temps t2/t5 instead of a coloured current; (3) vertex[1] statement order x, y, z, t, s, alpha, flag (as1 puts t/s in the z-load delay and flag in the alpha lbu delay). Remaining: (a) the 0x7C0 constant is loaded in the fresh-join node in the target (li a1 before the b; ours in the main block) - a constant's range starts at its first appearance and an edge variable assigned 0x7C0 in the join is copy-propagated away (find_replacements never refuses a constant assignment), so the join needs a real appearance; (b) registers lastS a0 / 0x7C0 a1 (ours a1/a2): deadsweep found the FAKE dead read 'if (current && current) {}' after current->x (full=9) that fixes both (firstS then stops taking a0); (c) one vertex[2] t-ring rotation at 0x210-0x234 (t2/t1/t3/t0/t4 vs t0/t1/t3/t4/t2). Rejected: sine/cosine locals (frame +8), two-statement offset forms, vertices = ++current (66).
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
