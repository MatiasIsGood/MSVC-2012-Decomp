// @ 0x10101770 open 71% layout: the and esp,-8 frame (mov esp,ebp/pop ebp) and the profile block order differ; prove_layout refused, no block order in this build
// symadd (p2symtab.obj): enters s in Symtab0 (module level, through the LTCG
// table when Ltcg) or in the current function's symbol table, under the
// global symbol-table lock. Reconstructed from the 2005 source plus the 2012
// listing (rwlock guard, addsegment for class 9).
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

struct tagSYMBOL {
    tagSYMBOL *hashNext;                        // 0x00
    char field_4[0x24];
    unsigned key;                               // 0x28
    char field_2c[8];
    unsigned char cls;                          // 0x34
    char field_35[0x2b];
};

struct tagSYMTAB {
    tagSYMBOL *bucket[1024];
};

extern rwlock *global_symtab_lock;
extern tagSYMTAB Symtab0;
extern int Ltcg;
extern __declspec(thread) char tls_8[];

tagSYMBOL *__fastcall ModPutSsr(tagSYMBOL *s);
void __fastcall SsrFixAaAddressed(tagSYMBOL *s);
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *s);
void __fastcall addsegment(tagSYMBOL *s);

tagSYMBOL *__fastcall symadd(tagSYMBOL *s, int local)
{
    tagSYMTAB *t;
    tagSYMBOL *saved = s;
    int held = 0;

    if (local == 0) {
        held = 1;
        t = &Symtab0;
    } else {
        char *state = tls_8;
        __assume(state != 0);
        t = *(tagSYMTAB **)(state + 0xf6fc);
    }
    rwlock *lock = global_symtab_lock;
    if (held)
        lock->AcquireExclusive();
    unsigned b = s->key & 0x3ff;
    if (held && Ltcg != 0) {
        s = ModPutSsr(s);
    } else {
        s->hashNext = t->bucket[b];
        t->bucket[b] = s;
    }
    SsrFixAaAddressed(s);
    if (s->cls == 4)
        SsrTryAddEntryPredefinedInfo(s);
    if (s->cls == 9 && s == saved)
        addsegment(s);
    if (held)
        lock->Release();
    return s;
}
