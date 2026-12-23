// @ 0x100649a0 open 84% regalloc: frame 0x14 vs 0xc and `size` stays in EDI instead of [ebp-4]; CanReadRealValue inlines with extra spills; the parameter area computes size%8 with the sign trick where the original keeps 8 in ECX and uses idiv; cold blocks (default alignment, Alloc_params=0xc, storage class 5) are laid out inline here
// datalloc: give a data symbol its home (frame, parameter area or segment); returns its size.
#include <stddef.h>
#include "bottomup.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

struct tagSYMBOL;
struct tagFUNC;
struct tagMOD;
struct tagCALLGRAPHNODE;
class MTDependencyGraph { public: char field_0[8]; unsigned char field_8; };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int offset;              // 0x18
    int size;                // 0x1c
    unsigned flags;          // 0x20
    char field_24[4];
    unsigned hash;           // 0x28
    char field_2c[8];
    unsigned char kind;      // 0x34
    char field_35[6];
    unsigned attributes;     // 0x3b
    unsigned char storage;   // 0x3f
    unsigned char field_40;  // 0x40: alignment in bits 4-7
    char field_41[0x17];
    void *info;              // 0x58
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;       // 0x00
    char field_4[0x64];
    tagSYMBOL *pad;          // 0x68
    char field_6c[0x78];
    unsigned flags;          // 0xe4
};

struct tagMOD {
    char field_0[0x396];
    unsigned char flags;     // 0x396
};

// The front-end symbol map entry.
struct MapEntry {
    MapEntry *next;          // 0x00
    tagSYMBOL *sym;          // 0x04
    void *beSym;             // 0x08
    unsigned char field_c;   // 0x0c: bit 1 isBottomUpSafe
    char field_d[3];
};

struct FESYMMAP {
    MapEntry *buckets[0x400];
};

// The thread block at offset 8 (fields here are relative to it).
struct TLS8 {
    char field_0[0x6dc];
    int field_6e4;                        // 0x6dc
    char field_6e8[0x848 - 0x6e0];
    tagMOD *module;                       // 0x848
    FESYMMAP symbols;                     // 0x850
    char field_1850[0xdcc8 - 0x1850];
    tagFUNC *func;                        // 0xdcc8
    char field_dccc[0xdcf8 - 0xdccc];
    int field_dd00;                       // 0xdcf8
    char field_dcfc[0xdd1c - 0xdcfc];
    tagSYMBOL *field_dd24;                 // 0xdd1c
};
extern __declspec(thread) char tls_0[];
extern __declspec(thread) TLS8 tls_8;
extern int tls_index;

struct AllotTls {
    char gap_dd14[0xdd14];
    long temp_base;                       // 0xdd14
    long allocParams;                     // 0xdd18
    char gap_11698[0x11698 - 0xdd1c];
    long default_align;                   // 0x11698
};
static __forceinline AllotTls *Allot() { return (AllotTls *)tls_0; }

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;

extern const unsigned short g_1003f1f8[];
extern const unsigned short g_1001b3e0[];
extern void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
extern void __declspec(noreturn) __cdecl fatal(int code, ...);

void __fastcall GSMakeArrayPad(tagFUNC *);
void __fastcall MscAddToSegment(tagSYMBOL *);

// ---------------------------------------------------------------------------
// allotemp / align_base, inlined by the original.
static __forceinline long align_base(long size, long mode, long align)
{
    if (mode == 2) {
        if (align > 1)
            return (size + 1) & ~1;
    } else if (mode == 1) {
        return size;
    }
    return (size + align - 1) & ~(align - 1);
}

static __forceinline long allotemp(long size, long align)
{
    long a = align;
    long aligned = size;
    if (!a)
        a = Allot()->default_align;
    else
        aligned = (size - 1 + a) & ~(a - 1);
    long result = align_base(Allot()->temp_base, aligned, a);
    long end = result + aligned;
    Allot()->temp_base = end;
    if (end > 0x7a120000)
        fatal(0x7e, g_1001b3e0);
    return result;
}

// ---------------------------------------------------------------------------
// GSMakeArrayPadIfNeeded / GSBufferCandidate, inlined by the original.
struct FunctionInfo {
    int field_0;
    tagSYMBOL *symbol;       // 0x04
    char field_8[0x48];
    BottomUpInformation bottomUp; // 0x50
};

static __forceinline int GSBufferCandidate(tagFUNC *func, tagSYMBOL *sym)
{
    if ((func->symbol->flags & 0x10000000) || !(sym->flags & 0x4000000))
        return 0;
    return (func->flags & 8) || sym->size > 4;
}

static __forceinline void GSMakeArrayPadIfNeeded(tagFUNC *func, tagSYMBOL *sym)
{
    if (sym->kind != 1)
        return;
    switch ((sym->storage >> 1) & 7) {
    case 1:
    case 3:
        break;
    default:
        return;
    }
    if (!(tls_8.module->flags & 1) || func->pad)
        return;
    if (!(tls_8.func->flags & 0x80000)) {
        tagSYMBOL *entry = tls_8.func->symbol;
        if (entry->flags & 0x80)
            return;
        if (entry->kind == 4 && (entry->attributes & 0x8000)) {
            FunctionInfo *info = (FunctionInfo *)entry->info;
            if (info->bottomUp.get_ipIsNoReturn())
                return;
        }
    }
    if (!(tls_8.func->symbol->flags & 0x400) && GSBufferCandidate(func, sym))
        GSMakeArrayPad(func);
}

// ---------------------------------------------------------------------------
static __forceinline MapEntry *Lookup(TLS8 *state, tagSYMBOL *sym)
{
    MapEntry *entry = state->symbols.buckets[sym->hash & 0x3ff];
    if (!entry)
        return 0;
    do {
        if (entry->sym == sym)
            break;
        entry = entry->next;
    } while (entry);
    return entry;
}

bool __forceinline BottomUpInformation::CanReadRealValue()
{
    if (!CGnodes.value || tls_8.field_dd00)
        return false;
    FunctionInfo *info = (FunctionInfo *)((char *)this - offsetof(FunctionInfo, bottomUp));
    tagSYMBOL *sym = info->symbol;
    TLS8 *state = (TLS8 *)(tls_0 + 8);
    if (!state || !state->field_6e4 ||
        (g_MTDependencyGraph.value->field_8 && (tls_8.field_dd24->flags & 0x400000)))
        return true;
    MapEntry *entry = Lookup(state, sym);
    int safe = 0;
    if (entry)
        safe = (entry->field_c >> 1) & 1;
    if (safe)
        return true;
    return false;
}

bool __forceinline BottomUpInformation::get_ipIsNoReturn()
{
    if (CanReadRealValue())
        return ipIsNoReturn;
    return false;
}

static __forceinline int AlignPad(int size, int align)
{
    int r = size % align;
    return r == 0 ? 0 : align - r;
}

long __fastcall datalloc(tagSYMBOL *sym)
{
    unsigned char kind = sym->kind;
    if (kind != 1 || (sym->flags & 0x800) != 0)
        return 0;
    int size = sym->size;
    switch ((sym->storage >> 1) & 7) {
    case 1:
        GSMakeArrayPadIfNeeded(tls_8.func, sym);
        sym->offset = allotemp(size, 1 << (sym->field_40 >> 4));
        sym->flags |= 0x800;
        return size;
    case 2:
    case 4:
        switch ((sym->attributes >> 5) & 0xf) {
        case 1:
        case 4:
            break;
        case 2:
            sym->flags |= 0x800;
            return size;
        case 3:
            if (!(sym->flags & 0x200)) {
                sym->flags |= 0x800;
                sym->storage = (sym->storage & 0xf5) | 4;
                return size;
            }
            sym->attributes = (sym->attributes & 0xfffffe3f) | 0x20;
            break;
        default:
            assert(g_1001b3e0, 0x20e);
        }
        break;
    case 3: {
        int align = 8;
        if (Allot()->allocParams == align && (tls_8.field_dd24->flags & 2) != 0)
            Allot()->allocParams = 0xc;
        sym->offset = Allot()->allocParams;
        size += AlignPad(size, align);
        Allot()->allocParams += size;
        sym->flags |= 0x800;
        return size;
    }
    case 5:
        if (!(sym->flags & 0x20)) {
            sym->flags |= 0x800;
            return size;
        }
        break;
    case 6: {
        unsigned seg = ((sym->attributes >> 5) & 0xf) - 1;
        if (seg != 0 && seg != 3)
            assert(g_1003f1f8, 0x1eb);
        break;
    }
    case 7:
        break;
    default:
        assert(g_1003f1f8, 0x22c);
    }
    MscAddToSegment(sym);
    sym->flags |= 0x800;
    return size;
}
