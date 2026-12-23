// Functions of wpautl.obj, emit.obj and imeta.obj (batch 183).
#include <intrin.h>

struct tagSYMBOL;
struct s_realt;

class TupleType {
public:
    unsigned bits;                                  // 0x00
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];                                // 0x0d
    TupleType type;                                 // 0x10
    char field_14[0x10];                            // 0x14
    union {
        int field_24;                               // 0x24
        struct tagSYM *sym;
    };
    char field_28[8];                              // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, s_realt *r);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                               void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void InsertAfter(Tuple *where, Tuple *t);
};

// The symbol tuple behind a user variable: its type at +0 and a flag byte at +0xb.
struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[7];                                // 0x04
    unsigned char field_b;                          // 0x0b
};

struct tagMOD;

// The symbol table entry at the offsets these functions read. Packed: the fields do not
// follow natural alignment.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];            // 0x00
    tagMOD *module;            // 0x08
    char field_c[0x14];        // 0x0c
    unsigned field_20;         // 0x20
    char field_24[0x10];       // 0x24
    unsigned char kind;        // 0x34
    char field_35;             // 0x35
    long usageFlags;           // 0x36: bit 0 = was used
    char field_3a;             // 0x3a
    union {
        unsigned attributes;   // 0x3b
        struct {
            unsigned short field_3b;
            unsigned short field_3d;   // 0x3d
        };
    };
    unsigned char field_3f;    // 0x3f
    char field_40[0x18];       // 0x40
    struct SymFlags *field_58; // 0x58
    unsigned long weakName;    // 0x5c
};
#pragma pack(pop)

// What tagSYMBOL+0x58 points at: the symbol's WPA flags. Only the list at +0x2c is needed.
struct SymFlags {
    char field_0[0x2c];
    struct ConstGlobEntry *entries;   // 0x2c
};

// One entry of that list, 0x18 bytes: a symbol and how its initial value is written.
struct ConstGlobEntry {
    tagSYMBOL *sym;            // 0x00
    char field_4[4];           // 0x04
    unsigned char how;         // 0x08: 0 skip, 1 int, 2 float, 3+ address
    char field_9[3];           // 0x09
    unsigned field_c;          // 0x0c
    union {
        __int64 intValue;      // 0x10
        tagSYMBOL *addr;       // 0x10
        s_realt *real;         // 0x10
    } value;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;              // 0x1c
};
struct tagGRAPH {
    tagBLOCK *first;           // 0x00
};
struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
    void *field_4;             // 0x04
    tagGRAPH *graph;           // 0x08
};

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern "C" int __tls_index;                 // the CRT's TLS slot index

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AppendToModuleEmitList(tagSYMBOL *, tagMOD *);
};

char *getmem(unsigned pool, unsigned size);
void consider_initializer(tagSYMBOL *sym, tagMOD *mod);
tagSYMBOL *symlook(unsigned long name, tagMOD *mod);
unsigned long SSMarkWasUsed(tagSYMBOL *sym);
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate);
Tuple *WpaGenConstGlobAssume(Tuple *instr, Tuple *value, TupleType type);

struct tagSYMLISTE {
    tagSYMLISTE *next;         // 0x00
    tagSYMBOL *symbol;         // 0x04
};
struct EmitTls {
    char pad_0[0xdbd8];
    tagSYMLISTE *deferredHead;  // 0xdbd8
    tagSYMLISTE *deferredTail;  // 0xdbdc
};


// @ 0x1011d450 open 80% regalloc: the original keeps 1 in ebx and secondary in edi, ours the other way round; the weak-entry block is out of line in the original
int __fastcall to_be_emitted(tagSYMBOL *sym, int secondary)
{
    if (NoCodeGenPass.value)
        return 0;
    if (sym->kind == 1 && (sym->field_20 & 0x4000))
        return 0;
    if (_interlockedbittestandset(&sym->usageFlags, 0))
        return 0;
    if (sym->kind == 1 && (sym->field_20 & 0x480))
        consider_initializer(sym, sym->module);
    if (!Ltcg.value && sym->kind == 4) {
        unsigned weak = sym->field_3d & 1;
        __assume(weak <= 1); // Preserve the word load and mask.
        if (weak) {
            tagSYMBOL *found = symlook(sym->weakName, sym->module);
            SSMarkWasUsed(found);
            if ((found->attributes >> 15) & 1)
                CgMarkInstantiateAndPropagate(found, 0);
        }
    }
    unsigned kind = sym->kind;
    if (kind == 1) {
        unsigned storage = (sym->field_3f >> 1) & 7;
        if (storage == 1 || storage == 3)
            return 0;
    } else if (kind == 0xb || kind == 7 || kind == 8) {
        return 0;
    }
    if (SymbolEmission::DeferSymbolEmission.value) {
        if (secondary)
            return 0;
        EmitTls *tls = (EmitTls *)((void **)__readfsdword(0x2c))[__tls_index];
        tagSYMLISTE *entry = (tagSYMLISTE *)getmem(0, sizeof(tagSYMLISTE));
        entry->next = 0;
        entry->symbol = sym;
        if (tls->deferredTail)
            tls->deferredTail->next = entry;
        tls->deferredTail = entry;
        if (!tls->deferredHead)
            tls->deferredHead = entry;
    } else {
        SymbolEmission::AppendToModuleEmitList(sym, sym->module);
    }
    return 1;
}

// ---- imeta.obj ----

struct tagCILMETASCOPE {
    char field_0[0x18];
    struct Import *p18;        // 0x18: the metadata import interface
};

// The import interface: slot 14 (0x38) reads a type reference's name.
struct Import {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual int __stdcall GetTypeRefProps(unsigned token, unsigned *scope, unsigned short *name,
                                         unsigned length, unsigned *outLength) = 0;
};

tagCILMETASCOPE *IMetaFindAssemblyByToken(unsigned token);
tagCILMETASCOPE *IMetaFindAssemblyByName(const unsigned short *name, unsigned token);
tagCILMETASCOPE *IMetaFindAssemblyByWeakName(unsigned short *name, unsigned token);
unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *scope, unsigned token, int unused);
unsigned short *IMetaGetModuleRefName(tagCILMETASCOPE *scope, unsigned token, int unused);
unsigned IMetaFindTypeDefByName(tagCILMETASCOPE *scope, const unsigned short *name, unsigned parent,
                               int *module);


