// Hands out one symbol of the object being made, by its index.
// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
__declspec(dllimport) void *__cdecl malloc(unsigned);
}
struct _GUID;
extern "C" const _GUID _GUID_b966f266_47c9_42ee_bf73_e8b006231883;       // ICOFFSymRW
struct ICOFFSymRW;

class rwlock {
    void *lock;
    long count;
    unsigned long owner;
public:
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
    void Release();
};
extern rwlock *global_symtab_lock;
struct AutoReadLock {
    rwlock *lock;
    bool locked;
    __forceinline AutoReadLock(rwlock *l) : lock(l), locked(true) { lock->AcquireShared(); }
    __forceinline ~AutoReadLock() { if (locked) lock->Release(); }
};

struct tagCOFF_SYM { int kind; };
// As in coffemit.h, with the lookup open to the method below, which has it expanded in place.
template<int Pool, class T> class BTree {
    void *root;
    int field_4;
    unsigned field_8, height;
    int field_10, field_14;
    unsigned leafBits, nodeBits;
public:
    T **FindCore(unsigned);
};
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;      // the symbols of the object

template<int Pool, class T>
__forceinline T **BTree<Pool, T>::FindCore(unsigned index)
{
    struct Node {
        unsigned base;
        union { Node *children[1]; T *items[1]; };
    };
    unsigned levels = height, shift = field_8;
    Node *node = (Node *)root;
    while (levels > 1) {
        node = node->children[(index - node->base) >> shift];
        shift -= --levels > 1 ? leafBits : nodeBits;
    }
    return &node->items[index - node->base];
}

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct CCOFFSym {
    tagCOFF_SYM *record;
    unsigned long index;
    int field_8;
    long references;
    struct XEnumAuxSym { virtual unsigned long __stdcall Release(); } auxSyms;
    struct XCOFFSymRO { virtual unsigned long __stdcall Release(); } symbolRO;
    struct XCOFFSymRW { virtual unsigned long __stdcall Release(); } symbolRW;
    static void *operator new(unsigned);
    __forceinline CCOFFSym() { references = 0; field_8 = 0; }
    int ExternalQueryInterface(const _GUID *, void **);
};
void *CCOFFSym::operator new(unsigned size)
{
    tagRECYCLEDATA &cache = RecycleData[2];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(size);
}

struct CCOFF {
    CCOFF();
    struct XCOFFSymTabRW { virtual long __stdcall GetCOFFSymRW(unsigned long, ICOFFSymRW **); } tableRW;
};
// Out of line, it emits the table of the interface, so that the whole-program link leaves the method its public
// stdcall convention.
CCOFF::CCOFF() {}

// @ 0x1011e590 forced 0,3,4,5,10,11,12,13,15,17,21,6,8,9,7,14/1,2,16,18,19,20
long __stdcall CCOFF::XCOFFSymTabRW::GetCOFFSymRW(unsigned long index, ICOFFSymRW **out)
{
    __try {
        BTree<10, tagCOFF_SYM> *symbols = g_103e6fe4;
        tagCOFF_SYM **slot;
        {
            AutoReadLock guard(global_symtab_lock);
            slot = symbols->FindCore(index);
        }
        tagCOFF_SYM *record = *slot;
        CCOFFSym *object = new CCOFFSym;
        if (!object)
            return 0x8007000e;
        object->record = record;
        object->index = index;
        object->field_8 = 2;
        object->ExternalQueryInterface(&_GUID_b966f266_47c9_42ee_bf73_e8b006231883, (void **)out);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
