// build: ltcg /Ob1
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x2c];
    unsigned char kind, field_35, flags36;
    char field_37[8];
    unsigned char storageFlags;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base, *next;
    char field_14[12];
    int number;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[10];
    Tuple *prev;
    char field_1c[6];
    unsigned short symbolTag;
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    static void SetSymbolTag(Tuple *, tagSYM *);
    static Tuple *ReassociateSymbolTagSearchBackward(Tuple *, tagSYM *, tagSYM *);
    static Tuple *SetSymbolTagAcrossAssignsInBlock(Tuple *, tagSYM *);
};
int MscIsTupCopy(Tuple *, int);

// The tag store preserves ecx for the copy test.
__declspec(noinline) void Tuple::SetSymbolTag(Tuple *t, tagSYM *tag)
{
    int number = tag->number;
    if (number > 65535)
        number = 65535;
    t->symbolTag = (unsigned short)number;
}

// @ 0x10189800 forced 0,2,4,5,6,7,8,10,11,13,9~,1,3,12; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
Tuple *Tuple::SetSymbolTagAcrossAssignsInBlock(Tuple *t, tagSYM *tag)
{
    if (!(t->flags & 1))
        return 0;
    SetSymbolTag(t, tag);
    if (t->opcode == 0x510 || MscIsTupCopy(t, 0)) {
        Tuple *src = t->src;
        if ((1u << src->kind) & 6) {
            tagSYM *sym = src->sym;
            tagSYM *base = sym->base;
            if (!base->next) {
                tagSYMBOL *symbol = base->symbol;
                if (!symbol || (symbol->kind == 1 && (symbol->storageFlags & 0xe) == 2 && !symbol->name) ||
                    !(sym->symbol->flags36 & 8))
                    return ReassociateSymbolTagSearchBackward(t->prev, sym, tag);
            }
        }
    }
    return t;
}
