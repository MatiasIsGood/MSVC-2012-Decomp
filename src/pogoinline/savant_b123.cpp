// PGO-driven inlining (pogoinline.obj): the shape of an inlinee, the parameters that can be
// substituted directly, and the splitting of a data set.
#include <string.h>
#include "accessors.h"

#pragma pack(push, 1)

struct tagSYMBOL;
struct tagBV;
struct tagBLOCK;
struct tagBLOCKLIST;
struct tagCALLGRAPHNODE;
struct tagPOGODATASET;
struct tagPROBEINFO;
struct tagFLOWGRAPH;
struct tagFUNC;
struct tagPGDSIMPLECOUNTRECORD;
struct tagPGDPARTIALINLINEESRECORD;
union tagPGDVALUECOUNTRECORD;
class Tuple;

enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_9 = 9, MEMPOOL_20 = 0x14 };
enum POGOCALLPROBETYPES { CallBefore, CallAfter };

// A symbol of the SSA form: its base is the root of its equivalence class.
struct tagSYM {
    int type;                                       // 0x00
    tagSYMBOL *symbol;                              // 0x04: the symbol of the symbol table
    int field_8;                                    // 0x08
    tagSYM *base;                                   // 0x0c: the root of its equivalence class
    char pad_10[4];
    unsigned field_14;                              // 0x14
};

struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned attributes;                            // 0x3b: the storage class in the low five bits
};

// A bit vector: a pointer to its words, then the pool it came from and its bit count.
struct tagBV {
    union {
        void *words;
        tagBV *nextFree;
    };
    unsigned pool : 8;                              // +4
    unsigned bitCount : 24;
};

struct tagBLOCK {
    tagBLOCK *next0;                                // 0x00
    tagBLOCK *next;                                 // 0x04
    tagBLOCK *succ;                                 // 0x08
    tagBLOCKLIST *succ_list;                        // 0x0c
    tagBLOCKLIST *field_10;                         // 0x10
    tagFUNC **field_14;                             // 0x14
    tagBV *flags_ptr;                               // 0x18
    Tuple *first;                                   // 0x1c: the first tuple of the block
    tagBLOCK *field_20;                             // 0x20
    void *field_24;                                 // 0x24
    tagFUNC *func;                                  // 0x28
    char pad_2c[0x0c];
    __int64 count;                                  // 0x38
    char pad_40[4];
    void *field_44;                                 // 0x44
    tagBV *field_48;                                // 0x48
    tagBV *field_4c;                                // 0x4c
    char pad_50[0x54];
    tagBV *field_a4;                                // 0xa4
    tagBV *succ_bv;                                 // 0xa8
    char pad_ac[0x0c];
    int index;                                      // 0xb8
    char pad_bc[0x14];
    int weight_lo;                                  // 0xd0
    int weight_hi;                                  // 0xd4
    unsigned get_flags() const { return *(unsigned *)&flags_ptr; }
    void set_flags(unsigned f) { *(unsigned *)&flags_ptr = f; }
};

struct tagBLOCKLIST {
    tagBLOCK *block;                                // 0x00
    tagBLOCKLIST *next;                             // 0x04
    int count;                                      // 0x08
};

struct tagFLOWGRAPH {
    tagBLOCK *firstBlock;                           // 0x00
    tagBLOCK *lastBlock;                            // 0x04
};

struct tagFUNC {
    tagSYMBOL *field_0;                             // 0x00
    tagSYMBOL *sym;                                 // 0x04
    tagFLOWGRAPH *graph;                            // 0x08
};

struct tagPGD {
    char pad_0[0x18];
    int num_entries;                                // 0x18
    char pad_1c[0x18];
    unsigned short field_34;                        // 0x34: the number of value records
    unsigned short field_36;                        // 0x36: the number of runs
    char pad_38[0x20];
    void *field_58;                                 // 0x58: a sentinel whose next is the first block
};

struct tagCALLGRAPHNODE {
    char pad_0[0x34];
    void *field_34;                                 // 0x34
    char pad_38[0x66];
    tagPGD *pgd;                                    // 0x9e
};

struct tagPOGODATASET {
    tagPOGODATASET *next_free;                      // 0x00
    char pad_4[4];
    int field_8;                                    // 0x08
    char pad_c[4];
    __int64 count;                                  // 0x10
    char pad_18[8];
    int field_20;                                   // 0x20
    char pad_24[0x10];
    void *field_34;                                 // 0x34
    void *field_38;                                 // 0x38
    char pad_3c[4];
    void *field_40;                                 // 0x40
    void *field_44;                                 // 0x44: a bit vector in a dataset, a dataset in ds
    tagBV *field_48;                                // 0x48
    int field_4c;                                   // 0x4c
    char pad_50[2];
    unsigned char flag_52;                          // 0x52
};

struct tagPROBEINFO {
    tagSYM *field_0;                                // 0x00
    char pad_4[0x10];
    void **field_14;                                // 0x14
    void **field_18;                                // 0x18
};

// An entry of a partial-inlinee record: a branch number and its count.
struct InlineeEntry {
    int branch;                                     // +0
    int count;                                      // +4
};

struct tagPGDPARTIALINLINEESRECORD {
    int field_0;                                    // +0
    int field_4;                                    // +4
    InlineeEntry entries[1];                         // +8
};

union tagPGDVALUECOUNTRECORD {
    unsigned dwords[4];
};

// The instruction list.
class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char pad_d[7];
    int field_14;                                   // 0x14
    char pad_18[0xc];
    union {
        int field_24;
        tagSYM *sym;                                // 0x24 of a leaf
    };
    union {
        int field_28;
        tagSYM *reg;
    };
    union {
        int field_2c;
        Tuple *parameters;                          // 0x2c of a parameter list
    };
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long op);
};

#pragma pack(pop)

// The counts table of a data set, and the value array the call graph node keeps.
struct CountsTable {
    char pad_0[0x10];
    unsigned *size;                                 // 0x10
};
struct ValueSource {
    char pad_0[0x14];
    void **data;                                    // 0x14
};

// A successor edge of a block: the destination block and a 64-bit count.
struct SuccEdge {
    char pad_0[4];
    SuccEdge *next;                                 // 0x04
    tagBLOCK *block;                                // 0x08
    char pad_c[0xc];
    __int64 count;                                  // 0x18
};

// The thread's block: eight bytes before the compiler's context (?tlsContext@@3UCContext@@A).
struct CContext {
    char pad_0[0xdc48];
    int blockCount;                                 // 0xdc48 (thread offset 0xdc50)
};
struct ThreadBlock {
    int field_0[2];
    CContext context;
};
extern __declspec(thread) ThreadBlock tls_0;
extern __declspec(thread) int tls_dc50;

CHECKED_READ(base)
CHECKED_READ(symbol)
CHECKED_READ(attributes)

tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
unsigned char __fastcall FbvAnyCommon(tagBV *a, tagBV *b);
void __fastcall PogoInlineMarkSubstParamsBlock(tagBLOCK *b, tagSYM *sym, Tuple *t,
                                               tagBV *bv1, tagBV *bv2, int n);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);
tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
tagPGDPARTIALINLINEESRECORD *__fastcall PogoInlineReadPartialInlinee(tagSYMBOL *sym, unsigned long id);
tagBLOCK *__fastcall PogoInlineEntryBlockFromBranchNum(tagBLOCK *block, unsigned int n);
int __fastcall PogoGetCallInfoCount(tagPROBEINFO *probe, POGOCALLPROBETYPES type, __int64 *count);
tagBLOCKLIST *__fastcall PogoInlineAddEntryBlock(tagBLOCKLIST *a, tagBV *bv, tagBLOCK *blk, long n, unsigned long *p);
void __fastcall PtInlDoInlineeClosure(tagFUNC *f, tagBLOCK *b);
void __fastcall PtInlDoRemainderClosure(tagFUNC *f, tagBLOCKLIST *list);
void __fastcall BvFreePbv(tagBV *bv);
tagPOGODATASET *__fastcall PogoPrepAllocateDataSet(tagCALLGRAPHNODE *node, unsigned long n);
tagPGDSIMPLECOUNTRECORD *__fastcall PogoPrepCreatePGDDataSet(tagCALLGRAPHNODE *node);
tagPROBEINFO *__fastcall PogoAnnotateValueOpFromPool(Tuple *t, __int64 a, unsigned b, int c);
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall PogoPrepMergeValueProbes(unsigned short runs, tagPGDVALUECOUNTRECORD *a,
                                         tagPGDVALUECOUNTRECORD *b, int c);
void __fastcall FbvCopy(tagBV *dst, tagBV *src);
void __fastcall FbvAnd(tagBV *a, tagBV *b);
unsigned char __fastcall FbvIsEmpty(tagBV *bv);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned bit);
void __fastcall PogoInlineSplitCountsBlock(tagBLOCK *b, tagPOGODATASET *ds1, tagPOGODATASET *ds2, __int64 n);

// @ 0x10211a30 open 82% frame: the original has the double-aligned frame (and esp,-8), which /Oy- never gives; the two SplitCountsBlock calls are cross-jumped here and not there, and node and ds are mirrored.
void __fastcall PogoInlineSplitDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *ds,
                                       tagBV *bv, tagBLOCKLIST *list)
{
    tagPOGODATASET *newds = PogoPrepAllocateDataSet(node, (unsigned long)-1);
    newds->flag_52 |= 4;
    newds->field_20 = 0;
    newds->field_8 = ds->field_8;
    newds->field_38 = PogoPrepCreatePGDDataSet(node);
    newds->field_44 = FbvCreate(MEMPOOL_20, node->pgd->num_entries + 1);
    if (ds->field_34) {
        tagPROBEINFO *probe = PogoAnnotateValueOpFromPool(0, 0, 1, MEMPOOL_20);
        unsigned n = *((CountsTable *)ds->field_34)->size;
        *probe->field_14 = getmem(MEMPOOL_20, n * 8);
        memcpy(*probe->field_14, *((ValueSource *)node->field_34)->data, n * 8);
        *probe->field_18 = getmem(MEMPOOL_20, n * 8);
        newds->field_34 = probe;
    }
    ds->field_44 = newds;
    tagPGD *pgd = node->pgd;
    unsigned n8 = pgd->field_34 * 8;
    PogoPrepMergeValueProbes(pgd->field_36, (tagPGDVALUECOUNTRECORD *)((char *)newds->field_38 + n8),
                             (tagPGDVALUECOUNTRECORD *)((char *)ds->field_38 + n8), 0);
    CContext *state = &tls_0.context;
    __assume(state != 0);
    tagBV *temp = FbvCreate(MEMPOOL_8, state->blockCount);
    tagBLOCK *block = (tagBLOCK *)pgd->field_58;
    while (block = block->next0) {
        if (block->get_flags() & 1) {
            FbvCopy(temp, block->succ_bv);
            FbvAnd(temp, bv);
            if (!FbvIsEmpty(temp)) {
                block->set_flags(block->get_flags() | 2);
                PogoInlineSplitCountsBlock(block, ds, newds, 0);
            }
        } else {
            block->set_flags(block->get_flags() | 2);
            PogoInlineSplitCountsBlock(block, ds, newds, *(__int64 *)&block->weight_lo);
        }
        if (FbvTestBit(bv, block->index)) {
            for (SuccEdge *e = (SuccEdge *)block->succ; e; e = e->next)
                if (e->block->get_flags() & 1)
                    newds->count += e->count;
        }
    }
    BvFreePbv(temp);
}
