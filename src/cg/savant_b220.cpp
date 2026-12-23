// cg.obj and cinfo.obj: entry-list ordering and native entry symbols.

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagCALLGRAPHEDGE;
struct tagSEGINFO;
struct tagCINFO;
struct tagGLOBALSTATE;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                  // 0x04
    tagGLOBALSTATE *field_8;     // 0x08
    tagSEGINFO *field_c;         // 0x0c
    char field_10[8];            // 0x10
    tagSYMBOL *field_18;         // 0x18
    int field_1c;                // 0x1c
    unsigned flags;              // 0x20
    unsigned field_24;           // 0x24
    unsigned field_28;           // 0x28
    char field_2c[8];            // 0x2c
    unsigned char field_34;      // 0x34
    char field_35;               // 0x35
    unsigned char field_36;      // 0x36
    char field_37[4];            // 0x37
    unsigned attributes;         // 0x3b
    char field_3f[0x15];         // 0x3f
    tagCINFO *cinfo;             // 0x54
    struct tagCALLGRAPHNODE *node; // 0x58
    unsigned field_5c;           // 0x5c
    char field_60[0x20];         // 0x60
    tagSYMBOL *next;             // 0x80
    tagSYMBOL **prevLink;        // 0x84
    unsigned field_88;           // 0x88
    char field_8c;               // 0x8c
    unsigned char field_8d;      // 0x8d
    char field_8e[4];            // 0x8e
    tagSYMBOL *entryData;        // 0x92
    char field_96[8];            // 0x96
    unsigned field_9e;           // 0x9e
    char field_a2[4];            // 0xa2
    unsigned field_a6;           // 0xa6
    char field_aa[8];            // 0xaa
    unsigned field_b2;           // 0xb2
};
#pragma pack(pop)

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;           // 0x04
    char field_8[4];
    tagCALLGRAPHEDGE *callees;   // 0x0c
    void *field_10;              // 0x10
    void *field_14;              // 0x14
    char field_18[0xb7];         // 0x18
    unsigned field_cf;           // 0xcf
    char field_d3[0x29];         // 0xd3
    unsigned flags_fc;           // 0xfc
};

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;    // 0x0c
    char field_10[4];
    unsigned char field_14;      // 0x14
};

// What a symbol's field_c points at (fields read at 0x5e and 0x62).
#pragma pack(push, 1)
struct tagSEGINFO {
    char field_0[0x5e];
    tagSEGINFO *field_5e;
    char field_62;
};
#pragma pack(pop)

// What a symbol's field_54 points at: the per-symbol cinfo record.
struct tagCINFO {
    tagSYMBOL *entry;            // 0x00
    char field_4[0xc];
    void *field_10;              // 0x10
};

class CallGraph {
public:
    void AssignTopologicalNodeIndices();
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
void __fastcall SsrSortInitializerEvalOrder(tagSYMBOL *, tagSYMBOL *);

// @ 0x10136260 open 85% regalloc: block layout and register reuse in the entry-list walk differ; the cold append path is inline in the build
void __fastcall CgBottomUpOrder(int sort)
{
    tagSYMBOL *first = 0;
    tagSYMBOL *first2 = 0;
    tagSYMBOL *tail = 0;
    tagSYMBOL *tail2 = 0;

    tagSYMBOL **link = &Eentry_list.value;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = sym->next) {
        tagSYMBOL **p = &sym->next;
        tagCALLGRAPHNODE *node = sym->node;
        if (node) {
            node->flags_fc &= ~0xC;
            link = p;
        } else {
            *link = sym->next;
            if (tail) {
                tail->next = sym;
                sym->prevLink = &tail->next;
            } else {
                first = sym;
                sym->prevLink = &first;
            }
            tail = sym;
        }
        sym = *p;
    }

    tagSYMBOL *sym;
    while (sym = Eentry_list.value) {
        tagSYMBOL **link2 = &Eentry_list.value;
        while (sym) {
            tagSYMBOL **p = &sym->next;
            tagSYMBOL *next = sym->next;
            tagCALLGRAPHNODE *node = sym->node;
            for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
                if (edge->field_14 & 1)
                    continue;
                tagCALLGRAPHNODE *callee = edge->callee;
                if (callee->flags_fc & 0xC)
                    continue;
                if (!(callee->symbol->attributes & 0x400)) {
                    link2 = p;
                    break;
                }
            }
            *link2 = sym->next;
            node->flags_fc = (node->flags_fc & ~8) | 4;
            if (sym->flags & 0x400000) {
                if (tail2) {
                    tail2->next = sym;
                    sym->prevLink = &tail2->next;
                } else {
                    first2 = sym;
                    sym->prevLink = &first2;
                }
                sym->field_8d &= ~4;
                tail2 = sym;
            } else if (!tail) {
                first = sym;
                sym->prevLink = &first;
                tail = sym;
            } else if (!PogoMasterFlag.value && node->field_cf > 0x6978) {
                *link2 = first;
                first->prevLink = link2;
                first = sym;
            } else {
                tail->next = sym;
                sym->prevLink = &tail->next;
                tail = sym;
            }
            sym = next;
        }
    }

    if (tail)
        tail->next = 0;
    Eentry_list.value = first;
    if (first)
        first->prevLink = &Eentry_list.value;
    if (tail2)
        tail2->next = 0;
    if (first2) {
        if (sort) {
            SsrSortInitializerEvalOrder(first2, tail);
        } else if (Eentry_list.value) {
            tail->next = first2;
            first2->prevLink = &tail->next;
        } else {
            Eentry_list.value = first2;
            first2->prevLink = &Eentry_list.value;
        }
    }
    if (CallGraphInstance.value)
        CallGraphInstance.value->AssignTopologicalNodeIndices();
}

// ---- CiCreateNativeEntrySymbol (cinfo.obj) ---------------------------------------------------

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);

struct tagGLOBALSTATE {
    char field_0[0x394];
    unsigned field_394;         // 0x394
    unsigned char flags_398;    // 0x398
};
struct tagTLSBlock {
    char field_0[0x848];
    tagGLOBALSTATE *state;       // 0x848
};

struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> ExtNumber;
extern tagSYMTAB Symtab0;

extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

extern __declspec(thread) char tls_8[];

char *getmem(unsigned pool, unsigned size);
bool __stdcall ConvertDName(const char *name, char *out, unsigned machine);
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
void SsrSegmap(tagSYMBOL *, int);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *, int);
char *pstrconcatdup(const char *left, const char *right, int);
tagSYMBOL *CiChangeManagedEntryToUnmanaged(tagSYMBOL *sym, tagSYMBOL *entry, int flag);
extern char g_10016380[];        // the "__t2m@" prefix

// @ 0x100ee1e0 open 81% frame: the original pads the frame (push ecx) and keeps the name buffer in ebp-8; it also extracts the attribute bits with shr/and where the build folds them into test
tagSYMBOL *__fastcall CiCreateNativeEntrySymbol(tagSYMBOL *sym, int)
{
    tagTLSBlock *tls = (tagTLSBlock *)tls_8;
    if (tls->state->flags_398 & 1)
        return 0;
    int native = (sym->attributes >> 15) & 1;
    if (native && sym->entryData)
        return sym->entryData;
    unsigned len = (unsigned)strlen(sym->name) + 1;
    char *name = getmem(MEMPOOL_4, len);
    if (!ConvertDName(sym->name, name, 0x8664))
        strcpy_s(name, len, sym->name);
    tagSYMBOL *entry = dupsym(sym, MEMPOOL_4);
    if (sym->field_34 == 4 && ((sym->attributes >> 15) & 1) && !((sym->attributes >> 10) & 1)) {
        if (sym->field_5c & 2) {
            entry->next = Eentry_list.value;
            Eentry_list.value = entry;
            entry->prevLink = &Eentry_list.value;
        } else {
            tagSYMBOL **link = &sym->next;
            entry->next = *link;
            if (*link)
                (*link)->prevLink = &entry->next;
            *link = entry;
            entry->prevLink = link;
        }
    }
    sym->attributes &= ~0x200;
    SSSetKey(entry, newkey());
    entry->field_36 &= 0xf8;
    entry->name = name;
    entry->flags = (entry->flags & 0xffdfefff) | 0x420;
    entry->cinfo->field_10 = 0;
    entry->attributes |= 0x20000;
    entry->cinfo->entry = sym;
    if ((sym->attributes >> 10) & 1) {
        entry->attributes &= 0xffff7bff;
        native = 0;
    }
    entry->field_24 = 0;
    if (native) {
        if (!sym->node) {
            entry->node = 0;
        } else {
            tagCALLGRAPHNODE *node = CgAddNode(entry, 0);
            struct CallSiteData {
                void *field_0;
                unsigned field_4;
                unsigned short field_8;
            } *site = (CallSiteData *)getmem(MEMPOOL_4, 0xc);
            node->field_14 = site;
            site->field_4 = sym->field_28;
            site->field_8 = 1;
        }
    }
    entry->field_5c &= 0xffff7cff;
    entry->field_88 = _InterlockedIncrement(&ExtNumber.value);
    if (sym->flags & 0x20)
        entry->field_c = sym->field_c->field_5e;
    sym->entryData = entry;
    entry->field_5c &= ~2;
    entry->field_9e = 0;
    entry->field_a6 = 0;
    SsrSegmap(entry, 0);
    if ((sym->flags & 0x20) && !sym->field_b2 && entry->field_c->field_62 != 1) {
        entry->name = pstrconcatdup(g_10016380, name, MEMPOOL_4);
        entry->field_8c |= 0x10;
    }
    sym->cinfo->entry = entry;
    if (native && !(sym->field_5c & 0x10000))
        CiChangeManagedEntryToUnmanaged(sym, entry, 0);
    return putsym(&Symtab0, entry, PUTSYM_DEFAULT);
}

// ---- WvmCheckFunc (mdmiscw.obj) --------------------------------------------------------------

struct tagFUNC {
    tagSYMBOL *symbol;
};
struct tagCILMETASCOPE;
struct MdTls {
    char field_0[0x848];
    tagGLOBALSTATE *field_850;   // 0x850
    char field_854[0xdd24 - 0x854];
    tagSYMBOL *field_dd24;       // 0xdd24
    char field_dd28[0x12410 - 0xdd28];
    int field_12410;             // 0x12410
    char field_12414[4];
    unsigned field_12418;        // 0x12418
};

extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern char g_100177cc[];
extern char g_1003b308[];

extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long,
                                                                  const char *, int, wchar_t *, int);
void warning(int, unsigned, const wchar_t *, ...);
void assert(const char *, unsigned);
int WvmGetUnsupportedMSIL(tagFUNC *func);
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *func);
void WvmMessage(int flags, int code, tagSYMBOL *sym);
int GetWarnLevel(int code);
void SetUserWarningLevel(short mod, short level);
void ResetUserWarningLevel(short mod, short level);
void IMetaDeleteMethodDef(tagCILMETASCOPE *scope, int, int);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned, int, int);

// @ 0x101ae9f0 open 81% frame: the original reserves 0xdc bytes of frame and reaches the shared message block from two places
int __fastcall WvmCheckFunc(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    unsigned attributes = sym->attributes;
    unsigned result = 1;
    if ((attributes >> 17) & 1) {
        if (memcmp(sym->name, g_100177cc, 8) == 0) {
            wchar_t buf[0x64];
            MultiByteToWideChar(0xfde9, 0, g_100177cc, 7, buf, 0x64);
            buf[7] = 0;
            warning(1, 0x2eb, buf);
        }
        return result;
    }
    MdTls *tls = (MdTls *)tls_8;
    if (DeferredDiagnosticPragma.value) {
        unsigned saved = tls->field_12418;
        tls->field_12418 |= WvmGetUnsupportedMSIL(func);
        unsigned unsupported = tls->field_12418 & 0x2c7e9;
        if (!unsupported) {
            if (tls->field_12410)
                return 0;
            tls->field_12418 = saved;
            return 1;
        }
        if (!(tls->field_850->flags_398 & 1)) {
            tls->field_12418 &= 0xfffd3816;
            tls->field_12418 |= WvmGetUnsupportedNativeFromMSIL(func);
            if (tls->field_12418 & 0x50810) {
                int level = GetWarnLevel(0x319);
                if (((tls->field_850->field_394 >> 7) & 7) < (unsigned)level) {
                    SetUserWarningLevel(0x319, 1);
                    WvmMessage(1, unsupported, sym);
                    ResetUserWarningLevel(0x319, level);
                }
                WvmMessage(0, tls->field_12418, sym);
                return 0;
            }
        }
        if ((sym->field_5c & 0x10000) && !(sym->field_8->flags_398 & 1))
            assert(g_1003b308, 0xa7e);
    }
    if (!(tls->field_dd24->field_5c & 0x10000) && !((attributes >> 20) & 1)) {
        tagSYMBOL *entry = CiCreateNativeEntrySymbol(sym, 0);
        CiChangeManagedEntryToUnmanaged(sym, entry, 1);
        if (sym->field_9e)
            IMetaDeleteMethodDef((tagCILMETASCOPE *)((char *)tls->field_850 + 0x2f4), 0, 0);
        return 0;
    }
    if (!((attributes >> 20) & 1)) {
        tls->field_12418 |= WvmGetUnsupportedMSIL(func);
        if (!(tls->field_12418 & 0x2c7e9))
            return 1;
    }
    if (tls->field_850->flags_398 & 1) {
        unsigned flags = tls->field_12418;
        WvmMessage(0, flags, sym);
        if (!((sym->attributes >> 20) & 1) && !(flags & 0x50810)) {
            tagSYMBOL *entry = CiCreateNativeEntrySymbol(sym, 0);
            CiChangeManagedEntryToUnmanaged(tls->field_dd24, entry, 0);
        }
        sym->field_5c &= ~0x20;
        if ((tls->field_850->flags_398 & 1) || (flags & 0x50810))
            return 0;
        if (!sym->entryData)
            return 0;
        RemoveOrPatchReloc(sym->entryData, 0, 0, 0);
        return 0;
    }
    unsigned saved = tls->field_12418;
    tls->field_12418 &= 0xfffd3816;
    unsigned unsupported = saved & 0x2c7e9;
    tls->field_12418 |= WvmGetUnsupportedNativeFromMSIL(func);
    if (tls->field_12418 & 0x50810) {
        if (!((tls->field_dd24->attributes >> 20) & 1)) {
            int level = GetWarnLevel(0x319);
            SetUserWarningLevel(0x319, 1);
            WvmMessage(1, unsupported, sym);
            ResetUserWarningLevel(0x319, level);
        }
        unsigned flags = tls->field_12418;
        WvmMessage(0, flags, sym);
        if (!((sym->attributes >> 20) & 1) && !(flags & 0x50810)) {
            tagSYMBOL *entry = CiCreateNativeEntrySymbol(sym, 0);
            CiChangeManagedEntryToUnmanaged(tls->field_dd24, entry, 0);
        }
        sym->field_5c &= ~0x20;
        if ((tls->field_850->flags_398 & 1) || (flags & 0x50810))
            return 0;
        if (!sym->entryData)
            return 0;
        RemoveOrPatchReloc(sym->entryData, 0, 0, 0);
        return 0;
    }
    if ((sym->attributes >> 20) & 1) {
        tls->field_12418 = saved;
        return 1;
    }
    tagSYMBOL *entry = CiCreateNativeEntrySymbol(sym, 0);
    CiChangeManagedEntryToUnmanaged(sym, entry, 1);
    if (sym->field_9e)
        IMetaDeleteMethodDef((tagCILMETASCOPE *)((char *)tls->field_850 + 0x2f4), 0, 0);
    WvmMessage(1, unsupported, sym);
    return 0;
}



