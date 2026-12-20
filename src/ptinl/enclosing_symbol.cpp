struct tagBV;
struct tagSYM {
    char field_0[0xc];
    tagSYM *root;
    tagSYM *next;
    char field_14[0xc];
    unsigned long number;
    int size;
    int offset;
    int end() const { return offset + size; }
};
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10180cf0 open 96% frame: layout 0,2,3,11,12,13,16,17,18,4,5,6,1/7,8,14,9,10,15 lacks one push ecx; padding moves the EBX/ESI saves too early.
tagSYM *PtInlGetEnclosingSym(tagBV *bits, tagSYM *sym)
{
    if (SbvTestBit(bits, sym->number))
        return sym;
    for (tagSYM *p = sym->root; p; p = p->next) {
        if (sym == p)
            continue;
        int offset = sym->offset;
        if (offset <= p->offset && offset + sym->size >= p->end())
            continue;
        if (SbvTestBit(bits, p->number)) {
            if (p->offset <= offset && p->end() >= offset + sym->size)
                return p;
            if (offset < p->end() && p->offset < offset + sym->size)
                return sym->root;
        }
    }
    return sym;
}
