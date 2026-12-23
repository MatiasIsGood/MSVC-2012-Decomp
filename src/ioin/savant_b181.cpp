// build: /EHs-c-
// Batch 181: mapping a file into memory.

// The Win32 imports this file calls, with the stdcall names the original build uses.
extern "C" __declspec(dllimport) void *__stdcall CreateFileW(const unsigned short *name,
    unsigned long access, unsigned long share, void *security, unsigned long disposition,
    unsigned long flags, void *templateFile);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void *file, unsigned long *high);
extern "C" __declspec(dllimport) void *__stdcall CreateFileMappingW(void *file, void *security,
    unsigned long protect, unsigned long maxHigh, unsigned long maxLow, const unsigned short *name);
extern "C" __declspec(dllimport) void *__stdcall MapViewOfFile(void *mapping, unsigned long access,
    unsigned long offsetHigh, unsigned long offsetLow, unsigned long bytes);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;
extern AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;
extern AccessControlled<int (__fastcall *)(void), ValidateNoWorkerWrite> pfn_FreeOneMappedFile;

__declspec(noreturn) void __fastcall ilmap_error(unsigned short *msg, unsigned code);


// @ 0x100fbb50 open 87% layout: the profile moved the retry loop and the error blocks to the cold area and the plain build keeps them inline, so the walk pairs the int3 after ilmap_error with the retry head; the instructions themselves match
char *__fastcall FMapFile(unsigned short *name, unsigned int *pSize, unsigned int offset,
                          unsigned int length)
{
    void *hFile;
    void *hMap;
    char *view;
    unsigned long high;
    unsigned long size;

    hFile = CreateFileW(name, 0x80000000, 1, 0, 3, 0, 0);
    if (hFile == (void *)-1)
        ilmap_error(name, GetLastError());
    size = GetFileSize(hFile, &high);
    if (size == (unsigned long)-1) {
        CloseHandle(hFile);
        ilmap_error(name, GetLastError());
    }
    if (offset + length < size && length != 0)
        size = length;
    else
        size -= offset;
    if (pSize)
        *pSize = size;
    if (size == 0) {
        CloseHandle(hFile);
        return (char *)1;
    }
    hMap = CreateFileMappingW(hFile, 0, 2, 0, 0, 0);
    if (!hMap) {
        CloseHandle(hFile);
        ilmap_error(name, GetLastError());
    }
    view = (char *)MapViewOfFile(hMap, 4, 0, offset, size);
    while (!view) {
        if (!pfn_FreeOneMappedFile.value || !pfn_FreeOneMappedFile.value())
            break;
        view = (char *)MapViewOfFile(hMap, 4, 0, offset, size);
    }
    CloseHandle(hFile);
    CloseHandle(hMap);
    if (!view) {
        unsigned long err = GetLastError();
        if (g_fRetryOnFileMapFailure.value && (err == 8 || err == 0xe)) {
            g_fLowMemForFileMapping.value = 1;
            return 0;
        }
        ilmap_error(name, err);
    }
    return view;
}

// ---- sym.obj: garbage-collecting the back-end symbol table ----

struct tagSYMBOL;
struct tagBV;
struct tagSYMWALKDATA;

// A back-end symbol, 0x64 bytes (the fields the collector reads).
struct tagSYM {
    int field_0;                 // 0x00
    tagSYMBOL *symbol;           // 0x04
    unsigned char kind;          // 0x08
    unsigned char field_9;
    unsigned char flags;         // 0x0a
    unsigned char field_b;
    tagSYM *be_sym;              // 0x0c
    tagSYM *chain;               // 0x10
    char field_14[0xc];
    unsigned long key;           // 0x20
    char field_24[8];
    tagSYM *nextFree;            // 0x2c
    char field_30[0x34];
};

// A run of 0x64-byte symbols in one allocation.
struct tagSYMChunk {
    tagSYMChunk *next;           // 0x00
    tagSYM *end;                 // 0x04
    int field_8;                 // 0x08
    tagSYM first[1];             // 0x0c
};

// The function's symbol table: its chunks and the per-class free lists.
struct tagBESYMTAB {
    char field_0[0x10];
    tagSYMChunk *chunks;         // 0x10
    char field_14[0x18];
    tagSYM *freeTemps;           // 0x2c
    tagSYM *freeFrame;           // 0x30
    tagSYM *freeGlobals;         // 0x34
    tagSYM *freeOther;           // 0x38
    tagBV *frameKeys;            // 0x40
    tagBV *globalKeys;           // 0x44
    tagBV *field_48;             // 0x48
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned long flags;         // 0xe4
};

void __fastcall SymWalkFunction(tagFUNC *, void (__fastcall *)(tagSYMWALKDATA *), int);
void __fastcall SymMarkVisited(tagSYMWALKDATA *);
void __fastcall SSSetBESym(tagSYMBOL *, tagSYM *);
void __fastcall SbvClrBit(tagBV *, unsigned long);

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);
// The current symbol table, at TLS offset 0x11534: the original re-reads it at each use.
#define GC_SYMTAB(tls) (*(tagBESYMTAB **)((char *)(tls)[tls_index] + 8 + 0x1152c))

// Marks the symbols the function reaches, then frees the unreached ones back into their class lists.
// @ 0x10090610 open 81% regalloc: the TLS block sits in esi where the original has it in ebx (frame 0x14, not 0x18) and the switch is a compare tree where the original has a jump table
int __fastcall SymGarbageCollection(tagFUNC *func)
{
    int freed = 0;
    void **tlsArray = (void **)__readfsdword(0x2c);
    if ((func->flags & 0x80000) && !*(int *)((char *)tlsArray[tls_index] + 8 + 0x123ec))
        return 0;

    SymWalkFunction(func, SymMarkVisited, 0);


    for (tagSYMChunk *chunk = GC_SYMTAB(tlsArray)->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->first; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            if (s->kind != 3)
                continue;
            if (s->be_sym != s)
                continue;
            int reached = 0;
            for (tagSYM *p = s; p; p = p->chain) {
                if (p->flags & 2) {
                    p->flags &= ~2;
                    reached = 1;
                }
            }
            if (reached)
                continue;
            unsigned kind = s->kind;
            for (tagSYM *p = s; p; p = p->chain) {
                ++freed;
                if (p->symbol)
                    SSSetBESym(p->symbol, 0);
                unsigned long key = p->key;
                p->kind = 0x10;
                switch (kind) {
                case 3:
                    p->nextFree = GC_SYMTAB(tlsArray)->freeTemps;
                    GC_SYMTAB(tlsArray)->freeTemps = p;
                    break;
                case 4:
                case 5:
                    SbvClrBit(GC_SYMTAB(tlsArray)->frameKeys, key);
                    p->nextFree = GC_SYMTAB(tlsArray)->freeFrame;
                    GC_SYMTAB(tlsArray)->freeFrame = p;
                    break;
                case 7:
                case 8:
                    SbvClrBit(GC_SYMTAB(tlsArray)->globalKeys, key);
                    SbvClrBit(GC_SYMTAB(tlsArray)->field_48, key);
                    p->nextFree = GC_SYMTAB(tlsArray)->freeGlobals;
                    GC_SYMTAB(tlsArray)->freeGlobals = p;
                    break;
                case 9:
                case 10:
                case 11:
                    p->nextFree = GC_SYMTAB(tlsArray)->freeOther;
                    GC_SYMTAB(tlsArray)->freeOther = p;
                    break;
                default:
                    __assume(0);
                }
            }
        }
    }
    return freed;
}

// ---- list.obj: ending the module listing ----

#include <map>
#include <set>
#include <string>
#include "pool.h"

struct tagSYMBOL;
struct _iobuf;

// A module of the object being compiled (only the fields this function reads).
struct tagMOD {
    tagMOD *next;                // 0x00
    int field_4;                 // 0x04
    char field_8[0x394 - 8];
    unsigned char charflags;     // 0x394
};

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

extern int g_103e7f64;
extern __declspec(thread) tagSYMBOL *tls_850;     // current module
extern __declspec(thread) int tls_854;
extern __declspec(thread) tagSYMBOL *tls_989c;    // current segment
extern __declspec(thread) void *tls_98a4;         // listing callback table
extern __declspec(thread) int tls_123f4;          // non-zero for WVM functions

// The output buffer of one listed symbol, 0x28 bytes.
typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;
class LISTER_BUFFER {
public:
    struct ListBufferSorter {
        bool operator()(LISTER_BUFFER *, LISTER_BUFFER *) const;
    };
    tagSYMBOL *symbol;                           // +0
    ListerString text;                           // +4, 0x18 bytes
    unsigned char field_1c;
    unsigned char spilled;                       // +0x1d
    unsigned char pad_1e[2];
    unsigned length;                             // +0x20
    unsigned filepos;                            // +0x24
    void Unspill();
    void Print(_iobuf *) const;
    void operator delete(void *) {}
};

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                 UTCPoolAllocator<7, LISTER_BUFFER *> > ListBufferSet;
typedef std::map<tagMOD *, ListBufferSet, std::less<tagMOD *>,
                 UTCPoolAllocator<7, std::pair<tagMOD *, ListBufferSet> > > ListBufferMap;

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };
void __fastcall freemem(tagMEMPOOL);
tagSYMBOL *__fastcall LiPrintSegEnd(tagSYMBOL *);
void __fastcall LiPrintEnd();
void __fastcall LiInsertListerBuffer(void *, tagSYMBOL *);
void __fastcall walk_syms_with_context(int, void *, void (__fastcall *)(void *, tagSYMBOL *));
void *__fastcall sub_101ce7e0(tagMOD *);

// Prints what the modules buffered while they were listed, then frees the listing pool.
// @ 0x100f5450 open 75% inline: the STL constructors and destructors inline differently (_Buyheadnode and erase where the original calls _Tree_alloc and _Tidy), the frame is not 8-aligned, and the set iterator comparison is inlined
void __fastcall LiModuleEnd()
{
    if (g_103e7f64 == 0) {
        freemem((tagMEMPOOL)8);
        return;
    }
    {
        ListBufferMap buffers;
        tls_989c = LiPrintSegEnd(tls_989c);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls_854 = mod->field_4;
            if (mod->charflags & 1)
                buffers.insert(std::make_pair(mod, ListBufferSet()));
        }
        walk_syms_with_context(0, &buffers, LiInsertListerBuffer);
        for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
            tls_854 = mod->field_4;
            if (!(mod->charflags & 1))
                continue;
            tls_850 = (tagSYMBOL *)mod;
            ListBufferSet &set = buffers[mod];
            for (ListBufferSet::iterator it = set.begin(); it != set.end(); ++it) {
                LISTER_BUFFER *buf = *it;
                buf->Unspill();
                buf->Print((_iobuf *)sub_101ce7e0(mod));
                delete buf;
            }
            (*(void (__fastcall **)())((char *)tls_98a4 + 4))();
        }
        LiPrintEnd();
    }
    freemem((tagMEMPOOL)8);
}
