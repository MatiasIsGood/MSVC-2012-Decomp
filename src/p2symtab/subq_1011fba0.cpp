// symtablook: look a key up in a symbol table, resolving alias records; under LTCG the
// module-level table is used first, and a miss in another table retries Symtab0.
struct tagMOD;
struct tagSYMTAB;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    long field_4;               // 0x04
    union { unsigned long aliasKey; tagSYMBOL *aliasTarget; };  // 0x08
    char field_c[0x1c];         // 0x0c..0x27
    unsigned long hash;         // 0x28
    char field_2c[8];           // 0x2c..0x33
    unsigned char kind;         // 0x34
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};
struct tagMOD {
    char field_0[0xc];
    tagSYMBOL **symbols;        // 0x0c
};

class rwlock {
    void *lock;                 // 0x00
    long count;                 // 0x04
    unsigned long owner;        // 0x08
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
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --count;
    }
    void Release();
};

extern tagSYMTAB Symtab0;
extern rwlock *global_symtab_lock;
extern rwlock *SsrMapLock;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern unsigned long L2Key;
extern int g_103e81b8;
tagSYMBOL *__fastcall ModL2SymLook(unsigned long);

// @ 0x1011fba0 open 54% regalloc: the lock guards' bodies (shared release with its refcount, exclusive acquire/release) are only partly reproduced - the original inlines one guard release and calls another Release; then the profile's block order and the aligned frame
tagSYMBOL *__fastcall symtablook(tagMOD *mod, tagSYMTAB *tab, unsigned long key)
{
    int retry = 1;
    unsigned char locked = 1;
    if (tab != &Symtab0) {
        retry = 0;
        locked = 0;
    }
    rwlock *lock = global_symtab_lock;
    if (locked)
        lock->AcquireShared();
    tagSYMBOL *result = 0;
    if (Ltcg.value && retry) {
        if (key >= L2Key) {
            result = ModL2SymLook(key);
        } else if (mod) {
            tagSYMBOL *p = mod->symbols[key & 0x3ff];
            while (p && (p->field_4 & 0x7fffffff) != key)
                p = p->next;
            if (p) {
                SsrMapLock->AcquireExclusive();
                long k = p->field_4;
                if (k >= 0) {
                    tagSYMBOL *q = ModL2SymLook(p->aliasKey);
                    if (g_103e81b8) {
                        p->aliasTarget = q;
                        p->field_4 = k | 0x80000000;
                    }
                    result = q;
                } else {
                    result = p->aliasTarget;
                }
                SsrMapLock->Release();
            }
        }
    } else if (tab != 0) {
        tagSYMBOL *p = tab->buckets[key & 0x3ff];
        while (p && p->hash != key)
            p = p->next;
        if (p)
            result = p;
    }
    if (locked)
        lock->Release();
    if (!result && !retry)
        result = symtablook(mod, &Symtab0, key);
    return result;
}
