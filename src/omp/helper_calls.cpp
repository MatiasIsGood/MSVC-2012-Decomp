// build: ltcg /Ob1
// OpenMP lowering: the functions that call the runtime library through OmpLibHelper.
#include <string.h>

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagSYMBOL {
    char field_0[4];
    char *name;
    char field_8[0x2d];
    unsigned char field_35;
};
struct tagSYM {
    TupleType type;
    char field_4[4];
    unsigned char storage;
    char field_9[2];
    unsigned char flags;
    char field_c[12];
    Tuple *def; // the tuple that computes it
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union {
        struct { tagSYM *locals; int field_2c; };
        __int64 value;
    };
    Tuple *src;
    Tuple *dst;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int flags);
    static void RemoveSrc(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *t, Tuple *leaf);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *MakeDataAddr(unsigned long opcode, tagSYM *sym);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char,
                           void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long, Tuple *, unsigned char);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *,
                                 void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};
struct SymList { tagSYM *next; };
struct tagBLKNEST {
    char field_0[0x10];
    Tuple *first, *last;
};
enum tagMEMPOOL { PoolZero };
enum OMPHELPER_ENUM { StaticEnd = 11, Static32, Static64 };
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *newlabel();
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM, unsigned long);
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
void OmpAddSymAddrArg(Tuple *, tagSYM *);
void OmpAddSymArg(Tuple *, tagSYM *);
void OmpAddIntConstArg(Tuple *, TupleType, __int64);
Tuple *OmpMakeInnerLoopAssume(unsigned char, tagSYM *, tagSYM *);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
extern __declspec(thread) tagSYM *tls_108c0;
extern __declspec(thread) int tls_dcf4;
// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0xdc98];
    TupleType addressType;
};
extern __declspec(thread) char tls_8[];
extern int FWvmSafe;

struct tagOMPHELPER {
    const char *name;
    const char *managedName;
    unsigned char fenced; // the call stands between two memory fences
    unsigned char isMetadata;
    char field_a[14];
};
extern const tagOMPHELPER OmpHelperArray[];
extern const unsigned long SymExtractOpcode[];
extern const OMPHELPER_ENUM g_1001cc68[][2];    // atomic update of a float: by operator, double
extern const OMPHELPER_ENUM g_1001cb48[][2][4]; // of an integer: by operator, unsigned, log2 of the size
extern volatile long g_103e81d8;               // numbers the call symbols
extern TupleType g_103e81e0;

// The kind of a reduction or an atomic update: its size and base type in the low byte, the operator above.
static __forceinline unsigned KindOf(Tuple *t)
{
    __assume(t != 0);
    return (unsigned)t->value;
}

static __forceinline int Log2(unsigned size)
{
    int log2 = 0;
    while (size >>= 1)
        ++log2;
    return log2;
}

// Stand-ins for the rest of the program: a callee with doubles in a loop and callers that are all aligned make the link
// keep the stack 8-byte aligned at the nested calls, the original's `push ecx` (src/emit/text_variants.cpp).
extern double Weight, Total;
tagSYMBOL *FindHelper(OMPHELPER_ENUM, unsigned long);
Tuple *MakeAddress(tagSYMBOL *);

__declspec(noinline) tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM helper, unsigned long kind)
{
    volatile double total = 0;
    for (unsigned long i = 0; i < kind; ++i)
        total += Weight;
    Total = total;
    return FindHelper(helper, kind);
}

__declspec(noinline) Tuple *Tuple::MakeUserAddr(tagSYMBOL *sym)
{
    volatile double total = 0;
    for (char *p = sym->name; *p; ++p)
        total += Weight;
    Total = total;
    return MakeAddress(sym);
}

// @ 0x101d7c20 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
Tuple *OmpDoAtomic(Tuple *t)
{
    Tuple *next = t->next;
    Tuple *leaf = t->src;
    Tuple *def = leaf->sym->def;
    unsigned kind = KindOf(def->src);
    Tuple::RemoveSrc(t, leaf);
    Tuple::Remove(def, 0);
    unsigned base = kind & 0x60;
    int op = kind & 0xf00;
    unsigned size = kind & 0x1f;
    OMPHELPER_ENUM helper;
    if (base == 0x40) {
        helper = g_1001cc68[op >> 8][size == 8];
    } else {
        int isUnsigned = base == 0x20;
        helper = g_1001cb48[op >> 8][isUnsigned][Log2(size)];
    }
    Tuple::ChangeToCall(t, 0x545, Tuple::MakeUserAddr(OmpLibHelper(helper, 0)), 0);
    return next;
}

// @ 0x101d8b30 forced speed off
Tuple *OmpDoReduction(Tuple *t)
{
    OMPHELPER_ENUM helper;
    unsigned kind = (unsigned)t->src->sym->def->src->value;
    __assume(kind != 0);
    switch ((unsigned char)kind) {
    case 1: helper = (OMPHELPER_ENUM)0x16; break;
    case 2: helper = (OMPHELPER_ENUM)0x17; break;
    case 4: helper = (OMPHELPER_ENUM)0x18; break;
    case 8: helper = (OMPHELPER_ENUM)0x19; break;
    case 0x21: helper = (OMPHELPER_ENUM)0x1a; break;
    case 0x22: helper = (OMPHELPER_ENUM)0x1b; break;
    case 0x24: helper = (OMPHELPER_ENUM)0x1c; break;
    case 0x28: helper = (OMPHELPER_ENUM)0x1d; break;
    case 0x44: helper = (OMPHELPER_ENUM)0x1e; break;
    case 0x48: helper = (OMPHELPER_ENUM)0x1f; break;
    default: __assume(0);
    }
    return Tuple::ChangeToCall(t, 0x545, Tuple::MakeUserAddr(OmpLibHelper(helper, 0)), 0);
}

// @ 0x101d9890 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM helper, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where)
{
    Tuple *call = Tuple::MakeCall(0x545, g_103e81e0, 0, Tuple::MakeUserAddr(OmpLibHelper(helper, 0)), 0, insert, where);
    if (OmpHelperArray[helper].fenced) {
        Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x218, Tuple::InsertBefore, call);
        Tuple::MakeIntrinsic(0ul, g_103e81e0, 0, 0, 0, 0, 0, 0x5f9, Tuple::InsertAfter, call);
    }
    return call;
}

void LowerAll(Tuple **tuples, OMPHELPER_ENUM helper, void (__fastcall *insert)(Tuple *, Tuple *))
{
    volatile double weight = Weight, total = Total;
    Total = weight + total;
    for (; *tuples; ++tuples) {
        OmpLibHelper(helper, (unsigned long)insert);
        OmpDoReduction(*tuples);
        OmpDoAtomic(*tuples);
        OmpMakeHelperCall(helper, insert, *tuples);
    }
}
extern void (*const LowerAllPointer)(Tuple **, OMPHELPER_ENUM, void (__fastcall *)(Tuple *, Tuple *)) = LowerAll;
