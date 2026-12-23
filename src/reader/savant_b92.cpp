// build: /GS
// reader.obj, wpabu.obj and imeta.obj: front-end helpers, reconstructed one by one.
// The original objects were built with buffer security checks (IMetaIsConstructor
// has the cookie), so the whole file does.
// Types are declared as these functions see them; src/include has the full layouts.

struct tagSYMTAB;
struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
struct tagNODE;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TBT_6 = 6 };   // the base type the reader gives a string block
enum TyFEAlign { TFA_DEFAULT = 0 };

class Tuple;

class TupleType {
    unsigned bits;
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    friend Tuple *RdrStrParam(tagFUNC *, Tuple *, unsigned long, tagNODE *);
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    Tuple *prev;                                    // +0x18
    void *block;                                    // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { tagSYM *sym; int field_24; };            // +0x24
    int field_28;                                   // +0x28
    int field_2c;                                   // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    int field_38;                                   // +0x38
    int field_3c;                                   // +0x3c
    int field_40;                                   // +0x40
    int field_44;                                   // +0x44
    unsigned short intrinNum;                       // +0x48
    unsigned short field_4a;                         // +0x4a

    static Tuple *MakeUserAddr(tagSYMBOL *symbol);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t, InsertFn fn, Tuple *extra);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *InsertAfterLeaf(Tuple *instr, Tuple *after, Tuple *leaf);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a,
                            Tuple *b, unsigned int n, unsigned char cc);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3f];
    unsigned char storageFlags;                     // +0x3f
};
#pragma pack(pop)

struct tagSYM {
    int field_0;                                    // +0
    tagSYMBOL *symbol;                              // +4
    char field_8[0x28];
    unsigned char field_30;                         // +0x30
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // +0
    char field_4[0x14];
    tagSYMTAB *symbols;                             // +0x18
};

struct tagNODE {
    char field_0[0xc];
    unsigned short field_c;                         // +0xc
    char field_e[0x22];
    unsigned char field_30;                         // +0x30
};

tagSYMBOL *newnametab(tagSYMTAB *tab, unsigned a, unsigned long b, unsigned short c,
                     tagMEMPOOL pool, int d, unsigned long e, unsigned char f);

extern TupleType g_103ea4b0;

// Reads a string parameter of the front-end tree: makes a name-table symbol of the
// string's size, a user address for it, and an indirection off the operand's dst.
// @ 0x101abf60 open 94% frame: 4 bytes of stack padding (frame align pad) and the profile's cold block order
Tuple *RdrStrParam(tagFUNC *func, Tuple *t, unsigned long size, tagNODE *node)
{
    unsigned char flag;
    if (node->field_c & 0x2000)
        flag = node->field_30;
    else
        flag = 0;
    tagSYMBOL *sym = newnametab(func->symbols, 6, size, 1, MEMPOOL_0, 4, 0, flag);
    Tuple *use = Tuple::MakeUserAddr(sym);
    use->sym->symbol->storageFlags |= 0x80;
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, use, Tuple::InsertListAfter, t->prev);
    Tuple *copy = Tuple::Copy(tmp->dst, MEMPOOL_0);
    Tuple::InsertAfterLeaf(t, t->src, copy);
    Tuple *dst = t->dst;
    dst->type = g_103ea4b0;
    ((TupleType *)&size)->Init(TBT_6, (unsigned short)(size < 0x1000 ? size : 0), (TyFEAlign)(int)dst);
    Tuple *ind = Tuple::MakeIndir(0x4fe, *(TupleType *)&size, 0, 0, Tuple::Copy(t->dst, MEMPOOL_0), 0, 0,
                                 use->sym->field_30);
    Tuple::InsertListAfter(t, ind, 0);
    return ind;
}

extern __declspec(thread) int tls_123f4;

int WpaBUInstrHasNoAlivePtrResults(Tuple *t);
int WpaTupIsWvmNoAliasIntrinsicCall(Tuple *t, int a);

// Says whether an intrinsic call is one with no aliasing results: some intrinsics
// never alias, some unless the instruction still has an alive pointer result.
// @ 0x100cf840 open 83% layout: switch comparison order and the profile's cold block placement differ
int WpaTupIsNoAliasIntrinsicCall(Tuple *t, int a)
{
    if (t->kind != 0x12)
        return 0;
    switch (t->intrinNum) {
    case 0xac: case 0xad:
    case 0xa3: case 0xa4: case 0xa6: case 0x34b: case 0x34c: case 0x34e: case 0x35b: {
        int r = 1;
        if (a == 1 && !WpaBUInstrHasNoAlivePtrResults(t))
            r = 0;
        return r;
    }
    case 0xa7: case 0xa5: case 0xaa: case 0x34d: case 0x34f:
        return 1;
    default:
        if (tls_123f4 && WpaTupIsWvmNoAliasIntrinsicCall(t, a))
            return 1;
        return 0;
    }
}

// ---- imeta.obj ----

struct tagCILMETASCOPE;
struct MetaImport;

struct MetaImportVtable {
    void *slot_0[30];
    int (__stdcall *getMethodProps)(MetaImport *self, unsigned token, void *owner, unsigned short *name,
                                    unsigned long capacity, unsigned long *length, int flags,
                                    int signature, int size);                     // +0x78
    int (__stdcall *getMemberRefProps)(MetaImport *self, unsigned token, void *ptk, unsigned short *name,
                                       unsigned long capacity, unsigned long *length);  // +0x7c
    void *slot_20[35];
    int (__stdcall *getMethodSpecProps)(MetaImport *self, unsigned token, unsigned *out,
                                        void *signature, void *size);             // +0x10c
};

struct MetaImport {
    MetaImportVtable *vtable;                           // +0
};

struct tagCILMETASCOPE {
    char field_0[0x18];
    MetaImport *p18;                                    // +0x18
};

extern int g_103f9990;
extern const unsigned short *g_1001a874;
__declspec(noreturn) void __cdecl fatal(int, ...);
extern "C" int __cdecl wcscmp(const unsigned short *, const unsigned short *);
#pragma intrinsic(wcscmp)

// Says whether a metadata token names a constructor: resolves a MethodSpec to its
// method, reads the method's name and compares it with ".ctor".