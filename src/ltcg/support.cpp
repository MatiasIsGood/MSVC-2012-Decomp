// Whole-program-link (LTCG) helpers in ltcg.obj.

char *getmem(unsigned pool, unsigned size);

struct tagSymbolData;
struct tagSYMBOL {
    char field_0[8];
    tagSymbolData *data;   // 0x8: the module this symbol belongs to
};
struct tagSymbolData {
    char field_0[0x2d8];
    unsigned __int64 token; // 0x2d8: the object-token pair (low and high)
};

// @ 0x101d1bf0 exact
void *__fastcall CoffGetNextSection(int);

void __fastcall LtcgSkipContrib(unsigned long count)
{
    for (; count; --count)
        CoffGetNextSection(0);
}

// @ 0x101d17e0 exact
void __fastcall LtcgGetSymToken(tagSYMBOL *sym, unsigned __int64 *token)
{
    *token = sym->data->token;
}

// A pair of symbols whose object-code size disagreed.
struct DiffSizeNode {
    DiffSizeNode *next;   // 0
    tagSYMBOL *a;         // 4
    tagSYMBOL *b;         // 8
};
extern DiffSizeNode *g_103e7f68;   // head of the list of disagreeing pairs

// @ 0x101d1b90 exact
void __fastcall LtcgRemoveFromDifferentSizeSymbolList(tagSYMBOL *sym)
{
    DiffSizeNode *prev = 0;
    DiffSizeNode *cur = g_103e7f68;
    while (cur && sym != cur->a && sym != cur->b) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
        return;
    if (prev)
        prev->next = cur->next;
    else
        g_103e7f68 = cur->next;
}

// @ 0x101d1690 exact
void __fastcall LtcgAddToDifferentSizeSymbolList(tagSYMBOL *a, tagSYMBOL *b)
{
    DiffSizeNode *node = (DiffSizeNode *)getmem(0x11, 0xc);
    node->a = a;
    node->b = b;
    node->next = g_103e7f68;
    g_103e7f68 = node;
}

struct tagOBJMAPLIST {
    tagOBJMAPLIST *next;   // 0
    tagOBJMAPLIST *prev;   // 4
    char field_8[4];
    unsigned field_c[8];       // 0xc
    unsigned field_2c[8];      // 0x2c
    unsigned field_4c[8];      // 0x4c
    unsigned field_6c[8];      // 0x6c
    unsigned field_8c[8];      // 0x8c
    unsigned field_ac[8];      // 0xac
};
int __fastcall LtcgMappingIsSubset(tagOBJMAPLIST *map, int a, int b);

// @ 0x101d18e0 exact
int __fastcall LtcgMappingIsSubset(tagOBJMAPLIST *map, int a, int b)
{
    unsigned startB = map->field_6c[b] - map->field_c[b] + map->field_2c[b];
    unsigned endA = map->field_4c[a] + map->field_6c[a];
    unsigned endB = map->field_8c[b] + startB;
    return (map->field_6c[a] >= startB) && (endA <= endB);
}

// @ 0x101d16c0 open regalloc: the original keeps `map` in ebx and needs no frame; the build spills it to [ebp-4]
int __fastcall LtcgFindMappingIndex(tagOBJMAPLIST *map, int count)
{
    for (int i = 0; i < 8; ++i) {
        if (i == count)
            return count;
        if (map->field_ac[i] == -1)
            return count;
        if (LtcgMappingIsSubset(map, count, i))
            return i;
    }
    return count;
}

tagSYMBOL *__fastcall ModFindL2GlobDefSymByName(char *name);

// @ 0x101d1920 exact
unsigned __int64 __fastcall LtcgObjtkFromSzSymbol(char *name)
{
    tagSYMBOL *sym = ModFindL2GlobDefSymByName(name);
    if (sym && sym->data)
        return sym->data->token;
    if (!sym)
        return (unsigned __int64)-1;
    return 0;
}

extern int g_103e7f8c;
extern char *g_103e7f88;

// @ 0x101d1950 open other: the original keeps a 4-byte stack home for `str` (push ecx / leave); the build has no frame
void __fastcall LtcgPatchMbyte(const char *str, int, int)
{
    if (g_103e7f8c) {
        const char *p = str;
        int i = 0;
        int n = 3;
        do {
            g_103e7f88[i] = *p;
            ++i;
            ++p;
        } while (--n);
    }
}

class rwlock {
public:
    void Release();
};
struct tagPCHFILELIST;
extern rwlock *global_symtab_lock;   // ?global_symtab_lock@@3PAVrwlock@@A

// ?PchList@@3V?$LockedAccess@PAUtagPCHFILELIST@@$E?global_symtab_lock@@3PAVrwlock@@A@@A
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;

class AutoWriteLock {
public:
    AutoWriteLock(rwlock *lock, char *file, int line) throw();
    ~AutoWriteLock() throw() { if (field_4) field_0->Release(); }
    rwlock *field_0;   // 0
    char field_4;      // 4
};

extern tagOBJMAPLIST *g_103e7f94;
extern tagOBJMAPLIST *g_103e7f98;

// @ 0x101d1b20 open schedule: the original pushes ecx for the lock ctor's file/line, saves map to esi
// afterwards, and stores g_103e7f94 before the destructor check; the build reorders all three
void __fastcall LtcgPromoteObj(tagOBJMAPLIST *map)
{
    AutoWriteLock lock(global_symtab_lock, (char *)map, (int)map);
    if (map->prev) {
        map->prev->next = map->next;
        if (map->next)
            map->next->prev = map->prev;
        else
            g_103e7f98 = g_103e7f98->prev;
    }
    map->next = g_103e7f94;
    map->prev = 0;
    g_103e7f94->prev = map;
    g_103e7f94 = map;
}

struct tagFILEMAPLIST {
    tagFILEMAPLIST *next;   // 0
    tagFILEMAPLIST *prev;   // 4
    char field_8[0xc];
    void *view;
    unsigned size;
    char field_1c[0x88];
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList;
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapListEnd;

// @ 0x101d1ab0 open schedule: same reorder as LtcgPromoteObj (ctor args pushed from esi instead of ecx, the head
// store moved after the destructor check); the list logic itself is byte-identical
void __fastcall LtcgPromoteFile(tagFILEMAPLIST *map)
{
    AutoWriteLock lock(global_symtab_lock, (char *)map, (int)map);
    if (map->prev) {
        map->prev->next = map->next;
        if (map->next)
            map->next->prev = map->prev;
        else
            FileMapListEnd.ptr = FileMapListEnd.ptr->prev;
    }
    FileMapListEnd.ptr->next = 0;
    map->prev = 0;
    map->next = FileMapList.ptr;
    FileMapList.ptr->prev = map;
    FileMapList.ptr = map;
}

extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void *);
extern unsigned g_103e7f9c; // mapped IL bytes
unsigned roundUp(unsigned) throw();

// @ 0x100f2210 forced 0,2,3,1
int LtcgUnmapAFile(tagFILEMAPLIST *file) throw()
{
    if (!file->view)
        return 0;
    UnmapViewOfFile(file->view);
    g_103e7f9c -= roundUp(file->size);
    file->view = 0;
    return 1;
}

// @ 0x100fd7c0 open frame: the original reserves an extra word and leaves the lock constructor's file and line arguments uninitialized
void LtcgAddToMappedILByteCount(unsigned bytes)
{
    AutoWriteLock lock(global_symtab_lock, 0, 0);
    g_103e7f9c += roundUp(bytes);
}

int __fastcall LtcgUnmapAnObj(tagOBJMAPLIST *, int) throw();

// @ 0x101d1c10 open schedule: the original pushes uninitialised ecx as the lock ctor's file/line, duplicates the
// inline destructor check at both returns and returns through eax; the build pushes explicit values and shares
// the destructor block
int __fastcall LtcgUnmapAFileOrAnObj()
{
    AutoWriteLock lock(global_symtab_lock, 0, 0);
    tagFILEMAPLIST *f = FileMapListEnd.ptr;
    for (; f; f = f->prev) {
        if (LtcgUnmapAFile(f))
            return 1;
    }
    tagOBJMAPLIST *o = g_103e7f98;
    for (; o; o = o->prev) {
        if (LtcgUnmapAnObj(o, 0))
            return 1;
    }
    return 0;
}

struct PchNode {
    PchNode *next;          // 0
    char field_4[0x18];
    void *field_1c;         // 0x1c: the owning module/token
};

struct PchTls {
    char field_0[0x850];
    void *field_850;
    void *field_854;
    char field_858[0x1000];
    char name_buf[0x1020];  // 0x1858
};
extern __declspec(thread) PchTls tls_0;

// @ 0x101d1bc0 exact
void __fastcall LtcgResetPCHContainer()
{
    PchNode *p = (PchNode *)PchList.ptr;
    if (!p)
        return;
    for (; p; p = p->next) {
        if (p->field_1c == tls_0.field_850)
            p->field_1c = 0;
    }
}

void __fastcall EncInit();
void __fastcall CoffCloseMetaData();
void __fastcall CoffCloseAllSections();

struct WinMdModule {
    WinMdModule *next;      // 0
    void *field_4;          // 4
    char field_8[0x390];
    unsigned field_398;     // 0x398
};

// ?ModListHead@@3V?$AccessControlled@PAUtagMOD@@VValidateNoWorkerWrite@@@@A
struct tagMOD;
class ValidateNoWorkerWrite { };
template <class T, class V> class AccessControlled {
public:
    T ptr;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

extern AccessControlled<int, ValidateNoWorkerWrite> AllocationGranularity;
char *__fastcall FMapFile(unsigned *a1, int *a2, int a3, int a4);
int __fastcall roundUp(int);
void __fastcall LtcgCachePolicy(unsigned, int);
void __fastcall LtcgAddToMappedILByteCount(unsigned);

// @ 0x101d1800 open regalloc: the original keeps `mapped` in ebx (pushed in the prologue) and the out pointer at
// [ebp-4], so it computes mapped-aligned directly; the build keeps `mapped` in ecx, spills it to [ebp-4] and saves
// ebx only in the branch, changing the else-block register and stack-slot choices
char *__fastcall LtcgMapILSection(unsigned short *out, tagOBJMAPLIST *map, int index, int *p4)
{
    int idx = index;
    index = 0;   // the argument's stack slot is reused as FMapFile's output
    int mapped = map->field_4c[idx];
    *p4 = mapped;
    if (map->field_ac[idx] == -1) {
        int other = LtcgFindMappingIndex(map, idx);
        if (other != idx) {
            unsigned base = map->field_6c[other] - map->field_c[other] + map->field_2c[other];
            map->field_ac[idx] = other;
            map->field_c[idx] = map->field_6c[idx] - base + map->field_2c[other];
            map->field_2c[idx] = map->field_2c[other];
        } else {
            unsigned size = map->field_6c[idx];
            unsigned aligned = size - size % AllocationGranularity.ptr;
            char *addr = FMapFile((unsigned *)out, &index, (int)aligned, roundUp((int)size + (mapped - (int)aligned)));
            if (idx != 7)
                LtcgCachePolicy(index, 0);
            map->field_2c[idx] = (unsigned)addr;
            map->field_c[idx] = (unsigned)addr - (int)aligned + size;
            map->field_ac[idx] = idx;
            map->field_8c[idx] = index;
            LtcgAddToMappedILByteCount(index);
        }
    }
    return (char *)map->field_c[idx];
}

// @ 0x101d1700 exact
void __fastcall LtcgGenerateWinMDOnly()
{
    EncInit();
    tls_0.field_850 = ModListHead.ptr;
    while (tls_0.field_850) {
        tls_0.field_854 = ((WinMdModule *)tls_0.field_850)->field_4;
        unsigned flags = ((WinMdModule *)tls_0.field_850)->field_398;
        if ((flags & 2) || ((flags & 8) && (int)flags >= 0))
            CoffCloseMetaData();
        tls_0.field_850 = ((WinMdModule *)tls_0.field_850)->next;
    }
    CoffCloseAllSections();
}

class CLinkData {
public:
    void *AllocBuffer(int len);   // __thiscall: this in ecx, len on stack
};
int __fastcall CoffGetFileNameLength(void *p);
void __fastcall CoffGetFileName(void *p, char *buf, unsigned len);

// @ 0x101d1760 exact
struct LtcgMod4 {
    char field_0[4];
    wchar_t *name;   // 4
};
struct IsymArg {
    char field_0[8];
    LtcgMod4 *mod;   // 8
};

// @ 0x101d17a0 exact
void __fastcall LtcgGetISymModuleName(unsigned __int64 input, void *output)
{
    wchar_t *p = ((IsymArg *)input)->mod->name;
    wchar_t *base = p + 1;
    while (*p++ != 0)
        ;
    int n = p - base;
    int *o = (int *)output;
    o[0] = (int)(((IsymArg *)input)->mod->name);
    o[1] = n * 2 + 2;
}

int __fastcall LtcgGetCOFFFileName(void *p, void *buf)
{
    if (*(int *)p == 1) {
        int len = CoffGetFileNameLength(p) + 1;
        char *dst = (char *)((CLinkData *)buf)->AllocBuffer(len);
        CoffGetFileName(p, dst, len);
        return 1;
    }
    return 0;
}

extern "C" size_t strlen(const char *);
#pragma intrinsic(strlen)

extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLoweredReader;

struct tagMOD {
    char field_0[4];
    void *field_4;          // 4
    void *field_8;          // 8
    char field_c[0x2cc];    // 0xc
    unsigned __int64 token; // 0x2d8
    char field_2e0[0xa8];   // 0x2e0
    unsigned flags_388;     // 0x388
    char field_38c[8];      // 0x38c
    unsigned flags_394;     // 0x394
    unsigned flags_398;     // 0x398
    char field_39c[0x14bc]; // 0x39c
    char name_buf[0x1020];  // 0x1858
};
struct tagMSILSymbol {
    char field_0[4];
    char *name;             // 4
};

tagMOD *__fastcall ModNew(unsigned short *name, int);
void __fastcall ModSetModuleFlags(tagMOD *);
void __fastcall LtcgBuildSegments();
void __fastcall MSILInit(tagMOD *mod, unsigned short *name, tagMSILSymbol **sym, unsigned short flag);
void __fastcall add_comment(int, char *);
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *dst, unsigned size, const char *src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *dst, unsigned size, const char *src);
extern const unsigned short g_10028758[];
extern const char g_100287ac[];
extern const char g_100287b4[];

// @ 0x101d1980 open regalloc: the original computes &sym in eax and pushes a dead ecx as MSILInit's flag before
// loading the module into ecx; the build loads the module first, pushes the flag from the dead token-high stack
// slot, and computes &sym afterwards, so the argument setup differs but the rest of the function is byte-identical
void *__fastcall LtcgProcessMSIlExe(unsigned short *name, unsigned long, unsigned long,
                                    unsigned __int64 token, unsigned short flag)
{
    tls_0.field_850 = ModNew(name, 1);
    ((tagMOD *)tls_0.field_850)->token = token;
    ((tagMOD *)tls_0.field_850)->flags_388 |= 2;
    ModSetModuleFlags((tagMOD *)tls_0.field_850);
    MSILLowered.ptr = MSILLoweredReader.ptr;
    ((tagMOD *)tls_0.field_850)->field_8 = ((tagMOD *)tls_0.field_850)->field_4;
    ((tagMOD *)tls_0.field_850)->flags_388 |= 4;
    ((tagMOD *)tls_0.field_850)->flags_398 |= 2;
    ((tagMOD *)tls_0.field_850)->flags_398 |= 1;
    ((tagMOD *)tls_0.field_850)->flags_394 &= 0xfffbffff;
    LtcgBuildSegments();
    unsigned *slot = (unsigned *)&token + 1;  // the token's high half is dead, so its slot holds sym
    int junk;
    MSILInit((tagMOD *)tls_0.field_850, name, (tagMSILSymbol **)slot, junk);
    tagMSILSymbol *sym = *(tagMSILSymbol **)slot;
    if (!sym)
        assert(g_10028758, 0x2ce);
    size_t len = strlen(sym->name);
    if (len + 7 >= 0x1020)
        assert(g_10028758, 0x2ce);
    char *buf = tls_0.name_buf;
    strcpy_s(buf, 0x1020, g_100287ac);
    strcat_s(buf, 0x1020, sym->name);
    add_comment(10, buf);
    add_comment(4, (char *)g_100287b4);
    return tls_0.field_850;
}
