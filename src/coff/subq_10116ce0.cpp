// @ 0x10116ce0 open 68%
// get_assocseg from coff.obj: returns the associated segment record for a symbol pair, making an
// entry in func->field_3c's list when needed. The 2005 compiler has the same function by name.
struct tagFUNC;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *field_c;      // +0xc
    char field_10[0x10];
    unsigned flags;         // +0x20
    char field_24[0x10];
    unsigned char kind;     // +0x34
    char field_35[0x17];
    unsigned char field_4c; // +0x4c
};
#pragma pack(pop)
struct tagFUNC {
    char field_0[0x3c];
    struct AssocSeg *field_3c;
};
struct AssocSeg {
    AssocSeg *next;
    tagSYMBOL *sym;
    tagSYMBOL *seg;
};

tagSYMBOL *new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
void *getmem(unsigned pool, unsigned size);

tagSYMBOL *__fastcall get_assocseg(tagSYMBOL *a, tagSYMBOL *b, tagFUNC *func)
{
    unsigned char bl = b->kind;
    tagSYMBOL *edi = b;
    tagSYMBOL *esi;
    if (bl != 9)
        edi = b->field_c;
    esi = a->field_c;
    if (a->kind == 4) {
        int cls = (signed char)edi->field_4c;
        if (bl != 9 && (b->field_35[0xa] & 0xe) != 0xe) {
            if (cls == 0x12 || cls == 1 || (cls >= 3 && cls <= 5) || cls == 0xb)
                return new_assocseg(esi, edi, 5);
        }
    }
    AssocSeg *p = func->field_3c;
    if (p != 0) {
        if (p->sym == edi)
            return p->seg;
    }
    AssocSeg *n = (AssocSeg *)getmem(0xc, 0);
    n->sym = edi;
    n->seg = new_assocseg(esi, edi, 5);
    n->next = func->field_3c;
    func->field_3c = n;
    return n->seg;
}
