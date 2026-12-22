// globdf.obj: finding the start block of a loop.

struct tagBLOCK {
    tagBLOCK *next;               // 0
    tagBLOCK *field_4;            // 4
    void *field_c;                // 0xc
    int field_b8;                 // 0xb8
};

tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *block);

// Superseded by src/globdf/loopstart.cpp (open 90%).
tagBLOCK *GdfFindStartOfLoop(tagBLOCK *start)
{
    tagBLOCK *best = FgFindBackArcDest(start);
    for (tagBLOCK *b = start; b && b != best; b = b->field_4) {
        if (!b->field_c)
            continue;
        int depth = *(int *)((char *)b->field_c + 0xb8);
        for (tagBLOCK *p = b; p; p = p->next) {
            if (!p->field_c || *(int *)((char *)p->field_c + 0xb8) <= depth)
                break;
        }
        tagBLOCK *candidate = FgFindBackArcDest(b);
        if (*(int *)((char *)candidate + 0xb8) < *(int *)((char *)best + 0xb8))
            best = candidate;
    }
    return best;
}
