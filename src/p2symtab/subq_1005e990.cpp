// build: ltcg /GS /EHs-c-
#include "symtab.h"

// @ 0x1005e990 open 63% regalloc: frame 0x544 vs 0x548 (fn spill slot), foreach_ssr increment not inlined, callback arms not inlined; block layout differs
extern __declspec(thread) int tls_58d8;
extern __declspec(thread) tagSYMBOL *tls_58dc;
extern __declspec(thread) tagSYMTAB *tls_58e0;
extern __declspec(thread) tagSYMTAB *tls_f704;
extern tagSYMTAB Symtab0;
extern int Ltcg;
extern const unsigned short g_10016688[], g_10018870[];
void assert(const unsigned short *, int);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct PooledMemoryAllocatorFreelist {
    PooledMemoryAllocatorFreelist *field_0;   // +0
    PooledMemoryAllocatorFreelist *next;      // +4
    unsigned char used;                      // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;                           // +0xc
};
extern __declspec(thread) PooledMemoryAllocatorFreelist tls_690;

tagSYMBOL *foreach_ssr(tagSYMTAB *table, tagSYMBOL *previous);
void ModWalkL2SymsWithContext(void *context, void (__fastcall *fn)(void *, tagSYMBOL *));

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class Alloc> struct GrowableBuffer {
    void *data;                 // +0
    unsigned length;            // +4
    unsigned size;              // +8
    unsigned char ownsBuffer;   // +0xc
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((char *)data)[-8] = 0;
    }
};
template<int Bytes, class Alloc> class Buffer : public GrowableBuffer<Alloc> {
    unsigned char storage[Bytes];
public:
    __forceinline Buffer()
    {
        data = storage;
        length = 0;
        size = Bytes;
        ownsBuffer = 0;
    }
};
template<class T, int N, class Alloc> class Array : public Buffer<N * sizeof(T), Alloc> {
    unsigned count;
public:
    __forceinline Array() { count = 0; }
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;
namespace DebugInfoClasses {
using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::Array;
template<int N> class SymbolBuffer : public Buffer<N, PoolAlloc0> {
public:
    unsigned count;
    __forceinline SymbolBuffer() { count = 0; }
};
struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};
struct DebugSSubsection {
    int kind;
    SymbolBuffer<1024> bytes;
    Array<Relocation, 16, PoolAlloc0> relocations;
    __forceinline DebugSSubsection() {}
};
class DebugSSymbols {
public:
    virtual void db_symbol(tagSYMBOL *sym, bool emit);
};
class DebugSOptimizedCodeSymbols : public DebugSSymbols {
public:
    DebugSSubsection sub;
    __forceinline DebugSOptimizedCodeSymbols() {}
    __forceinline ~DebugSOptimizedCodeSymbols() {}
};
}
extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
extern "C" unsigned long __fastcall AddSubsection(void *, DebugInfoClasses::DebugSSubsection *);
extern "C" void __fastcall PadLastSubsection(void *);
extern "C" unsigned long __fastcall EmitSection(void *);
extern "C" void __fastcall Reset(void *, tagSYMBOL *);

class StackPack {
    static void __fastcall unallocHelper(void *, tagSYMBOL *sym);
    friend void __fastcall walk_syms_with_context(int, void *, void (__fastcall *)(void *, tagSYMBOL *));
};

void __fastcall sub_1005efc0(void *context, tagSYMBOL *sym)
{
    ((void (__fastcall *)(tagSYMBOL *))context)(sym);
}

void __forceinline __fastcall sub_1005ee40(void *context, tagSYMBOL *sym)
{
    if (sym->field_34 == 1) {
        if (!(sym->field_41 & 1))
            return;
    } else if (sym->field_34 == 3) {
        return;
    } else {
        tls_690.field_0 = 0;
        tls_690.next = 0;
        tls_850 = (tagGLOBALSTATE *)sym->module;
        if (sym->module == 0 || !(sym->module->charflags & 0x1000))
            return;
        DebugInfoClasses::DebugSOptimizedCodeSymbols syms;
        syms.sub.kind = 0xf1;
        syms.db_symbol(sym, false);
        if (syms.sub.bytes.count)
            assert(g_10016688, 0x3c7);
        tagSYMBOL *section = DbgGetDebugSSectionForSymbol(sym, 0);
        void *writer = context;
        if (section != *(tagSYMBOL **)writer) {
            if (*(tagSYMBOL **)writer) {
                PadLastSubsection(writer);
                EmitSection(writer);
                Reset(writer, section);
            }
        }
        AddSubsection(writer, &syms.sub);
    }
}

void __forceinline StackPack::unallocHelper(void *, tagSYMBOL *sym)
{
    if (sym->field_34 == 1 && (sym->storageFlags & 0xe) == 2)
        sym->flags &= ~0x800u;
}

void __fastcall walk_syms_with_context(int local, void *context, void (__fastcall *fn)(void *, tagSYMBOL *))
{
    tagSYMTAB *tab;

    if (local == 0) {
        if (Ltcg != 0) {
            ModWalkL2SymsWithContext(context, fn);
            return;
        }
        tab = &Symtab0;
    } else {
        tab = tls_f704;
        if (tab == 0)
            return;
    }

    tagSYMBOL *cur = foreach_ssr(tab, 0);
    while (cur) {
        tagSYMBOL *next = 0;
        if (tls_58dc != cur || tls_58e0 != tab)
            assert(g_10018870, 0x1873);
        if (cur->next)
            next = tls_58dc = cur->next;
        else {
            ++tls_58d8;
            _ReadWriteBarrier();
            for (; tls_58d8 < 1024; ++tls_58d8) {
                _ReadWriteBarrier();
                if (tab->buckets[tls_58d8]) {
                    next = tls_58dc = tab->buckets[tls_58d8];
                    break;
                }
            }
        }
        if (fn == sub_1005ee40)
            sub_1005ee40(context, cur);
        else if (fn == StackPack::unallocHelper)
            StackPack::unallocHelper(context, cur);
        else if (fn == sub_1005efc0)
            sub_1005efc0(context, cur);
        else
            fn(context, cur);
        cur = next;
    }
}
