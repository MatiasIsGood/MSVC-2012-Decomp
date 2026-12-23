// What the expansions of the intrinsics share: the instruction tuples, their constructors and the small helpers.
#pragma once
struct tagSYM;
struct tagSYMBOL;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_1 = 1 };
enum TyBaseType { TYBT_UNKNOWN = 0 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned Size() const { return bits & 0xfff; }
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags_9;
    unsigned char flags_a;
    unsigned char field_b;
    tagSYM *root;
    char field_10[0x54];
};

struct tagBV {
    int field_0;
    unsigned char field_4;
};

typedef void (*Insertion)(Tuple *, Tuple *);

enum {
    KIND_REG = 1,
    KIND_SYM_ADDRESS = 3,                           // the address of a variable
    KIND_INDIR = 6,
    KIND_CONST = 7,
    KIND_SYMSET = 0xb,                              // the variables that a call or a barrier may touch
    KIND_INSTR = 0xe,
    KIND_IS_INSTR = 1                               // in Tuple::flags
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
    unsigned memFlags;
    int line;
    tagSYM *sym;
    union {
        struct { tagSYM *reg, *indirect; };
        unsigned pasIndex;                          // of an indirection: the set of variables it may touch
        __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *FindUse(Tuple *, Tuple **);
    static void Remove(Tuple *, int);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned pasIndex,
                            unsigned char);
    static Tuple *MakeInstr(unsigned long, TupleType, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, Insertion,
                               Tuple *where);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeRegSet(tagBV *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const __int64 Opcode_dope[];
extern const unsigned long SymExtractOpcode[];
// The types of constants and operands; the last but one is the flags'.
extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5cc, g_103fa5dc, g_103fa5e0, g_103fa5e4, g_103fa5e8, g_103fa5ec;
extern TupleType g_103fa608, g_103fa614;

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct FlowGraph {
    tagBLOCK *entry;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};

// The state of the thread, reached through a pointer to its offset 8.
// Where a function says __assume(state != 0), that is simply true, tls_8 being a variable; it keeps the compiler from
// folding the 8 into the offsets of the members, as the original does not.
struct ThreadState {
    char field_0[0xdc98];
    TupleType addressType;
    char field_dc9c[0x28];
    tagFUNC *function;
    char field_dcc8[0x24];
    int wvm;                                        // tls_dcf4
    char field_dcf0[0x36fc];
    tagSYM *registers;                              // tls_113f4
};
extern __declspec(thread) char tls_8[];
extern __declspec(thread) unsigned tls_dca0;        // ThreadState::addressType
extern __declspec(thread) int tls_dcf4;             // ThreadState::wvm
extern __declspec(thread) tagSYM *tls_113f4;        // ThreadState::registers

typedef unsigned short wchar16;
#define CGINTRIN_FILE ((const wchar16 *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c")
void __declspec(noreturn) assert(const wchar16 *file, int line);

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned CgiGetSrcPasIndex(Tuple *);
Tuple *CgiLoadPrecolored(unsigned long reg, TupleType, Tuple *value, Tuple *where);
void CgiTransferPAS(Tuple *to, Tuple *from);
void ItfAddPasForTmpVar(tagSYM *);
Tuple *LoAssignResult(Tuple *dst, Tuple *value, Tuple *where);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMOVorLEA(Tuple *);
unsigned long MapOpcode(unsigned long);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
tagSYMBOL *newname(unsigned il, long size, unsigned short flags, tagMEMPOOL, int, unsigned long);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
unsigned SSGetPASIndex(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymMakeUserVar(tagSYMBOL *);

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// An operand the instruction can take as it is, or a temporary with its value.
static __forceinline Tuple *RegisterOrMemory(Tuple *t, Tuple *where)
{
    if (!HasSymbol(t) && t->kind != KIND_INDIR) {
        Tuple *result = LoMakeTmpVarReg(t->type);
        Tuple::MakeUnary(LoMOVorLEA(t), t->type, result, t, Tuple::InsertBefore, where);
        t = result;
    }
    return t;
}
