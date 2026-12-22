// globdf.obj: finding the start block of a loop.

struct tagBLOCK {
    tagBLOCK *next;               // 0
    tagBLOCK *field_4;            // 4
    char pad_08[4];               // 0x8..0xb
    tagBLOCK *field_c;            // 0xc
    char pad_10[0xa8];            // 0x10..0xb7  (field_b8 must land at offset 0xb8 to match the original's disp32)
    int field_b8;                 // 0xb8
};

tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *block);

// @ 0x1018a190 open 90% regalloc: depth allocated to ebx instead of edx (push ebx/pop ebx); 97 bytes vs original 82
tagBLOCK *GdfFindStartOfLoop(tagBLOCK *start)
{
    tagBLOCK *best = FgFindBackArcDest(start);
    tagBLOCK *b = start;
    tagBLOCK *p = b;
    int depth = b->field_b8;

    while (p->field_c->field_b8 > depth) {
        p = p->next;
        if (!p) {
            b = b->field_4;         // end of the p chain: advance the outer block
            if (b == best)
                return best;        // back at the best block: done
            p = b->field_c;
            if (!p)
                break;              // no field_c: candidate check
            depth = b->field_b8;
        }
    }

    tagBLOCK *cand = FgFindBackArcDest(b);
    if (cand->field_b8 < best->field_b8)
        best = cand;
    return best;
}
