// pogoinline.obj: the thwarted-path search and call-site processing;
// misc.obj: temporary symbol allocation (worker batch 127).
// build: ltcg
#include "tuple.h"

// ---------------------------------------------------------------------------
// pogoinline.obj: shared flow-graph views
// ---------------------------------------------------------------------------

struct tagBLOCK;
struct tagBLOCKLIST;
struct tagBV;
struct tagFUNC;
struct tagARC;
struct tagPROBEINFO;
struct tagPOGOBRANCHINFO;

struct tagBV {
    int words;                                      // +0
    unsigned *bits;                                 // +4
};

struct tagBLOCKLIST {
    tagBLOCK *block;                                // +0
    tagBLOCKLIST *next;                             // +4
    int count;                                      // +8
};

// A successor edge of a block.
struct tagARC {
    tagARC *nextOut;                                // +0
    tagARC *nextIn;                                 // +4
    tagBLOCK *source;                               // +8
    tagBLOCK *destination;                          // +0xc
};

struct tagBLOCK {
    tagBLOCK *next0;                                // 0x00
    tagBLOCK *next;                                 // 0x04
    tagBLOCK *succ;                                 // 0x08
    tagARC *arcs;                                   // 0x0c: the outgoing edges
    tagBLOCKLIST *field_10;                         // 0x10
    tagFUNC **field_14;                             // 0x14
    tagBV *flags_ptr;                               // 0x18
    Tuple *first;                                   // 0x1c
    Tuple *field_20;                                // 0x20
    void *field_24;                                 // 0x24
    tagFUNC *func;                                  // 0x28
    char pad_2c[0x8c];
    int index;                                      // 0xb8
    unsigned get_flags() const { return *(unsigned *)&flags_ptr; }
    void set_flags(unsigned f) { *(unsigned *)&flags_ptr = f; }
};

struct tagPROBEINFO {
    char pad_0[8];
    unsigned field_8;                               // +0x08
    char pad_c[8];
    unsigned char field_14;                         // +0x14
};

struct tagPOGOBRANCHINFO {
    char pad_0[0xc];
    int field_c;                                    // +0x0c
};

int __fastcall PtInlThwartedTup(tagFUNC *f, Tuple *t, int *p);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfo(tagPROBEINFO *probe);
int __fastcall PogoBranchInverted(Tuple *t);
void __fastcall FgTakenNotTaken(tagBLOCK *b, tagARC **taken, tagARC **notTaken);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
tagBLOCK *__fastcall PogoInlinePickFromWorklist(tagBLOCKLIST **list);
template <class T> T *__fastcall MscListNew(int size, T **freeList);
template tagBLOCKLIST *__fastcall MscListNew<tagBLOCKLIST>(int, tagBLOCKLIST **);

extern tagBLOCKLIST *g_103fa220;

struct tagPOGOINLINEE;
struct tagCALLGRAPHNODE;
struct tagPOGODATASET;
struct tagSYMBOL;
struct tagCALLGRAPHCALLSITE;
struct tagMOD;

#pragma pack(push, 1)
struct tagCALLGRAPHCALLSITE {
    int field_0;                                    // +0x00
    int field_4;                                    // +0x04
    int field_8;                                    // +0x08
    unsigned short field_c;                         // +0x0c
};

struct tagPGD {
    char pad_0[0x18];
    int num_entries;                                // +0x18
    char pad_1c[0x40];
    int field_5c;                                   // +0x5c
};

struct tagCALLGRAPHNODE {
    char pad_0[0x9e];
    tagPGD *pgd;                                    // +0x9e
};

struct tagPOGODATASET {
    tagPOGODATASET *next_free;                      // +0x00
    tagCALLGRAPHNODE *node;                         // +0x04
    int field_8;                                    // +0x08
    char pad_c[0x10];                               // +0x0c
    __int64 *entries;                               // +0x1c
};

struct tagSYMBOL {
    tagSYMBOL *next;                                // 0x00
    char *name;                                     // 0x04
    tagMOD *module;                                 // 0x08
    unsigned field_c;                               // 0x0c
    char field_10[0xc];                             // 0x10
    int field_1c;                                   // 0x1c
    unsigned flags;                                 // 0x20
    char field_24[4];                               // 0x24
    unsigned hash;                                  // 0x28
    char field_2c[8];                               // 0x2c
    unsigned char field_34;                         // 0x34
    unsigned char field_35;                         // 0x35
    unsigned char field_36;                         // 0x36
    char field_37[4];                               // 0x37
    unsigned long flags_3b;                         // 0x3b
    unsigned char storageFlags;                     // 0x3f
    unsigned char flags_40;                         // 0x40
    unsigned char field_41;                         // 0x41
    unsigned char flags_42;                         // 0x42
    char field_43;                                  // 0x43
    void *field_44;                                 // 0x44
    char pad_48[0x10];                              // 0x48..0x58
    void *field_58;                                 // 0x58
    char pad_5c[0x52];                              // 0x5c..0xae
    unsigned char field_ae;                         // 0xae
};

struct tagPOGOINLINEE {
    tagCALLGRAPHCALLSITE *field_0;                   // +0x00
    tagPOGOINLINEE *field_4;                         // +0x04
    int field_8;                                    // +0x08
    int field_c;                                    // +0x0c
};

// The global counts scratch at 0x103fa958, as PogoInlineBenefit reads it.
struct PogoBenefitCounts {
    char pad_0[0x10];
    __int64 value;                                  // +0x10
    char pad_18[0x10];
    __int64 scaled;                                 // +0x28
};
PogoBenefitCounts g_103fa958;
#pragma pack(pop)

char *__fastcall getmem(unsigned pool, unsigned size);
tagPOGODATASET *__fastcall PogoPrepLocateDataSet(tagCALLGRAPHNODE *node, unsigned long id);
__int64 __fastcall PogoInlineBenefit(tagPOGODATASET *ds, tagCALLGRAPHNODE *a, tagSYMBOL *sym,
                                    tagCALLGRAPHCALLSITE *site, tagPOGODATASET *b,
                                    unsigned int n, int s);

// @ 0x10210f10 open 92% regalloc: sym takes ebx where the original keeps site in ebx and sym in edi; the LTCG-dead arguments of PogoInlineBenefit are still materialized
void __fastcall PogoInlineProcessCallSite(tagPOGODATASET *ds, tagCALLGRAPHNODE *node,
    tagPOGODATASET *ds2, tagSYMBOL *sym, tagCALLGRAPHCALLSITE *site,
    unsigned int n, tagPOGOINLINEE **out, int s, int *p)
{
    unsigned index = site->field_c;
    tagCALLGRAPHNODE *symNode = (tagCALLGRAPHNODE *)sym->field_58;
    tagPOGODATASET *counts;
    __int64 benefit;

    if ((sym->field_ae & 0x60) == 0x20) {
        __int64 value = 0;
        if ((int)(index - 1) >= 0 && index - 1 < ds2->node->pgd->num_entries)
            value = ds2->entries[index - 1];
        counts = (tagPOGODATASET *)&g_103fa958;
        g_103fa958.value = value;
        g_103fa958.scaled = (__int64)(unsigned)symNode->pgd->field_5c * value;
    } else {
        counts = PogoPrepLocateDataSet((tagCALLGRAPHNODE *)ds, ds2->field_8 + site->field_8);
    }
    benefit = PogoInlineBenefit(ds, node, sym, site, counts, n, s);
    if (benefit != 0 && (sym->field_ae & 0x60) == 0x20)
        ++*p;

    tagPOGOINLINEE *entry = (tagPOGOINLINEE *)getmem(8, sizeof(tagPOGOINLINEE));
    tagPOGOINLINEE *head = *out;
    entry->field_0 = site;
    entry->field_8 = (int)benefit;
    entry->field_c = (int)(benefit >> 32);

    tagPOGOINLINEE *prev = 0;
    tagPOGOINLINEE *item;
    for (item = head; item; prev = item, item = item->field_4) {
        if (item->field_c > entry->field_c)
            continue;
        if (item->field_c == entry->field_c && item->field_8 > entry->field_8)
            continue;
        if (item->field_8 != entry->field_8 || item->field_c != entry->field_c)
            break;
        if (item->field_0->field_8 < site->field_8)
            continue;
        break;
    }
    if (prev) {
        prev->field_4 = entry;
        entry->field_4 = item;
    } else {
        entry->field_4 = head;
        *out = entry;
    }
}


// Whether an opcode of a branch tuple is one of the real branch opcodes.
static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// @ 0x10211c00 open 93% regalloc: b stays in esi and the tuple in edi where the original has b in edi, the tuple in ebx and the worklist in esi; frame 0x20 against 0x24
int __fastcall PogoInlineThwartedPath(tagFUNC *f, tagBLOCK *b, tagBV *bv1, tagBV *bv2)
{
    tagBLOCKLIST *work;
    tagBLOCKLIST *node;
    tagBLOCK *marked;
    Tuple *p;
    Tuple *last;
    tagPROBEINFO *probe;
    tagPOGOBRANCHINFO *info;
    tagARC *taken;
    tagARC *notTaken;
    tagARC *arc;
    unsigned index;
    int isInverted;
    int inverted;
    int local;
    int result;

    work = 0;
    marked = 0;
    local = 0;
    result = 0;
    do {
        for (; b; b = PogoInlinePickFromWorklist(&work)) {
            if (b->get_flags() & 1)
                continue;
            b->set_flags(b->get_flags() | 1);
            for (p = b->first->next; p != b->field_20; p = p->next) {
                if (!(p->flags & TUPLE_IS_INSTR))
                    continue;
                if (PtInlThwartedTup(f, p, &local)) {
                    result = 1;
                    break;
                }
            }
            if (result)
                break;
            marked = 0;
            last = b->field_20->prev;
            if (last->kind == 0x11 && (last->field_3c || IsBranchOpcode(last->opcode))) {
                probe = (tagPROBEINFO *)last->field_28;
                if (probe) {
                    info = PogoLookupBranchInfo(probe);
                    if (info) {
                        index = 2 * probe->field_14 + probe->field_8;
                        isInverted = (info->field_c == 1);
                        inverted = PogoBranchInverted(last) != isInverted;
                        arc = 0;
                        if (SbvTestBit(bv1, index + 1)) {
                            FgTakenNotTaken(b, &taken, &notTaken);
                            arc = inverted ? notTaken : taken;
                        } else if (SbvTestBit(bv1, index)) {
                            FgTakenNotTaken(b, &taken, &notTaken);
                            arc = inverted ? taken : notTaken;
                        }
                        if (arc) {
                            marked = arc->destination;
                            FbvSetBit(bv2, marked->index);
                        }
                    }
                }
            }
            for (arc = b->arcs; arc; arc = arc->nextOut) {
                if (arc->destination != marked) {
                    node = MscListNew<tagBLOCKLIST>(0, &g_103fa220);
                    node->block = arc->destination;
                    node->next = work;
                    work = node;
                }
            }
        }
    } while (0);
    while (work) {
        node = work;
        work = node->next;
        node->next = g_103fa220;
        g_103fa220 = node;
    }
    return result;
}

// ---------------------------------------------------------------------------
// misc.obj: do_allotemp
// ---------------------------------------------------------------------------

struct tagSYMTAB;

enum tagSSR_TYPE { SSR_TEMP_SYM = 1 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };

#pragma pack(push, 1)
struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[0x14];                             // 0x04
    tagSYMTAB *symbols;                             // 0x18
};

// A key -> temporary symbol cache entry at thread offset 0xf5f8.
struct TempSymEntry {
    TempSymEntry *next;                             // 0x00
    tagSYMBOL *sym;                                 // 0x04
    unsigned long key;                              // 0x08
};

// A temporary symbol link at thread offset 0x108c0.
struct TempSymLink {
    TempSymLink *next;                              // 0x00
    tagSYMBOL *sym;                                 // 0x04
};
#pragma pack(pop)

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) TempSymEntry *tls_f5f8;
extern __declspec(thread) TempSymLink *tls_108c0;

tagSYMBOL *__fastcall symtablook(tagMOD *mod, tagSYMTAB *table, unsigned long key);
int __fastcall ssr_sizeof(tagSSR_TYPE type);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key);
void __fastcall SsrSegmap(tagSYMBOL *sym, int seg);
long __fastcall datalloc(tagSYMBOL *sym);
tagSYMBOL *__fastcall putsym(tagSYMTAB *table, tagSYMBOL *sym, PutSymFlags flags);
