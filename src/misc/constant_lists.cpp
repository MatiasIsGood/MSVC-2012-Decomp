// build: ltcg /Ob1 /EHs-c-
#include "real_constant.h"

struct tagSYMBOL;
char *getmem(unsigned, unsigned);
class rwlock {
public:
    void AcquireShared();
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoReadLock {
    rwlock *lock;
    bool locked;
public:
    AutoReadLock(rwlock *, char *, int);
    ~AutoReadLock() { if (locked) lock->Release(); }
};
class AutoWriteLock {
    rwlock *lock;
    bool locked;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (locked) lock->Release(); }
};
// The linked constructors discard the source location (coffemit/tables.cpp).
AutoReadLock::AutoReadLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireShared();
}
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireExclusive();
}

struct FloatEntry {
    FloatEntry *next;
    s_realt value;
    int size;
    tagSYMBOL *symbol;
    long offset;
};
union tagXMMVALTYPE { unsigned __int64 lanes[2]; };
union tagYMMVALTYPE { unsigned __int64 lanes[4]; };
template<class T> struct VectorEntry {
    VectorEntry *next;
    T value;
    tagSYMBOL *symbol;
};
extern FloatEntry *g_103e8008;
extern VectorEntry<tagXMMVALTYPE> *g_103e800c;
extern VectorEntry<tagYMMVALTYPE> *g_103e8014;

// @ 0x100f40b0 open 92% schedule: without LTCG, frame align pad and AutoWriteLock dead=2,3 recover the head store and frame; the held check follows the size and symbol stores instead of preceding them
void MscAddFloatConstSsr(s_realt *value, tagSYMBOL *symbol, int size, long)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    FloatEntry *entry = (FloatEntry *)getmem(5, sizeof(FloatEntry));
    entry->next = g_103e8008;
    g_103e8008 = entry;
    entry->value = *value;
    entry->size = size;
    entry->symbol = symbol;
    entry->offset = 0;
}

// @ 0x10119620 forced 0,1,2,6,7,3,4,5
s_realt *MscFindFloatValue(tagSYMBOL *symbol, int size, long offset)
{
    rwlock *lock = global_symtab_lock;
    s_realt *result = 0;
    lock->AcquireShared();
    for (FloatEntry *entry = g_103e8008; entry; entry = entry->next)
        if (symbol == entry->symbol && entry->offset == offset && entry->size == size)
            result = &entry->value;
    lock->Release();
    return result;
}

// @ 0x100f4f00 open 86% inline: the two return paths share one lock release instead of separate destructor calls
tagSYMBOL *MscIsXmmConst(tagSYMBOL *symbol, tagXMMVALTYPE *value)
{
    AutoReadLock guard(global_symtab_lock, 0, 0);
    for (VectorEntry<tagXMMVALTYPE> *entry = g_103e800c; entry; entry = entry->next) {
        if (symbol == entry->symbol) {
            if (value)
                *value = entry->value;
            return symbol;
        }
    }
    return 0;
}

template<class T>
static __forceinline void addVector(VectorEntry<T> *&head, unsigned char *data, tagSYMBOL *symbol)
{
    VectorEntry<T> *entry = (VectorEntry<T> *)getmem(5, sizeof(VectorEntry<T>));
    entry->next = head;
    entry->symbol = symbol;
    entry->value = *(const T *)data;
    head = entry;
}

// @ 0x1014ed60 open 83% frame: guard at ebp-8 instead of ebp-12 and the 32-byte case stays in the hot body
void MscAddVectorConstSsr(unsigned char *data, tagSYMBOL *symbol, int size)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (size == 32)
        addVector(g_103e8014, data, symbol);
    else
        addVector(g_103e800c, data, symbol);
}
