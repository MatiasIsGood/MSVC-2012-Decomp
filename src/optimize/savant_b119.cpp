// build: /Oi
// optimize.obj: the shift peephole (OptShiftRightByOffset).

#include "tuple.h"

struct tagSYM;

extern __declspec(thread) char tls_8[];      // the thread's state
extern __declspec(thread) int tls_123f4;     // a flag that limits which types may share a value

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

int __fastcall InDPStubProcessing();
int __fastcall OptIsDataRef(Tuple *t);
void __fastcall OptModifyAddr(Tuple *t, int n, unsigned long op);
unsigned long __fastcall MapOpcode(unsigned long op);

struct tagSYM {
    char field_0[0xb];
    unsigned char flags_b;
};

// An integer constant tuple: its value at +0x28 (operand_types.cpp reads it the same way).
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};

// The low 12 bits of a tuple type are its size in bytes.
struct SizeWord {
    unsigned short size : 12;
};

static __forceinline unsigned ByteSize(Tuple *t)
{
    return ((SizeWord *)&t->type)->size;
}

// The thread state, reached through the pointer at TLS offset 8 (docs/codegen.md, "Thread-local state").
static __forceinline int &State_123f4()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_123f4) *)(state + 0x123ec);
}

// @ 0x10170130 open 80% other: the original takes value / 8 and value % 8 from one __alldvrm call (ours: __alldiv and __allrem) and lowers (int)value / 8 to idiv (ours: a shift); the rest is the profile's register allocation and block order
Tuple *__fastcall OptShiftRightByOffset(Tuple *t, int n)
{
    if (State_123f4() && FWvmSafe.value)
        return 0;
    if (InDPStubProcessing())
        return 0;
    Tuple *src = t->src;
    Tuple *off = src->next;
    if (!OptIsDataRef(src))
        return 0;
    if (off->kind != 7)
        return 0;
    __int64 value = ((IntLeaf *)off)->value;
    __int64 q = value / 8;
    if (value % 8)
        return 0;
    if (src->kind == 2 && (src->sym->flags_b & 4))
        return 0;
    int size = ByteSize(t) - (int)q;
    if (n == 0 || n > size)
        n = size;
    int m = (int)value / 8;
    if (n != 1) {
        if (n != 2)
            return 0;
        if (m & 1)
            return 0;
    }
    OptModifyAddr(src, n, m);
    t->opcode = MapOpcode(0x514);
    Tuple::RemoveSrc(t, off);
    return t;
}

// reader.obj: the local blocks of the scope pragmas.

struct tagSYMLIST;
struct PragmaSymbol;

struct tagBLOCK {
    char field_0[0x1c];
    void *marker;                   // +0x1c: the block's first tuple
};

struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct ScopeBlock {
    char field_0[4];
    tagSYMLIST *toEmit;             // +0x04: symbols waiting to be written out
    ScopeBlock *field_8;           // +0x08: the enclosing block
    ScopeBlock *field_c;           // +0x0c: the next block of the chain
};

struct ScopeState {
    char field_0[0xc];
    ScopeBlock *field_c;
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                // +0x08
    char field_c[0x1c];
    ScopeState *field_28;           // +0x28
};

struct tagSYMLIST {
    tagSYMLIST *next;
    PragmaSymbol *sym;
};

struct PragmaSymbol {
    char field_0[0x36];
    unsigned char flags_36;
    char field_37[9];
    unsigned char flags_40;
};

// A 0x598/0x599 scope pragma tuple.
struct PragmaTuple {
    char field_0[4];
    PragmaTuple *next;              // +0x04
    unsigned long opcode;           // +0x08
    char field_c[0x18];
    unsigned char flag_24;          // +0x24
    char field_25[3];
    tagSYMLIST *syms;               // +0x28
    ScopeBlock *block;              // +0x2c
};

void __fastcall db_to_be_emitted(tagSYMLIST **list, PragmaSymbol *sym);
