// @ 0x101233a0 open 38%
// new_assocseg: a comdat copy of `src` associated with `assoc`, made under the
// global symbol-table lock.
// build: /O2 /Oy
#include <string.h>

struct tagSYMBOL {
    char field_0[4];
    void *name;                 // 0x04
    void *field_8;              // 0x08
    char field_c[0x14];
    unsigned flags;             // 0x20
    char field_24[0x10];
    unsigned char kind;         // 0x34
    char field_35[6];
    unsigned attributes;        // 0x3b
    char field_3f[4];
    int field_43;               // 0x43
    char field_47[5];
    unsigned char cls;          // 0x4c
    unsigned char field_4d;     // 0x4d
    char field_4e[4];
    int field_52;               // 0x52
    int field_56;               // 0x56
    int field_5a;               // 0x5a
    int field_5e;               // 0x5e
    unsigned char field_62;     // 0x62
};

struct Module { char field_0[0x3e0]; void *field_3e0; };
struct ThreadState {
    char field_0[0x850];
    Module *module;             // 0x850
};
extern __declspec(thread) ThreadState tls_0;

extern int Key;
extern int L2Key;
extern int Ltcg;
extern int Fcvtcil;
extern int g_103ea430;
extern tagSYMBOL *Symtab0[0x400];
extern tagSYMBOL *GlobalSegments;
extern tagSYMBOL *GlobalSegmentTail;
extern void *global_symtab_lock;
long _InterlockedIncrement(long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" unsigned long __stdcall GetCurrentThreadId();
extern "C" int __stdcall AcquireSRWLockExclusive(void *);
extern "C" int __stdcall ReleaseSRWLockExclusive(void *);
extern "C" int __stdcall ReleaseSRWLockShared(void *);

void __fastcall fatal(int);
unsigned __fastcall ssr_sizeof(int);
char *__fastcall getmem(int, unsigned);
void __fastcall SsrMapSectionAttributes(tagSYMBOL *, int, unsigned *);
tagSYMBOL *__fastcall ModPutSsr(tagSYMBOL *);
void __fastcall TransferEntry(tagSYMBOL *, tagSYMBOL *, tagSYMBOL *);
tagSYMBOL *__fastcall symlook(void *, void *);
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);

tagSYMBOL *__fastcall new_assocseg(tagSYMBOL *src, tagSYMBOL *seg, int how)
{
    unsigned char cls = seg->cls;
    tagSYMBOL *result = seg;

    if (Key == 0)
        fatal(0x37);
    unsigned k = (unsigned)_InterlockedIncrement((long *)&Key) - 1;
    if (k == 0xffffffff)
        fatal(0x37);
    unsigned attr = seg->attributes;
    void *name = seg->name;
    unsigned size = ssr_sizeof(9);
    if (tls_0.module->field_3e0) {
        void *free = tls_0.module->field_3e0;
        tls_0.module->field_3e0 = *(void **)free;
        memset(free, 0, size);
        result = (tagSYMBOL *)free;
    } else {
        result = (tagSYMBOL *)getmem(4, size);
    }
    tagSYMBOL *c = result;
    c->kind = 9;
    c->name = tls_0.module;
    c->field_8 = name;
    if (c->flags != k) {
        if (c->flags == 0)
            c->flags = k;
    }
    c->attributes = attr;
    c->cls = cls;
    c->field_4d = 7;
    c->field_62 = (unsigned char)how;
    c->field_5e = (int)src;
    if (how == 5) {
        src->field_4d |= 1;
        unsigned flags;
        SsrMapSectionAttributes(c, 0, &flags);
        c->field_52 = flags;
    }
    if (cls != 0 && cls != 0x12 && cls != 0x1b && cls != 0x20 && cls != 0x1f) {
        c->field_43 = seg->field_43;
        c->field_52 = seg->field_52;
        if (seg->cls == 1 || seg->cls == 7)
            c->attributes = 0;      // the listing takes the name from a table here
    }
    {
        int *lock = (int *)global_symtab_lock;
        int thread = (int)GetCurrentThreadId();
        if (lock[2] != thread) {
            AcquireSRWLockExclusive(lock);
            lock[2] = thread;
        }
        lock[1]--;
        tagSYMBOL **bucket = &Symtab0[c->flags & 0x3ff];
        if (Ltcg) {
            result = ModPutSsr(c);
        } else {
            c->field_0[0] = 0;      // c->next = *bucket
            *bucket = c;
        }
        if ((c->flags & 0x2000) == 0 && g_103ea430 != 0) {
            if (c->kind == 1 || c->kind == 4) {
                if (symlook(c->field_8, 0) != 0)
                    c->flags |= 0x2000;
            }
        }
        if (lock[2] == thread) {
            lock[2] = 0;
            ReleaseSRWLockExclusive(lock);
        }
    }
    if (how == 5)
        src->field_4d |= 1;
    return result;
}


