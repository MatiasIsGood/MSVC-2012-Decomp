// Batch 146: the back-end symbol free, an EH state change, and a function's debug info generation.
// build: ltcg /GS
//
// The thread block is read through __readfsdword(0x2c), as the original's own code is, so that every
// field keeps its offset in a whole-program build.

#include "tuple.h"

// A front-end symbol: only what these functions read.
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;             // 0x08
    char field_c[0x28 - 0xc];
    unsigned long hash;         // 0x28
    char field_2c[0x34 - 0x2c];
    unsigned char kind;         // 0x34
    char field_35[0x7c - 0x35];
    unsigned field_7c;          // 0x7c
};
#pragma pack(pop)

// One entry of the front-end symbol map at thread offset 0x858.
struct FESymMapEntry {
    FESymMapEntry *next;        // 0x00
    tagSYMBOL *sym;             // 0x04
    void *beSym;                // 0x08
    char field_c[0x18 - 0xc];
};

// A back-end symbol (the fields this batch reads).
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;          // +4: the front end's symbol
    unsigned char kind;         // +8
    char field_9[3];
    tagSYM *base;               // +0xc
    tagSYM *part;               // +0x10: the next symbol freed with this one
    char field_14[0x20 - 0x14];
    unsigned long number;       // +0x20: the key
    char field_24[8];
    tagSYM *freeNext;           // +0x2c
};

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    char field_0[0x2c];
    tagSYM *freeTemps;          // +0x2c
    tagSYM *freeFrame;          // +0x30
    tagSYM *freeGlobals;        // +0x34
    tagSYM *freeOther;          // +0x38
    char field_3c[4];
    struct tagBV *frameKeys;    // +0x40
    struct tagBV *globalKeys;   // +0x44
    struct tagBV *field_48;     // +0x48
};

// The compiler's thread state, at the offsets the original uses.
struct TryNest {
    TryNest *previous;             // 0x00
    Tuple *start;                  // 0x04
};
struct ThreadState {
    char field_0[8];
    char field_8[0x850];
    FESymMapEntry *buckets[0x400];   // 0x858: the front-end symbol map
    char field_1858[0xdcf4 - 0x1858];
    int field_dcf4;                // 0xdcf4
    char field_dcf8[0xec70 - 0xdcf8];
    int field_ec70;                // 0xec70
    char field_ec74[0x11534 - 0xec74];
    tagBESYMTAB *symtab;           // 0x11534
    char field_11538[0x123f4 - 0x11538];
    int field_123f4;               // 0x123f4
    char field_123f8[0x12994 - 0x123f8];
    int *field_12994;              // 0x12994: an EH state's try block made
    char field_12998[4];
    TryNest *field_1299c;          // 0x1299c: the enclosing try nest
};

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)
#define TLS ((ThreadState *)((void **)__readfsdword(0x2c))[_tls_index])

// The sparse bit vector and its chunks (src/bitvect/storage.h has the same).
typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { BitWord *words; tagSBV *head; };
    int pool : 8;
    unsigned bitCount : 24;
};

char *getmem(unsigned pool, unsigned bytes);
void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

// SbvClrBit's body, inlined where the original's profile inlined it.
static __forceinline void ClrBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

// The front-end symbol map's buckets, as the code reaches them: the block at thread offset 8 keeps them at 0x850.
struct FeSymMapBlock {
    char field_0[0x850];
    FESymMapEntry *buckets[0x400];
};

// @ 0x10060ef0 open 93% regalloc: kind stays in dl where the original has al, and the map removal keeps the hash in ebx with the TLS base spilled in eax, where the original has the base in ebx and the hash in eax; layout: the map removal is inline here and out of line in the original, which is also where its extra stack slot comes from
void __fastcall SymFree(tagSYM *s)
{
    tagSYMBOL *symbol = s->symbol;
    unsigned char kind = s->kind;
    if (symbol) {
        unsigned index = symbol->hash & 0x3ff;
        FeSymMapBlock *state = (FeSymMapBlock *)((char *)TLS + 8);
        FESymMapEntry *entry = state->buckets[index];
        while (entry && entry->sym != symbol)
            entry = entry->next;
        if (!entry) {
            entry = (FESymMapEntry *)getmem(0, sizeof(FESymMapEntry));
            entry->sym = symbol;
            entry->next = state->buckets[index];
            state->buckets[index] = entry;
        }
        entry->beSym = 0;
    }
    ThreadState *tls = TLS;
    do {
        tagSYM *next = s->part;
        unsigned long number = s->number;
        s->kind = 16;
        switch (kind) {
        case 3:
            s->freeNext = tls->symtab->freeTemps;
            tls->symtab->freeTemps = s;
            break;
        case 4: case 5:
            ClrBit(tls->symtab->frameKeys, number);
            s->freeNext = tls->symtab->freeFrame;
            tls->symtab->freeFrame = s;
            break;
        case 7: case 8:
            SbvClrBit(tls->symtab->globalKeys, number);
            SbvClrBit(tls->symtab->field_48, number);
            s->freeNext = tls->symtab->freeGlobals;
            tls->symtab->freeGlobals = s;
            break;
        case 9: case 10: case 11:
            s->freeNext = tls->symtab->freeOther;
            tls->symtab->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s);
}

// A function's EH info record.
struct _eh_info {
    char field_0[0x10];
    unsigned flags;             // 0x10
    int field_14;               // 0x14
    int field_18;               // 0x18
    char field_1c[0x18];
    void *func;                 // 0x34
};

int __fastcall WvmEhReachable(int state, int target);
int __fastcall WvmEhCloseState(int state, Tuple *t);
_eh_info *__fastcall get_ehinfo(int state);
Tuple *__fastcall WvmEhMakeTryForFault(Tuple *label);
void __fastcall WvmNewTryNest(Tuple *start);
Tuple *__fastcall WvmEhSetDtorFlag(_eh_info *info, int one, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
extern TupleType g_103fa154;

// @ 0x10182950 open 88% regalloc: state and target swap esi and edi, and the frame keeps two extra spills (0xc bytes against the original's 4)
Tuple *__fastcall WvmEhStateChange(Tuple *a, int b, int c)
{
    Tuple *t = a;
    if (WvmEhReachable(c, b)) {
        while (c != b)
            c = WvmEhCloseState(c, t);
        return TLS->field_1299c ? TLS->field_1299c->start : 0;
    }
    while (!WvmEhReachable(b, c))
        c = WvmEhCloseState(c, t);
    if (b == c)
        return TLS->field_1299c ? TLS->field_1299c->start : 0;
    Tuple *cur = t;
    if (t->kind == KIND_LABEL) {
        cur = Tuple::FindNextInstr(t);
        if (!cur)
            cur = Tuple::MakeExcept(0x4f6, g_103fa154);
        Tuple::InsertAfter(t, cur);
    }
    for (;;) {
        _eh_info *info = get_ehinfo(b);
        int s14 = info->field_14;
        if (s14 == c)
            break;
        if (info->func && !TLS->field_12994[s14] && !(info->flags & 0x400)) {
            Tuple *tryTup = WvmEhMakeTryForFault(TLS->field_1299c ? TLS->field_1299c->start : 0);
            Tuple::InsertBefore(t, tryTup);
            if (info->flags & 0x2000)
                WvmEhSetDtorFlag(info, 0, Tuple::InsertBefore, tryTup);
            TLS->field_12994[s14] = 1;
            WvmNewTryNest(tryTup);
            t = cur;
        }
        b = info->field_18;
        if (b == -1)
            break;
    }
    if (t->opcode == 0x4f6)
        Tuple::Remove(t, 0);
    return TLS->field_1299c ? TLS->field_1299c->start : 0;
}

// ---- DbgGenerateDebugInfoForFunc ----

// A module's flags, read for its debug bit.
struct tagMOD {
    char field_0[0x394];
    unsigned char charflags;   // 0x394
};

struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
};

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOn;
extern AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOff;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
struct PooledMemoryAllocatorFreelist {
    int field_0;               // 0x00
    int field_4;               // 0x04
};
namespace CPPCollectionClasses {
template <int N> class PooledMemoryAllocator {
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL pool);
};
}

namespace DebugInfoClasses {
class V7DebugSSectionWriter;
class DebugSSubsection {
public:
    int kind;                  // 0x04 after a vptr (or right here, the class is reused as is)
};
class DebugSSymbols {
public:
    DebugSSymbols();
    void db_entry(tagFUNC *func, bool flag);
    char field_0[0x538];
};
class DebugSLines {
public:
    DebugSLines();
    ~DebugSLines();
    void db_lines(V7DebugSSectionWriter &writer, tagFUNC *func, unsigned long n);
    char field_0[0x1178];
};
class DebugSOptimizedCodeSymbols : public DebugSSymbols {
public:
    DebugSOptimizedCodeSymbols() {}
    virtual void db_inlineSiteEnd();
    void db_entry(tagFUNC *func);
};
class V7DebugSSectionWriter {
public:
    unsigned AddSubsection(DebugSSubsection &subsection);
    unsigned AppendWriterToDebugList(tagFUNC *func);
};
}
template <int N, class T, class U> T *__fastcall Allocate(U *&p);

extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
extern TupleType g_103fa154;

// @ 0x1011d910 open 63% frame: the frame is 0x1bf4 against 0x1bfc, and the debug-info classes are approximations whose sizes come from the original's stack offsets (0x538 for DebugSSymbols, 0x1178 for DebugSLines)
extern "C" void __fastcall DbgGenerateDebugInfoForFunc(tagFUNC *func)
{
    using namespace DebugInfoClasses;
    CPPCollectionClasses::PooledMemoryAllocator<0>::GetFreeListInstance(MEMPOOL_0)->field_0 = 0;
    CPPCollectionClasses::PooledMemoryAllocator<0>::GetFreeListInstance(MEMPOOL_0)->field_4 = 0;
    tagSYMBOL *symbol = func->symbol;
    if (!(symbol->module->charflags & 0x1000))
        return;
    tagSYMBOL *section = DbgGetDebugSSectionForSymbol(symbol, 0);
    V7DebugSSectionWriter *writer = Allocate<0, V7DebugSSectionWriter, tagSYMBOL>(section);
    unsigned size;
    if (TLS->field_dcf4 == 0 || OptCodeDebugOn.value == 0 ||
        (!FWvmSafe.value && TLS->field_ec70 == 0 && TLS->field_123f4 == 0 && OptCodeDebugOff.value == 0)) {
        DebugSSymbols symbols;
        symbols.db_entry(func, true);
        size = writer->AddSubsection(*(DebugSSubsection *)((char *)&symbols + 4));
    } else {
        DebugSOptimizedCodeSymbols symbols;
        symbols.db_entry(func);
        size = writer->AddSubsection(*(DebugSSubsection *)((char *)&symbols + 4));
    }
    if (size) {
        if (symbol->field_7c)
            symbol->field_7c += size;
    } else {
        symbol->field_7c = 0;
    }
    DebugSLines lines;
    lines.db_lines(*writer, func, (unsigned long)&lines);
    unsigned n = writer->AppendWriterToDebugList(func);
    if (symbol->field_7c)
        symbol->field_7c += n;
}
