// build: /EHs-c-
// @ 0x10101770 open 71%
// symadd from p2symtab.obj: enters s in Symtab0 (module level, or through the LTCG table) or,
// when local != 0, in the current function's table. The 2005 compiler has the same function by
// name (MSVC-2005-Decomp/c2/p2symtab.c).
#include "symtab.h"

extern tagSYMTAB Symtab0;
extern int Ltcg;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);

class rwlock {
    void *lock;
    int count;
    unsigned long owner;
public:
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
extern rwlock *global_symtab_lock;

tagSYMBOL *ModPutSsr(tagSYMBOL *);
void SsrFixAaAddressed(tagSYMBOL *);
void SsrTryAddEntryPredefinedInfo(tagSYMBOL *);
void addsegment(tagSYMBOL *);

extern __declspec(thread) char tls_0[];
#define tls_f704 (*(tagSYMTAB **)(tls_0 + 0xf704))

tagSYMBOL *__fastcall symadd(tagSYMBOL *s, int local)
{
    tagSYMBOL *orig = s;
    bool held = local == 0;
    rwlock *lock = global_symtab_lock;
    if (held)
        lock->AcquireExclusive();
    if (local == 0) {
        unsigned b = s->hash & 0x3ff;
        if (Ltcg != 0)
            s = ModPutSsr(s);
        else {
            s->next = Symtab0.buckets[b];
            Symtab0.buckets[b] = s;
        }
    } else {
        tagSYMTAB *t = tls_f704;
        unsigned b = s->hash & 0x3ff;
        s->next = t->buckets[b];
        t->buckets[b] = s;
    }
    SsrFixAaAddressed(s);
    if (s->field_34 == 4)
        SsrTryAddEntryPredefinedInfo(s);
    if (s->field_34 == 9 && s == orig)
        addsegment(s);
    if (held)
        lock->Release();
    return s;
}
