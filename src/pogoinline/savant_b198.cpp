// build: /GS
// PGD call-graph reading and the inlining benefit it decides on (pogocg.obj, pogoinline.obj).
#include <string.h>
#include <math.h>

#pragma pack(push, 1)

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};

struct tagCALLGRAPHCALLSITE;
struct tagCALLGRAPHEDGE;
struct tagBV;
struct tagPOGODATASET;
struct tagCALLGRAPHNODE;

// A symbol: its name (+4), its extended info (+0xc), its attributes (+0x3b), the call graph node it
// names (+0x58) and the PGD (+0x9e).
struct SymbolAttributes {
    unsigned low_0_9 : 10;
    unsigned isImport : 1;                          // bit 10
    unsigned low_11_14 : 4;
    unsigned partial : 1;                           // bit 15
    unsigned high : 16;
};
union SymbolAttributesWord {
    SymbolAttributes bits;
    unsigned all;
};
struct tagSYMEXT;
struct tagSYMBOL {
    char pad_0[4];
    char *name;                                     // +4
    char pad_8[4];
    tagSYMEXT *ext;                                 // +0xc
    char pad_10[0x10];
    unsigned field_20;                              // +0x20
    char pad_24[0x12];
    unsigned char field_36;                         // +0x36
    char pad_37[4];
    SymbolAttributesWord attributes;                // +0x3b
    char pad_3f[0x19];
    union {
        void *func;                                 // +0x58: a function's tuple stream
        tagCALLGRAPHNODE *cg;                                 // +0x58: its call graph node
    };
    unsigned char field_5c;                         // +0x5c
    char pad_5d[0x23];
    tagSYMBOL *field_80;                            // +0x80
    char pad_84[0xa];
    int field_8e;                                   // +0x8e
    char pad_92[0xc];
    struct Pgd *pgd;                                // +0x9e
    char pad_a2[0xc];
    unsigned field_ae;                              // +0xae
    char pad_b2[0x72];
};

// The front-end record a symbol points at (+0xc): its kind byte (+0x4b), a name record (+0x5e)
// and a flag byte (+0x62).
struct tagSYMEXT {
    char pad_0[0x4b];
    unsigned char field_4b;                         // +0x4b
    char pad_4c[0x12];
    struct NameRecord *field_5e;                    // +0x5e
    unsigned char field_62;                         // +0x62
};
struct NameRecord {
    char pad_0[4];
    char *name;                                     // +4
};

// A word of flags, with the one bit the PGD reader sets.
union FlagsWord {
    unsigned all;
    struct {
        unsigned low_0_11 : 12;
        unsigned f12 : 1;
        unsigned high : 19;
    } bits;
};

// A call graph node of the compiler: the call graph node it links to (+4), its first edge (+0xc),
// a 64-bit count (+0x10), its value array (+0x18), its weight (+0x20), a 64-bit pair (+0x28),
// the arc count (+0x5c), a symbol count (+0x8e), the PGD (+0x9e), flags (+0xae) and the flags
// word (+0xfc).
struct tagCALLGRAPHNODE {
    char pad_0[4];
    tagCALLGRAPHNODE *field_4;                                // +4
    void *field_8;                                  // +8
    tagCALLGRAPHEDGE *callees;                       // +0xc
    __int64 count;                                  // +0x10
    __int64 *field_18;                              // +0x18
    int field_1c;                                   // +0x1c
    unsigned field_20;                              // +0x20
    char pad_24[4];
    __int64 field_28;                               // +0x28
    char pad_30[0x2c];
    int field_5c;                                   // +0x5c
    char pad_60[0x2e];
    int field_8e;                                   // +0x8e
    char pad_92[0xc];
    struct Pgd *pgd;                                // +0x9e
    char pad_a2[0xc];
    unsigned field_ae;                              // +0xae
    char pad_b2[0x15];
    unsigned field_c7;                              // +0xc7
    unsigned field_cb;                              // +0xcb
    char pad_cf[4];
    unsigned field_d3;                              // +0xd3
    unsigned field_d7;                              // +0xd7
    char pad_db[0x21];
    FlagsWord flags;                                // +0xfc
};

// One call graph node as the PGD database hands it out.
struct DbNode {
    int id;                                         // +0
    unsigned char field_4;                          // +4
    char pad_5[7];
    int field_c;                                    // +0xc
    int field_10;                                   // +0x10
    int field_14;                                   // +0x14
    int field_18;                                   // +0x18
};

// The PGD: its entry count (+0x18), three bit vectors (+0x20..+0x2c), the symbol array (+0x38),
// the arc count (+0x5c) and a flag word (+0x6c).
struct Pgd {
    char pad_0[0x18];
    unsigned num_entries;                           // +0x18
    struct tagBV *field_1c;                         // +0x1c
    struct tagBV *field_20;                         // +0x20
    struct tagBV *field_24;                         // +0x24
    struct tagBV *field_28;                         // +0x28
    unsigned field_2c;                              // +0x2c
    char pad_30[8];
    void *field_38;                                 // +0x38
    char pad_3c[0x20];
    unsigned field_5c;                              // +0x5c
    char pad_60[0xc];
    unsigned short field_6c;                        // +0x6c
};

// One entry of a call graph edge's site list.
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;                     // +0
    void *field_4;                                  // +4
    int field_8;                                    // +8
    unsigned short field_c;                         // +0xc
    char pad_e[2];
};

// One edge of the call graph: the next edge (+0), its site list (+0x10), a flag byte (+0x14).
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;                         // +0
    char pad_4[0xc];
    tagCALLGRAPHCALLSITE *callees;                   // +0x10
    unsigned char field_14;                         // +0x14
};

// What PogoDbReadCallGraphCallee returns.
struct CallGraphCallee {
    int field_0;                                    // +0
    int id;                                         // +4
    int field_8;                                    // +8
    char pad_c[4];
    struct CalleeRecord *field_10;                   // +0x10
};

// The record a callee carries at +0x10.
struct CalleeRecord {
    int field_0;                                    // +0
    int field_4;                                    // +4
    int field_8;                                    // +8
    int field_c;                                    // +0xc
    int field_10;                                   // +0x10
    int field_14;                                   // +0x14
    int field_18;                                   // +0x18
    int field_1c[1];                                // +0x1c
};

// The copy of it that a call site keeps.
struct CalleeRecordCopy {
    int field_0;                                    // +0
    int field_4;                                    // +4
    int field_8;                                    // +8
    int field_c;                                    // +0xc
    int field_10;                                   // +0x10
    int field_14;                                   // +0x14
    int field_18;                                   // +0x18
    int field_1c;                                   // +0x1c
    int field_20;                                   // +0x20
    int data[1];                                    // +0x24
};

// A module of the module list: the next one (+0), a value (+4) and its name (+8).
struct tagMOD {
    tagMOD *next;                                   // +0
    int field_4;                                    // +4
    char *name;                                     // +8
};

// The versioned record PogoDbUpdateHistory reads: ten words, the version at +0x20.
struct History {
    int field_0[8];
    int field_20;                                   // +0x20
    int field_24[1];
};

// The compiler's thread block, reached through fs:[0x2c][tls_index].
struct TlsContext {
    char pad_0[0x84c];
    int field_84c;                                  // +0x84c
};
struct ThreadBlock {
    int field_0[2];
    TlsContext context;                             // +8
    char pad_858[0xdd24 - 0x858];
    tagSYMBOL *tls_dd24;                            // +0xdd24
};

// A function: its PGD (+0x9e) and a flag word (+0xb3).
struct tagFUNC {
    char pad_0[0x9e];
    struct Pgd *pgd;                                // +0x9e
    char pad_a2[0x11];
    unsigned field_b3;                              // +0xb3
};

// The record a call site points at: a size (+0), an entry count (+4), the entries (+0xc, 8 bytes
// each) and the weights the benefit adds up (+0x14..+0x20).
struct SiteEntry {
    short field_0;                                  // +0
    short field_4;                                  // +4
};
struct SiteRecord {
    int field_0;                                    // +0
    int count;                                      // +4
    char pad_8[4];
    SiteEntry entries[1];                           // +0xc
};
struct SiteWeights {
    char pad_0[0x14];
    int field_14;                                   // +0x14
    int field_18;                                   // +0x18
    int field_1c;                                   // +0x1c
    int field_20;                                   // +0x20
};

#pragma pack(pop)

extern "C" __declspec(dllimport) void __stdcall PogoDbOpenCallGraph(void **handle);
extern "C" __declspec(dllimport) DbNode *__stdcall PogoDbReadCallGraphNode(DbNode *node);
extern "C" __declspec(dllimport) CallGraphCallee *__stdcall PogoDbReadCallGraphCallee(CallGraphCallee *callee, DbNode *node);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseCallGraph();

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;

tagSYMBOL *__fastcall PogoCgMapPogoSymIdToSsr(unsigned long id);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *edge, unsigned id);
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freemem(unsigned pool);

// @ 0x10209990 open 92% regalloc: the original saves ebx/esi/edi at entry while this build shrink-wraps them, and reads the +0x3b attribute with shr/and where this build folds it to `test`; the callee-record copy matches instruction for instruction.
void __fastcall PogoCgReadPGDCallgraphInfo()
{
    void *handle;
    DbNode *node;
    tagSYMBOL *sym;
    tagCALLGRAPHNODE *cg;
    unsigned max;
    CallGraphCallee *callee;
    tagSYMBOL *entry;
    tagCALLGRAPHEDGE *edge;
    tagCALLGRAPHCALLSITE *site;
    CalleeRecordCopy *copy;
    CallGraphCallee **array;

    PogoDbOpenCallGraph(&handle);

    node = PogoDbReadCallGraphNode(0);
    while (node) {
        sym = PogoCgMapPogoSymIdToSsr(node->id);
        if (sym && sym->attributes.bits.partial) {
            cg = sym->cg;
            if (cg && !(cg->flags.all & 0x10000) && (cg->flags.all & 0x2000)) {
                max = 0;
                if (Ltcg.value) {
                    cg->field_d3 = node->field_14;
                    cg->field_d7 = node->field_18;
                    cg->field_cb = node->field_10;
                    cg->flags.bits.f12 = node->field_4 & 1;
                    for (callee = PogoDbReadCallGraphCallee(0, node); callee;
                         callee = PogoDbReadCallGraphCallee(callee, node)) {
                        if (callee->id - 1 >= 0 && (unsigned)(callee->id - 1) < cg->pgd->num_entries)
                            entry = ((tagSYMBOL **)cg->pgd->field_38)[callee->id - 1];
                        else
                            entry = 0;
                        if (!entry)
                            continue;
                        edge = PogoCgFindCallGraphCallee(cg, entry);
                        if (!edge)
                            continue;
                        site = PogoCgFindCallGraphCallSite(edge, callee->id);
                        if (!site)
                            continue;
                        if (callee->field_10) {
                            copy = (CalleeRecordCopy *)getmem(0x14, callee->field_10->field_18 * 8 + 0x24);
                            copy->field_10 = callee->field_10->field_0;
                            copy->field_14 = callee->field_10->field_4;
                            copy->field_18 = callee->field_10->field_8;
                            copy->field_1c = callee->field_10->field_c;
                            copy->field_20 = callee->field_10->field_10;
                            copy->field_0 = callee->field_10->field_14;
                            copy->field_4 = callee->field_10->field_18;
                            if (copy->field_4)
                                memcpy(copy->data, callee->field_10->field_1c, copy->field_4 * 8);
                            site->field_4 = copy;
                        } else
                            site->field_4 = 0;
                    }
                }
                if (PogoIncrementalAllowed.value) {
                    cg->field_c7 = node->field_c;
                    for (tagCALLGRAPHEDGE *p = cg->callees; p; p = p->next)
                        for (tagCALLGRAPHCALLSITE *q = p->callees; q; q = q->next)
                            if (q->field_c > max)
                                max = q->field_c;
                    if ((cg->flags.all & 0x2000) && max) {
                        array = (CallGraphCallee **)getmem(8, max * 4 + 4);
                        for (callee = PogoDbReadCallGraphCallee(0, node); callee;
                             callee = PogoDbReadCallGraphCallee(callee, node))
                            if ((unsigned)callee->id <= max)
                                array[callee->id] = callee;
                        for (tagCALLGRAPHEDGE *p = cg->callees; p; p = p->next) {
                            if (p->field_14 & 1)
                                continue;
                            for (tagCALLGRAPHCALLSITE *q = p->callees; q; q = q->next) {
                                CallGraphCallee *c = array[q->field_c];
                                if (c)
                                    q->field_8 = c->field_8;
                                else
                                    q->field_8 = -1;
                            }
                        }
                        freemem(8);
                    }
                }
            }
        }
        node = PogoDbReadCallGraphNode(node);
    }
    if (PogoIncrementalAllowed.value)
        PogoDbCloseCallGraph();
}

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;

extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)
extern "C" int __tls_index;                         // the module's TLS slot index

extern "C" __declspec(dllimport) void __stdcall PogoDbSetLogicalModuleFromName(char *name);
extern "C" __declspec(dllimport) void __stdcall PogoDbUpdateHistory(char *history, void *name);

void __fastcall PogoCgAddImportEntries();
void __fastcall PogoModuleInit(tagMOD *mod, unsigned short *p);
void __fastcall PogoCgDontProbe(tagSYMBOL *sym);
tagCALLGRAPHNODE *__fastcall CgAddNode(tagSYMBOL *sym, int n);
int __fastcall InlCanInlineDllImport(tagSYMBOL *sym, int n);
int __fastcall PogoMightInline(tagSYMBOL *sym);
int __cdecl PogoPrint(int code, const char *fmt, ...);
unsigned long __fastcall PogoCgBuildPogoSymIdToSsrMap();

// The compiler's thread block: fs:[0x2c] indexed by the module's TLS slot.
#define THREAD ((ThreadBlock *)((void **)__readfsdword(0x2c))[__tls_index])

// @ 0x10208f60 open 70% frame: 0x30 bytes of locals against 0x3c; the TLS context base is folded into the displacement ([base+0x854] against base+8 then [ebx+0x84c]), the history record is zeroed in pieces, and the symbol decision block is laid out and merged differently.
void __fastcall PogoCgInitCallGraph()
{
    ThreadBlock *tls = THREAD;

    PogoCgAddImportEntries();

    if (Ltcg.value) {
        if (PogoMasterFlag.value == 1) {
            History history = {0};
            history.field_20 = 3;
            for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
                tls->context.field_84c = mod->field_4;
                PogoDbSetLogicalModuleFromName(mod->name);
                PogoDbUpdateHistory((char *)&history, mod->name);
            }
        }
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls->context.field_84c = mod->field_4;
            PogoModuleInit(mod, 0);
        }
    }

    EntryOrderList.value = 0;
    NoCodeGenPass.value = 1;
    tls->tls_dd24 = Eentry_list.value;
    while (tls->tls_dd24) {
        if (FPogoNtoskrnl.value) {
            if (memcmp(tls->tls_dd24->name, ".KeRaiseIrql", 0xd) == 0
                || memcmp(tls->tls_dd24->name, ".KfRaiseIrql", 0xd) == 0
                || memcmp(tls->tls_dd24->name, ".KeLowerIrql", 0xd) == 0) {
                PogoCgDontProbe(tls->tls_dd24);
                tls->tls_dd24->field_ae |= 0x80;
            }
        }

        if (FPogoKmode.value) {
            tagSYMEXT *ext = tls->tls_dd24->ext;
            if (ext && ext->field_4b == 7 && (ext->field_62 == 5 || ext->field_62 == 8)) {
                NameRecord *rec = ext->field_5e;
                if (rec && (memcmp(rec->name, "INITPTGD", 9) == 0 || memcmp(rec->name, "INITKDBG", 9) == 0)) {
                    PogoCgDontProbe(tls->tls_dd24);
                    tls->tls_dd24->field_ae |= 0x80;
                }
            }
        }

        if (memcmp(tls->tls_dd24->name, "DllMain", 8) == 0) {
            PogoCgDontProbe(tls->tls_dd24);
            tls->tls_dd24->field_ae |= 0x80;
        }

        tagCALLGRAPHNODE *node = tls->tls_dd24->cg;
        if (!node) {
            node = CgAddNode(tls->tls_dd24, 0);
            node->field_18 = 0;
            node->field_1c = 0;
        }

        tagSYMBOL *sym = tls->tls_dd24;
        int mark = 0;
        int notInlined = 0;
        int done = 0;
        const char *why = 0;
        if (sym->field_5c & 0x20) {
            if ((sym->attributes.all >> 10) & 1) {
                if (sym->field_8e == 0) {
                    if (!InlCanInlineDllImport(sym, 1)) {
                        if (sym->field_20 & 0x400000) {
                            mark = 1;
                        } else if (sym->field_20 & 0x400) {
                            why = "naked";
                            mark = 1;
                        } else if (PogoMightInline(sym)) {
                            done = 1;
                        } else {
                            why = "inlining prohibited";
                            notInlined = 1;
                        }
                    } else if (!(sym->field_36 & 1)) {
                        why = "unreferenced import";
                        mark = 1;
                    } else {
                        done = 1;
                    }
                }
            } else if (sym->field_20 & 0x400000) {
                mark = 1;
            } else if (sym->field_20 & 0x400) {
                why = "naked";
                mark = 1;
            } else if (PogoMightInline(sym)) {
                done = 1;
            } else {
                why = "inlining prohibited";
                notInlined = 1;
            }
        }
        if (!mark && !notInlined && !done) {
            if (Ltcg.value == 0 && (sym->field_20 & 0x2000) && !(sym->attributes.all & 0x400))
                notInlined = 1;
            else
                mark = 1;
        }
        if (mark) {
            node->flags.all |= 0x10000;
            PogoCgDontProbe(tls->tls_dd24);
            tls->tls_dd24->field_ae |= 0x80;
            if (why)
                PogoPrint(0x7f, "WRN:\t%s (%s) not profiled\n", tls->tls_dd24->name, why);
        } else if (notInlined) {
            tls->tls_dd24->field_ae |= 0x100;
            if (why)
                PogoPrint(0x7f, "WRN:\t%s (%s) won't be inlined\n", tls->tls_dd24->name, why);
        }

        node->pgd = (Pgd *)getmem(0x14, 0x6e);
        tls->tls_dd24 = tls->tls_dd24->field_80;
    }
    if (PogoMasterFlag.value == 2)
        PogoCgBuildPogoSymIdToSsrMap();
    NoCodeGenPass.value = 0;
}

extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineSpeedSizeRatio;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
int __fastcall ValidateInlineeSwitches(tagMOD *mod, tagSYMBOL *sym);
int __fastcall InlSetParentFlags(int a, int b, int c, int d, int e, int f, int g);
int __fastcall InlCheckInlineeAttribs(tagFUNC *f, tagSYMBOL *s, int a, int b, int c, int d);
int __fastcall PogoInlineOverhead(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b);
unsigned __fastcall PogoInlineFoldableNum(tagCALLGRAPHNODE *node, short a, short b);
int __fastcall PogoInlineBusyTest(__int64 a, __int64 b, double c);

// @ 0x1020f7c0 open 87% frame: 0x1c bytes of locals against 0x28, so values spill to other slots; the log term comes out as log/ftol2_sse where the original has __CIlog/__ftol2, and the 64-bit products are ordered differently.
__int64 __fastcall PogoInlineBenefit(tagPOGODATASET *ds, tagCALLGRAPHNODE *a, tagSYMBOL *sym, tagCALLGRAPHCALLSITE *site,
                                    tagPOGODATASET *ds2, unsigned n, int s)
{
    tagCALLGRAPHNODE *b = (tagCALLGRAPHNODE *)ds2;
    __int64 x = a->field_d7;
    tagFUNC *func = (tagFUNC *)sym->func;
    unsigned bit = site->field_c - 1;
    if (FbvTestBit(a->pgd->field_1c, bit))
        return 0;
    int b1 = a->pgd->field_28 && FbvTestBit(a->pgd->field_28, bit);
    int b2 = a->pgd->field_24 && FbvTestBit(a->pgd->field_24, bit);
    int b3 = a->pgd->field_20 && FbvTestBit(a->pgd->field_20, bit);
    if (!ValidateInlineeSwitches((tagMOD *)a->field_4->field_8, sym))
        return 0;
    int flags = InlSetParentFlags(s, 0, (func->pgd->field_6c >> 1) & 1, b3, b2, b1, 0);
    if (!InlCheckInlineeAttribs(func, sym, func->pgd->field_6c & 1, 0, func->field_b3 & 1, flags))
        return 0;
    if (sym->field_5c & 0x2000)
        return -4;
    int threshold = PogoInlineThreshold.value;
    if (threshold == 0)
        return 0;
    int size = b ? b->field_20 : func->pgd->field_5c;
    size -= PogoInlineOverhead(0, (tagCALLGRAPHNODE *)func);
    if ((sym->field_ae & 0x60) == 0x40)
        return -2;
    if (size <= 0)
        return -3;
    if (func->pgd->field_5c < 6)
        return -1;
    if (!b)
        return 0;
    if (threshold == 100)
        return -4;
    __int64 count = b->count;
    if (!count)
        return 0;
    __int64 total = (__int64)PogoInlineOverhead(0, (tagCALLGRAPHNODE *)func) * count;
    __int64 sum = ((__int64)PogoInlineOverhead((tagCALLGRAPHNODE *)func, 0) + (int)log((double)x * 10.0 + 1.0)) * count;
    SiteRecord *rec = (SiteRecord *)site->field_4;
    if (rec) {
        for (int i = 0; i < rec->count; i++) {
            int idx = PogoInlineFoldableNum((tagCALLGRAPHNODE *)func, rec->entries[i].field_0, rec->entries[i].field_4);
            if (idx == -1)
                continue;
            if (idx >= 0 && (unsigned)idx < b->field_4->pgd->field_2c)
                sum += b->field_18[idx];
        }
        size -= rec->field_0;
        if (size <= 0)
            return -3;
        if (sym->field_8e == 1 && !(sym->field_20 & 0x2000) && (sym->field_20 & 0x20) && OptRef.value) {
            SiteWeights *w = (SiteWeights *)rec;
            __int64 v = (__int64)w->field_20 * 6 + (__int64)w->field_1c * 2 + (__int64)w->field_14 * 4 + w->field_18;
            sum += v * b->field_28 / size;
        }
    }
    double d = (double)size * 100.0 / (double)PogoPrepTotalStaInst.value;
    if (!PogoInlineBusyTest((__int64)PogoInlineSpeedSizeRatio.value * sum, PogoPrepTotalDynInst.value, d))
        return 0;
    return sum;
}
