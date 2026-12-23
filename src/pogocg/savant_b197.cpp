// POGO call-graph examination, path enumeration and inlining benefit (pogocg.obj).
// build: ltcg

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

#pragma pack(push, 1)
struct tagCALLGRAPHCALLSITE;
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHNODE;
struct tagBV;
struct tagSYM;

class BottomUpInformation {
public:
    tagBV *get_ipReturnedParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
    char pad[4];
};

struct tagSYMEXT {
    char pad_00[0x3c];
    int field_3c;                // 0x3c
};

struct tagSYMBOL {
    char pad_00[8];
    union {
        void *field_8;           // 0x08
        unsigned char byte_8;    // 0x08
    };
    tagSYMEXT *field_c;          // 0x0c
    char pad_10[0x10];
    unsigned field_20;           // 0x20
    char pad_24[0x17];
    unsigned field_3b;           // 0x3b
    char pad_3f[0x19];
    tagCALLGRAPHNODE *field_58;   // 0x58
    char pad_5c[0x24];
    tagSYMBOL *field_80;          // 0x80
    char pad_84[0x0a];
    int field_8e;                // 0x8e
    char pad_92[0x1c];
    unsigned flags_ae;           // 0xae
};

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;      // 0x00
    char pad_04[8];
    tagCALLGRAPHNODE *node;      // 0x0c
    tagCALLGRAPHCALLSITE *callees; // 0x10
    unsigned char field_14;      // 0x14
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;  // 0x00
    void *field_4;               // 0x04
    int field_8;                 // 0x08
    unsigned short field_c;      // 0x0c
    char pad_0e[2];
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;      // 0x00
    tagSYMBOL *sym;              // 0x04
    char pad_08[4];
    tagCALLGRAPHEDGE *callees;   // 0x0c
    char pad_10[0x34];
    tagCALLGRAPHEDGE *field_44;  // 0x44
    char pad_48[8];
    BottomUpInformation bu;      // 0x50
    char pad_54[0x6f];
    unsigned field_c3;           // 0xc3
    unsigned field_c7;           // 0xc7
    char pad_cb[0x0c];
    unsigned field_d7;           // 0xd7
    char pad_db[0x21];
    unsigned flags_fc;           // 0xfc
};
#pragma pack(pop)

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern tagCALLGRAPHNODE *g_103fa200;

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) void *tls_850;

extern char g_1003c6d4[];
extern char g_1003c70c[];
extern char g_1003c740[];

void __fastcall PogoCgPrePassNoLTCG(tagSYMBOL *sym);
int __fastcall PogoAlwaysInline(tagSYMBOL *sym);
char *__fastcall und_name_aux(tagSYMBOL *sym, int a2, int a3);
int __cdecl PogoPrint(int code, const char *fmt, ...);
void __fastcall PogoCgDontProbe(tagSYMBOL *sym);
void __fastcall CgRemoveCallees(tagCALLGRAPHNODE *node);
void __fastcall CgIdentifyRecursion();
void __fastcall CgBottomUpOrder(int);
void __fastcall PogoCgReadPGDCallgraphInfo();
void __fastcall PogoCgEnumCallGraphPaths();
void __fastcall PogoCgCreateThunk(tagSYMBOL *sym);
tagSYMBOL *__fastcall PogoCgDuplicateInternalSymbol(tagSYMBOL *sym);
class MTDependencyGraph {
public:
    void MarkForInstantiation(tagSYMBOL *sym);
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
void __fastcall PogoCgDetermineAttributes();

// @ 0x102086e0 open 83% other: the flags write keeps and 0x9f then or 0x20 (ours folds to and 0xbf), the bit-10 test shifts a register (ours tests memory), the frame has 8 unused bytes more, and the whole-program link drops the dead ecx load before MarkForInstantiation
void __fastcall PogoCgExamineCallGraph()
{
    tls_dd08 = 1;
    tls_1073c = PogoMasterFlag.value;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = sym->field_80) {
        if (!Ltcg.value)
            PogoCgPrePassNoLTCG(sym);
        unsigned flags = sym->flags_ae;
        if ((flags & 0x60) == 0x40 && !(flags & 0x100)) {
            tagCALLGRAPHNODE *node = sym->field_58;
            tagCALLGRAPHEDGE *edge = node->callees;
            if (edge && PogoAlwaysInline(edge->node->sym)) {
                PogoPrint(0x86, g_1003c6d4, und_name_aux(sym, 0, 1));
                sym->flags_ae &= ~0x60;
                sym->flags_ae |= 0x20;
                PogoCgDontProbe(sym);
                CgRemoveCallees(node);
            }
        }
    }
    if (!Ltcg.value) {
        CgIdentifyRecursion();
        CgBottomUpOrder(PogoMasterFlag.value == 1 || !FPogoAnyVirtualCallees.value);
    }

    CGnodes.value = 0;
    tagCALLGRAPHNODE **link = &CGnodes.value;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = sym->field_80) {
        tagCALLGRAPHNODE *node = sym->field_58;
        if (node) {
            *link = node;
            link = &node->next;
        }
    }
    *link = 0;

    if (PogoMasterFlag.value == 2 && (Ltcg.value || PogoIncrementalAllowed.value))
        PogoCgReadPGDCallgraphInfo();
    if (!PogoIncrementalAllowed.value || PogoMasterFlag.value == 1)
        PogoCgEnumCallGraphPaths();
    if (PogoMasterFlag.value == 0)
        return;

    tagCALLGRAPHNODE *node = CGnodes.value;
    int one = PogoMasterFlag.value == 1;
    while (node) {
        tagSYMBOL *sym = node->sym;
        tls_850 = sym->field_8;
        unsigned flags = sym->flags_ae;
        if (!(flags & 0x800)) {
            if (sym->field_8e == 0) {
                sym->flags_ae = flags | 0x100;
            } else if (!(flags & 0x100)) {
                int kind = ((sym->field_3b >> 10) & 1) ? 2 : 1;
                if (one) {
                    node->flags_fc |= 0x1000;
                    if (kind == 1) {
                        PogoCgCreateThunk(sym);
                    } else {
                        PogoPrint(0x86, g_1003c70c, und_name_aux(sym, 0, 1));
                        sym = PogoCgDuplicateInternalSymbol(sym);
                        g_MTDependencyGraph.value->MarkForInstantiation(sym);
                        node->field_c7 = -1;
                        node->sym = sym;
                        sym->field_3b &= ~0x400;
                    }
                }
            }
        }
        node = node->next;
    }
    PogoPrint(0x86, g_1003c740, g_103fa200->field_c3);
    PogoCgDetermineAttributes();
}

struct tagMOD;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;
extern void *g_103e5f4c;
extern char g_1003c618[];
extern char g_1003c79c[];
extern char g_1003c7c8[];
extern char g_1003c800[];

template <class T> T *__fastcall MscListNew(int pool, T **freeList);
template tagCALLGRAPHCALLSITE *__fastcall MscListNew<tagCALLGRAPHCALLSITE>(int, tagCALLGRAPHCALLSITE **);

void __fastcall PogoCgInitCallGraphPaths();
tagCALLGRAPHNODE *__fastcall CgAllocNode();
tagCALLGRAPHEDGE *__fastcall CgAllocCallee(tagCALLGRAPHNODE *node);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
__declspec(noreturn) void __cdecl fatal(int code, ...);
extern "C" __declspec(dllimport) void __cdecl PogoDbWriteModuleChecksum(unsigned checksum);
extern "C" __declspec(dllimport) unsigned __cdecl PogoDbReadModuleChecksum();

// @ 0x102083d0 open 85% regalloc: every instruction, call and stack slot matches; edge/last/site get ecx/ebx/edx where the original has edx/ecx/ebx, and the frame is 4 bytes smaller
void __fastcall PogoCgEnumCallGraphPaths()
{
    PogoCgInitCallGraphPaths();
    tagCALLGRAPHNODE *node;
    tagCALLGRAPHNODE **tail;
    unsigned count;
    for (node = CGnodes.value, tail = &CGnodes.value, count = 0; node; node = node->next) {
        tail = &node->next;
        count++;
    }

    g_103fa200 = CgAllocNode();
    for (node = CGnodes.value; node; node = node->next) {
        if (node->sym->flags_ae & 0x800) {
            node->flags_fc = (node->flags_fc & ~8u) | 4;
        } else {
            node->flags_fc &= ~0xcu;
            tagCALLGRAPHEDGE *edge = CgAllocCallee(node);
            edge->next = g_103fa200->callees;
            g_103fa200->callees = edge;
            node->field_44 = edge;
            edge->callees = MscListNew<tagCALLGRAPHCALLSITE>((int)g_103fa200, (tagCALLGRAPHCALLSITE **)&g_103e5f4c);
        }
    }
    *tail = g_103fa200;

    unsigned share = 0x1fffffff / (count + 1);
    int sum = 0;
    PogoPrint(0x86, g_1003c79c, count, share);

    unsigned checksum = 0;
    tagCALLGRAPHCALLSITE *site;
    unsigned last;
    tagCALLGRAPHEDGE *edge;
    for (node = CGnodes.value; node; node = node->next) {
        if (node->flags_fc & 0xc)
            continue;
        last = 1;
        for (edge = node->callees; edge; edge = edge->next) {
            if (edge->field_14 & 1)
                continue;
            unsigned base = edge->node->field_c3;
            for (site = edge->callees; site; site = site->next) {
                if (site->field_8 == -1)
                    continue;
                if (last + base > share + sum && node != g_103fa200) {
                    node->flags_fc |= 0x8000;
                    break;
                }
                if (last >= 0x3fffffff)
                    assert((const unsigned short *)g_1003c618, 0x970);
                site->field_8 = last;
                last += base;
            }
            if (node->flags_fc & 0x8000)
                break;
        }
        if (node->flags_fc & 0x8000) {
            PogoPrint(0x86, g_1003c7c8, und_name_aux(node->sym, 0, 1));
            for (edge = node->callees; edge; edge = edge->next)
                for (site = edge->callees; site; site = site->next)
                    site->field_8 = -1;
            last = 1;
        }
        checksum = (checksum << 5) | (checksum >> 27);
        sum += share - last;
        node->flags_fc = (node->flags_fc & ~8u) | 4;
        node->field_c3 = last;
        checksum ^= last;
    }

    PogoPrint(0x86, g_1003c800, g_103fa200->field_c3);
    *tail = 0;
    if (PogoMasterFlag.value == 1) {
        PogoDbWriteModuleChecksum(checksum);
    } else if (PogoDbReadModuleChecksum() != checksum) {
        tls_850 = ModListHead.value;
        fatal(0x133, PogoPGDName.value);
    }
}

enum tagMEMPOOL { MEMPOOL_9 = 9 };

#pragma pack(push, 1)
struct tagBV {
    unsigned field_0;            // 0x00
    unsigned char field_4;       // 0x04
};

struct tagINLITEM {
    char pad_00[7];
    unsigned field_7;            // 0x07
};

struct tagINLSAVINGS {
    char pad_00[4];
    unsigned count;              // 0x04
    char pad_08[0xc];
    int field_14;                // 0x14
    int field_18;                // 0x18
    int field_1c;                // 0x1c
    char pad_20[4];
    tagINLITEM *array[1];        // 0x24
};

struct TupleArg {
    char pad_00[0x10];
    unsigned field_10;           // 0x10
    char pad_14[0x35];
    unsigned char field_49;      // 0x49
};

class Tuple {
public:
    char pad_00[4];
    Tuple *next;                 // 0x04
    unsigned long opcode;        // 0x08
    unsigned char kind;          // 0x0c
    unsigned char flags_d;       // 0x0d
    char pad_0e[2];
    int field_10;                // 0x10
    char pad_14[0x10];
    tagSYMBOL *sym;              // 0x24
    TupleArg *field_28;          // 0x28
    Tuple *field_2c;             // 0x2c
    Tuple *src;                  // 0x30
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char op);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
};

struct tagBLOCK {
    char pad_00[0x1c];
    Tuple *first;                // 0x1c
    Tuple *last;                 // 0x20
};

struct tagBLOCKLIST {
    tagBLOCK *head;              // 0x00
    tagBLOCK *tail;              // 0x04
};

struct tagFUNC {
    tagSYMBOL *sym;              // 0x00
    tagSYMBOL *field_4;          // 0x04
    tagBLOCKLIST *blocks;        // 0x08
};
#pragma pack(pop)

extern __declspec(thread) int tls_eb4c;
extern __declspec(thread) int tls_eb48;
extern __declspec(thread) int tls_eb44;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
unsigned long __fastcall SbvCount(tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *edge, unsigned id);
tagINLSAVINGS *__fastcall InlBenefit(tagCALLGRAPHNODE *node, Tuple *t, tagFUNC *func, int flag);
char *__fastcall getmem(unsigned size, unsigned count);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned size);

// @ 0x10209450 open 94% regalloc: bv stays in ebx where the original counts in ebx and reloads bv from its slot; also test al,6 vs and eax,6, push eax vs push ecx for the InlBenefit callsite argument, and a frame 4 bytes smaller
void __fastcall PogoCgInlBenefit(tagFUNC *func)
{
    int count = 0;
    tagSYMBOL *sym = func->sym;
    tagCALLGRAPHNODE *node = sym->field_58;
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->field_4 = MEMPOOL_9;
    if (sym->field_58->bu.get_ipReturnedParamsBv()) {
        SbvCopy(bv, sym->field_58->bu.get_ipReturnedParamsBv());
        SbvAnd(bv, sym->field_58->bu.get_ipKillDerefParamsBv());
        count = SbvCount(bv);
        SbvCopy(bv, sym->field_58->bu.get_ipRefDerefParamsBv());
        SbvAnd(bv, sym->field_58->bu.get_ipKillDerefParamsBv());
    }

    int n = func->field_4 && SSGetBESym(func->field_4);
    for (Tuple *t = Tuple::FindNext(func->blocks->head->first, 0x17)->field_2c; t; t = t->next) {
        t->sym->field_c->field_3c = n;
        n++;
    }

    for (Tuple *t = func->blocks->head->first; t; t = t->next) {
        if (!(t->flags_d & 1))
            continue;
        if (bv->field_0 && t->src) {
            for (Tuple *s = t->src; s; s = s->next) {
                if (((1 << s->kind) & 6) && s->sym->byte_8 == 5
                    && SbvTestBit(bv, s->sym->field_c->field_3c))
                    count++;
            }
        }
        if (t->kind != 0xe)
            continue;
        TupleArg *arg = t->field_28;
        if (!arg || !(arg->field_49 & 8))
            continue;
        tagSYMBOL *callee = Tuple::GetCallFeSym(t);
        tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, callee);
        tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, arg->field_10);
        tagINLSAVINGS *savings = InlBenefit(edge->node, t, (tagFUNC *)site, 1);
        if (savings->count) {
            unsigned k = 0;
            for (unsigned i = 0; i < savings->count; i++) {
                if (savings->array[i]->field_7) {
                    if (i != k)
                        savings->array[k] = savings->array[i];
                    k++;
                }
            }
            savings->count = k;
        }
        if (savings->count
            || ((edge->node->sym->field_8e == 1 && !(edge->node->sym->field_20 & 0x2000))
                && ((savings->field_14 && tls_eb4c) || (savings->field_18 && tls_eb48)
                    || (savings->field_1c && tls_eb44)))) {
            unsigned size = savings->count * 4 + 0x24;
            void *p = getmem(5, size);
            site->field_4 = p;
            memcpy(p, savings, size);
        }
    }
    node->field_d7 = count;
}
