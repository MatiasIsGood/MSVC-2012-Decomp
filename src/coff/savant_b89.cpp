// Functions of batch 89: coff.obj, misc.obj and dbg.obj.

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

extern int tls_index;                       // __tls_index: slot index into the thread-local array
extern "C" unsigned long __readfsdword(unsigned long offset);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// ---- coff.obj ----

struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagCILMETASCOPE { char field_0[0x34]; };
struct tagSYMBOL;

struct tagILMAP {
    char *cursor;
    char *start;
    unsigned size;
};

struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;      // 0x254
    tagOBJMAPLIST *objects;      // 0x258
    char field_25c[0x3c];
    tagILMAP map;               // 0x298
    char field_2a4[0x44];
    tagSYMBOL *field_2e8;        // 0x2e8
    char field_2ec[8];
    tagCILMETASCOPE scope;      // 0x2f4
};

struct tagMetaScope {
    char pad_0[0x850];
    tagMOD *module;             // 0x850
};

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
extern unsigned short g_100163f4[];

tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void ilmap_open(unsigned short *, unsigned short *, tagILMAP *);
void ilmap_close(tagILMAP *);
void IMetaInit();
void IMetaOpenScope(tagCILMETASCOPE *, void *, unsigned);

// Opens the metadata scope of the module from the IL map, for LTCG or for a
// normal object, and closes it again when not linking.
// TLS is reached the way the original does: fs:[0x2c] -> tls_index slot -> block base
// (__declspec(thread) would emit fs:[0] instead, see lur/lurdefpulled.cpp).
// @ 0x1013de10 open 71% regalloc: TLS array and index sit in edi/ebx where the original has ebx/edi, the Basename load follows ModGetILMap instead of preceding it, and the aligned frame (and esp,-8 with a 4-byte padding slot) is not there
void CoffOpenMetaData()
{
    void **tls_array = (void **)__readfsdword(0x2c);
    int index = tls_index;
    if (!Ltcg.value) {
        tagMetaScope *tls = (tagMetaScope *)tls_array[index];
        unsigned short *name = Basename.value;
        tagILMAP *map = ModGetILMap(&tls->module->map, tls->module->files, tls->module->objects, 5);
        ilmap_open(name, g_100163f4, map);
    }
    IMetaInit();
    tagMetaScope *tls = (tagMetaScope *)tls_array[index];
    IMetaOpenScope(&tls->module->scope,
                   ModGetILMap(&tls->module->map, tls->module->files, tls->module->objects, 5)->start,
                   ModGetILMap(&tls->module->map, tls->module->files, tls->module->objects, 5)->size);
    if (!Ltcg.value)
        ilmap_close(ModGetILMap(&tls->module->map, tls->module->files, tls->module->objects, 5));
}

// ---- misc.obj ----

struct tagSYM {
    char pad_0[0x18];
    class Tuple *field_18;      // 0x18
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum tagMEMPOOL { Pool0 = 0 };

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    int field_1c;               // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { int field_24; tagSYM *sym; };  // 0x24

    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (*insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (*fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
};

Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
void RdrSetUnionAccess(Tuple *);

// The mask of the operand kinds that name a symbol (1 and 2). Keeping it in a
// local before testing it gives the original's `and eax, 6`.
static __forceinline int IsSymRef(Tuple *leaf)
{
    int isRef = (1 << leaf->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

// Adjusts a C++ expression of the reader: either folds the union access flag
// through the symbol chain, or rebuilds the expression with the conversions.