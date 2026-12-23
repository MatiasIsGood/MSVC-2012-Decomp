// utccom.obj: CCOFF::XCOFFSymTabRO::GetCOFFSymRO - the read-only COM view of a COFF symbol.
#include <stdlib.h>
#include <string.h>
#include <new>

typedef long HR;
#define S_OK 0
#define E_OUTOFMEMORY ((HR)0x8007000e)

struct _GUID {
    unsigned long data1;
    unsigned short data2, data3;
    unsigned char data4[8];
};

extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" const _GUID IID_IUnknown;
extern "C" const _GUID GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78;

class rwlock {
public:
    void *lock;
    long count;
    unsigned long owner;
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread)
            --count;
        else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
    __forceinline void Release()
    {
        if (count > 0) {
            _InterlockedDecrement(&count);
            ReleaseSRWLockShared(&lock);
        } else if (++count == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};
extern rwlock *global_symtab_lock;

struct tagCOFF_SYM;

template<int Pool, class T> class BTree {
    void *root;          // 0
    unsigned count;      // 4
    int field_8;         // 8
    unsigned height;     // c
    unsigned leafSize;   // 10
    unsigned nodeSize;   // 14
    unsigned leafBits;   // 18
    unsigned nodeBits;   // 1c
public:
    T *Find(unsigned index);
};
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;

template<int Pool, class T>
__forceinline T *BTree<Pool, T>::Find(unsigned index)
{
    struct Node {
        unsigned base;
        union { Node *children[1]; T *items[1]; };
    };
    rwlock *guard = global_symtab_lock;
    guard->AcquireShared();
    unsigned levels = height, shift = field_8;
    Node *node = (Node *)root;
    while (levels > 1) {
        node = node->children[(index - node->base) >> shift];
        shift -= --levels > 1 ? leafBits : nodeBits;
    }
    unsigned slot = index - node->base;
    guard->Release();
    return node->items[slot];
}

// The compiler keeps up to five freed objects of each kind for reuse.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct ICOFFSymRO;

struct CCOFFSym {
    struct XEnumAuxSym {
        XEnumAuxSym() {}
        virtual unsigned long __stdcall Release();
    };
    struct XCOFFSymRO {
        XCOFFSymRO() {}
        virtual unsigned long __stdcall Release();
    };
    struct XCOFFSymRW {
        XCOFFSymRW() {}
        virtual unsigned long __stdcall Release();
    };

    void *sym;           // 0
    unsigned long isym;  // 4
    int mode;            // 8
    long references;     // c
    XEnumAuxSym aux;     // 10
    XCOFFSymRO symbolRO; // 14
    XCOFFSymRW symbolRW; // 18

    CCOFFSym() : references(0), mode(0) {}
};

struct tagINTERFACEENTRY {
    unsigned offset;
    const _GUID *iid;
};
extern tagINTERFACEENTRY g_10005df8[];

namespace CCOFF {
struct XCOFFSymTabRO {
    virtual HR __stdcall GetCOFFSymRO(unsigned long isym, ICOFFSymRO **ppSym);
};
}

// @ 0x1017c450 open 83% regalloc: the original saves ebx for the new CCOFFSym (ours keeps it in edx), and its cold
// blocks (rwlock slow paths, QI continue, IUnknown fallback) are moved away by the profile; CCOFFSym ctor stays a
// call in ours, inlined in the original.
HR __stdcall CCOFF::XCOFFSymTabRO::GetCOFFSymRO(unsigned long isym, ICOFFSymRO **ppSym)
{
    HR hr = E_OUTOFMEMORY;
    tagCOFF_SYM *sym = g_103e6fe4->Find(isym);
    CCOFFSym *s = (CCOFFSym *)(RecycleData[2].count > 0
        ? RecycleData[2].objects[--RecycleData[2].count] : malloc(0x1c));
    if (s) {
        new (s) CCOFFSym();
        s->sym = sym;
        s->isym = isym;
        s->mode = 1;
        const _GUID *iid = &GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78;
        const _GUID *id;
        for (unsigned i = 0; (id = g_10005df8[i].iid) != 0; ++i) {
            if (!memcmp(iid, id, sizeof(_GUID))) {
                *ppSym = (ICOFFSymRO *)((char *)s + g_10005df8[i].offset);
                InterlockedIncrement(&s->references);
                return S_OK;
            }
        }
        if (!memcmp(iid, &IID_IUnknown, sizeof(_GUID))) {
            *ppSym = (ICOFFSymRO *)&s->symbolRO;
            InterlockedIncrement(&s->references);
            return S_OK;
        }
        *ppSym = 0;
        return S_OK;
    }
    return hr;
}
