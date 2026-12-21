// msil.obj: MSIL branches, RVA mapping and stack copying.
struct tagLABELOFFSETLIST;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    char pad[0x20];

    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

struct tagCILMETASCOPE {
    void *field_0;
    void *field_4;
    void *field_8;
};
struct tagLABELOFFSETLIST;
struct RVAMapStruct {
    int field_0;
    unsigned rva;
    char rest[0x18];
};
struct ImageSectionHeader {
    int field_0[3];
    unsigned field_c;
    int field_10;
    unsigned virtAddr;
};

extern RVAMapStruct *g_103fa16c;
extern int g_103fa170;
extern int tls_index;

Tuple *__fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
int __fastcall MSILRvaToSection(void *, void *, void *, unsigned, void **);

typedef void (__fastcall *PFN)(Tuple *, Tuple *);

// @ 0x101fda40 forced 0,1,2,5,6,3,4; counts entry=1000 bi@1.0=0:0:0 fill; speed off; reg t163 edi; reg i esi; reg found edx; reg best ecx
RVAMapStruct *__fastcall MSILGetRvaMapElem(unsigned long rva)
{
    RVAMapStruct *base = g_103fa16c;
    unsigned best = 0;
    int found = -1, i = 0;
    for (; i < g_103fa170; ++i) {
        volatile RVAMapStruct &entry = base[i]; // Both comparisons read the table directly.
        if (entry.rva <= rva && entry.rva > best) {
            best = entry.rva;
            found = i;
        }
    }
    return base + found;
}

// @ 0x101fa400 exact
void __fastcall MSILBranch(Tuple *t, Tuple *where, unsigned off, tagLABELOFFSETLIST *list)
{
    unsigned saved = *(unsigned *)((char *)t + 0x28);
    Tuple::Free(t);
    Tuple *label = MSILGetTargetLabel(list, off + saved);
    Tuple::MakeBranch(0x547, 0, label, 0, 0, (PFN)&Tuple::InsertBefore, where);
}

// @ 0x102009a0 open schedule: the build moves scope into esi later and pushes that instead of the incoming ecx
void *__fastcall MSILRvaToVa(tagCILMETASCOPE *scope, unsigned long rva)
{
    tagCILMETASCOPE *s = scope;
    ImageSectionHeader *section;
    if (MSILRvaToSection(s->field_8, s->field_4, scope, rva, (void **)&section) < 0)
        return 0;
    return (char *)s->field_0 + (section->virtAddr - section->field_c) + rva;
}

// @ 0x101fc760 exact
Tuple *__fastcall MSILCopyStack(Tuple *list)
{
    Tuple *first;
    if (list) {
        first = Tuple::Copy(list, MEMPOOL_DEFAULT);
        Tuple *cur = first;
        for (Tuple *p = list->prev; p; p = p->prev) {
            Tuple *c = Tuple::Copy(p, MEMPOOL_DEFAULT);
            cur->prev = c;
            cur = c;
        }
    } else {
        first = 0;
    }
    return first;
}
