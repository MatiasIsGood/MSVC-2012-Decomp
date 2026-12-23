// Drops an SSR symbol from its module's level-1 map and from the L2 symbol table.
extern "C" long _InterlockedIncrement(volatile long *n);
extern "C" long _InterlockedDecrement(volatile long *n);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **lock);

class rwlock {
    void *lock;
    long count;
    unsigned long owner;
public:
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread) {
            count--;
        } else {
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
extern rwlock *SsrMapLock;

struct tagMOD;
struct tagSYMBOL;
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key : 31;
    unsigned long resolved : 1;
    union { unsigned long l2Key; tagSYMBOL *symbol; };
};
struct tagSYMBOL {
    tagSYMBOL *nextL2;        // 0
    unsigned short *name;     // 4
    tagMOD *module;           // 8
    int field_c;
    int field_10;
    unsigned long l1Key;      // 0x14
    int field_18[4];
    unsigned long key;        // 0x28
};
struct tagMOD {
    int field_0;
    void *field_4;
    int field_8;
    tagSSRMAP **ssrMap;       // 0xc
};
struct TlsMap {
    char field_0[0x440];
    tagSSRMAP *freeList;      // 0x440, the free list of map entries
    void FreeMap(tagSSRMAP *n)
    {
        n->next = freeList;
        freeList = n;
    }
};
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };

extern tagMOD *g_103e81b4;
extern tagL2SYMTAB L2Symtab;
extern __declspec(thread) TlsMap tls_8;

// @ 0x10118420 open 82% regalloc: entry keeps all callee saves (ours shrink-wraps) and a 4-byte frame pad; the resolved arm's Release is called there but inlined here; *link is rematerialized as [ssrMap+idx] there, loaded here
void __fastcall ModDeleteSsrInL2Symtab(tagSYMBOL *s)
{
    if (g_103e81b4 != 0) {
        tagSSRMAP **link = &s->module->ssrMap[s->l1Key & 0x3ff];
        tagSSRMAP *n;
        for (n = *link; n != 0; link = &n->next, n = n->next) {
            rwlock *lock = SsrMapLock;
            lock->AcquireShared();
            unsigned long key = n->resolved ? n->symbol->key : n->l2Key;
            lock->Release();
            if (key == s->key) {
                *link = n->next;
                tls_8.FreeMap(n);
                break;
            }
        }
    }
    tagSYMBOL **link = &L2Symtab.buckets[(s->key ^ (s->key >> 16)) & 0x3fff];
    tagSYMBOL *p = *link;
    while (p != 0) {
        if (p == s) {
            *link = s->nextL2;
            return;
        }
        link = &p->nextL2;
        p = p->nextL2;
    }
}
