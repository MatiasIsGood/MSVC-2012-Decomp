class Tuple { public: char pad[0x38]; };

struct tagBLOCK {
    void *field_0;
    tagBLOCK *field_4;
    tagBLOCK *field_8;
    char pad_c[0xc];
    unsigned field_18;
    Tuple *field_1c;
    Tuple *field_20;
};

Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block);

// @ 0x10191de0 forced 0,2,6,3,4,8,10,11,5,9,1,7
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block)
{
    if (PpSsaDefInRange(block->field_1c, block->field_20, t))
        return 0;
    unsigned flag = 0x100000;
    block->field_18 |= flag;
    for (tagBLOCK *p = block->field_8; p; p = p->field_4) {
        tagBLOCK *child = p->field_8;
        if (child->field_18 & flag)
            continue;
        if (PpCanPropagateForwardStep(t, child))
            continue;
        return 0;
    }
    return 1;
}
