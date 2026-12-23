// build: /Zc:wchar_t-
// Functions of error.obj, ptinl.obj and mod.obj, one file.

#include "pool.h"
#include <map>

extern int tls_index;                            // __tls_index
extern "C" unsigned long __readfsdword(unsigned long);

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagFUNC;
class Tuple;

// ---------------------------------------------------------------------------
// The compiler's thread state (only the fields these functions read).
// Its context starts 8 bytes into the block, so a field of the context at
// +0x10734 is the block's +0x1073c.
// ---------------------------------------------------------------------------

struct tagMOD {
    char field_0[0x394];
    unsigned flags;                              // 0x394
    unsigned warningLevel() const { return (flags >> 7) & 7; }
};

class WARNING_TABLE { public: short e[0x277][2]; };
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
                 UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > ModMap;

struct ThreadState {
    char pad_0[0x6b0];
    ModMap *modMap;                              // 0x6b0
    char pad_6b4[0x850 - 0x6b4];
    tagMOD *mod;                                 // 0x850
    char pad_854[0xdccc - 0x854];
    tagFUNC *field_dccc;                         // 0xdccc
    char pad_dcd0[0xdd30 - 0xdcd0];
    int suppressWarning;                         // 0xdd30
    char pad_dd34[0xebbc - 0xdd34];
    tagMOD *field_ebbc;                          // 0xebbc
    char pad_ebc0[0x1073c - 0xebc0];
    int pogoMode;                                // 0x1073c
    char pad_10740[0x11560 - 0x10740];
    unsigned warningCount;                       // 0x11560
};

static __forceinline ThreadState *Thread()
{
    return (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
}

// The compiler's context, 8 bytes into the thread's block: reached through a
// pointer, which an assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
struct CContext {
    char pad_0[0x10734];
    int field_10734;                             // 0x10734
};
extern __declspec(thread) CContext tls_8;

// ---------------------------------------------------------------------------
// SetUserWarningLevel (error.obj)
// ---------------------------------------------------------------------------

short __fastcall MergeInlineeWarning(short caller, short inlinee);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100fa340 open 75% frame: the original's frame is 8-aligned (and esp, -8) with mod, level and suppress in three stack slots; this build keeps level in ebx and spills the table instead, and the profile's cold blocks are not reproduced
void __fastcall SetUserWarningLevel(short mod, short level)
{
    ThreadState *tls = Thread();
    int suppress = tls->suppressWarning;
    WARNING_TABLE *table = &(*tls->modMap)[suppress ? tls->field_ebbc : tls->mod];
    if (mod < 0x2bc)
        mod += 0x2bc;
    if (suppress && mod == 0x2ea)
        return;
    unsigned i = 0;
    if (tls->warningCount) {
        do {
            if (table->e[i][0] == mod)
                break;
            ++i;
        } while (i < tls->warningCount);
    }
    if (i == tls->warningCount) {
        if (tls->warningCount >= 0x277)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x140);
        table->e[tls->warningCount][0] = mod;
        if (suppress)
            level = MergeInlineeWarning(0, level);
        table->e[tls->warningCount++][1] = level;
    } else {
        if (suppress)
            level = MergeInlineeWarning(table->e[i][1], level);
        table->e[i][1] = level;
    }
}

// ---------------------------------------------------------------------------
// PtInlGetInlinee (ptinl.obj)
// ---------------------------------------------------------------------------

// A symbol of the compiler's own tables: the fields these functions read.
#pragma pack(push, 1)
struct tagSYMBOL;
struct tagREF {
    tagREF *next;                                // 0x00
    unsigned long key;                           // 0x04
    unsigned short field_8;                      // 0x08
    unsigned char flags;                         // 0x0a
    char pad_b[9];
    tagREF *first;                               // 0x14
};

struct InlineData {
    char field_0[0x40];
    struct tagBV *field_40;                       // 0x40
};

struct tagSYMBOL {
    tagSYMBOL *nextL2;                           // 0x00
    char *name;                                  // 0x04
    tagMOD *module;                              // 0x08
    char pad_c[0x14];
    unsigned long field_20;                      // 0x20
    char pad_24[0x10];
    unsigned char field_34;                      // 0x34
    char pad_35[6];
    unsigned field_3b;                           // 0x3b (unaligned)
    char pad_3f[0x15];
    tagSYMBOL *field_54;                         // 0x54
    union {
        tagREF *refs;                            // 0x58: mod
        InlineData *inlineData;                  // 0x58: ptinl
    };
    char pad_5c[0x36];
    tagSYMBOL *field_92;                         // 0x92
    tagSYMBOL *field_96;                         // 0x96
};
#pragma pack(pop)

struct tagBV {
    void *head;                                  // 0x00
    signed char pool;                            // 0x04
};

struct tagBLOCKLIST {
    int key;                                     // 0x00
    tagBLOCKLIST *next;                          // 0x04
    int field_8;                                 // 0x08
};

struct tagBLOCK;
struct tagFLOWGRAPH {
    tagBLOCK *first;                             // 0x00
    tagBLOCK *last;                              // 0x04
};
struct tagGRAPH;

struct tagFUNC {
    tagSYMBOL *symbol;                           // 0x00
    int field_4;                                 // 0x04
    tagFLOWGRAPH *graph;                         // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;                              // 0x00
    tagBLOCK *prev;                              // 0x04
    char field_8[0x10];
    unsigned flags;                              // 0x18
    char field_1c[0x8c];
    tagBV *field_a8;                             // 0xa8
    char field_ac[0xc];
    unsigned long field_b8;                      // 0xb8
};

void __fastcall WpaGenConstParamInfoUse(tagFUNC *func);
int __fastcall PtInlRemoveExitGotos(tagFUNC *func);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool);
void __fastcall FgRemoveDuplicateArcs(tagFUNC *func);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int number);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
void __fastcall GrInitUnvisited2(tagGRAPH *graph);
void __fastcall PtInlEncodeDecodeShape(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PogoInlineDecodeAllEntries(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PtInlDoInlineeClosure(tagFUNC *func, tagBLOCK *block);
void __fastcall PtInlDoRemainderClosure(tagFUNC *func, tagBLOCKLIST *entries);
void __fastcall PtInlFinishInlinee(tagFUNC *func, tagBLOCKLIST *entries, unsigned long shape, Tuple *t);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeExistingGraph(tagFUNC *func);
void __fastcall PtInlReplaceExitGotos(tagFUNC *func);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x1017e1c0 open 95% layout: the profile's cold piece (the context test and the pogo path) is inline here; the context is reached through tls_8 as docs/codegen.md describes, and FgBuildFlowGraphMinimal's dead bool is still passed
tagFUNC *__fastcall PtInlGetInlinee(tagFUNC *func, Tuple *t)
{
    tagBLOCKLIST *entries = 0;
    unsigned long shape = 0;
    ThreadState *tls = Thread();
    CContext *context = &tls_8;
    __assume(context != 0);
    if (func->symbol->inlineData->field_40->head == 0 && context->field_10734 == 0)
        return func;
    tagFUNC *saved = tls->field_dccc;
    tls->field_dccc = func;
    WpaGenConstParamInfoUse(func);
    int removed = PtInlRemoveExitGotos(func);
    FgBuildFlowGraphMinimal(func, false);
    FgRemoveDuplicateArcs(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    LgFindReachableGraph(func->graph);
    GrInitUnvisited((tagGRAPH *)func->graph);
    GrInitUnvisited2((tagGRAPH *)func->graph);
    if (tls->pogoMode == 2) {
        PogoInlineDecodeAllEntries(func, &entries, &shape);
        for (tagBLOCK *block = func->graph->first; block; block = block->next)
            if (FbvTestBit(block->field_a8, func->graph->first->field_b8))
                block->flags |= 1;
    } else {
        PtInlEncodeDecodeShape(func, &entries, &shape);
        PtInlDoInlineeClosure(func, func->graph->first);
    }
    PtInlDoRemainderClosure(func, entries);
    PtInlFinishInlinee(func, entries, shape, t);
    LgFreeReachInfoGraph(func->graph);
    FgFreeExistingGraph(func);
    if (removed)
        PtInlReplaceExitGotos(func);
    tls->field_dccc = saved;
    return func;
}

// ---------------------------------------------------------------------------
// ModMarkExtEntryReferenced (mod.obj)
// ---------------------------------------------------------------------------

extern AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;
void __fastcall ModMarkSubsidiariesAsReferenced(tagSYMBOL *sym);
tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);
int __fastcall ModUpdateSsrFromCall(tagSYMBOL *sym, tagSYMBOL *other);
void __fastcall ModCheckReplacedSymtabReferences(tagSYMBOL *sym, unsigned short inc);
int __fastcall ModMarkSymAsReferenced(tagSYMBOL *sym, int flag);
void __fastcall ModAddNotReadyList(tagSYMBOL *sym);
int __fastcall InlCanInlineDllImport(tagSYMBOL *sym, int deep);
