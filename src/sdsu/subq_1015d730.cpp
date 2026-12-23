// @ 0x1015d730 open 82%
// sdsu.obj: give t's result a home of its own so the tree edge to its single use is cut.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[2];
    unsigned char fl7;              // 0x0b
    char field_c[0xc];
    Tuple *def;                     // 0x18
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    tagSYM *sym;                    // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUserVar(tagSYM *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
};

tagSYM *__fastcall SymMakeEquiv(tagSYM *, unsigned long, TupleType, long);
void *__fastcall newnametab(void *, int, int, int, int, int, int, int);

struct tagFUNC {
    char field_0[0x18];
    void *symtab;                   // 0x18
};

struct ThreadState {
    char field_0[0xdcd0];
    tagFUNC *func;                  // 0xdcd0
};
extern __declspec(thread) ThreadState tls_0;

void __fastcall SduHoistTuple(Tuple *t)
{
    Tuple *dl = t->dst;
    TupleType ty = t->type;
    unsigned classType = (ty.bits >> 12) & 0x1f;
    Tuple *nl;
    Tuple *user;
    Tuple *useLeaf;
    tagSYM *s;

    if (classType == 6 || classType == 7)
        nl = Tuple::MakeUserVar((tagSYM *)newnametab(tls_0.func->symtab, 6, ty.bits & 0xfff, 1, 0, 4,
                                                     0, 0));
    else {
        nl = Tuple::MakeTmpVar(dl->type);
        s = nl->sym;
        s->fl7 |= 4;
    }
    user = Tuple::FindUse(t, &useLeaf);
    Tuple::ReplaceDst(t, dl, nl);
    nl = Tuple::UseLeaf(nl);
    if (useLeaf) {
        nl->sym = SymMakeEquiv(nl->sym, useLeaf->type.bits & 0xfff, useLeaf->type, 0);
        nl->type = useLeaf->type;
        if (user == 0) {
            Tuple::InsertBefore(useLeaf, nl);
            Tuple::Unlink(useLeaf);
            Tuple::Free(useLeaf);
        } else {
            Tuple::ReplaceSrc(user, useLeaf, nl);
        }
    }
}
