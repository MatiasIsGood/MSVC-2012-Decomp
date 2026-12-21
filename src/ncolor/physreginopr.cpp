// Physical registers and overlapping subregisters in an operand list.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x10];
    unsigned number;
    int size, offset;
    char pad_2c[0xc];
    unsigned candidate;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    unsigned field_4;
    unsigned start, end;
};
struct tagNCOLREGION {
    tagNCOLREGION *next, *shorter, *middle, *longer;
    tagNCOLTUPRGN *ranges;
    char pad_14[8];
    tagSYM *physreg;
    char pad_20[0xc];
    unsigned start, end;
};
struct tagNCOLLIFETIME {
    char pad_0[0xc];
    tagNCOLREGION *tree;
    char pad_10[0x3c];
    unsigned flags;
    char pad_50[0xc];
};
struct ThreadState {
    char pad_0[0xf638];
    tagNCOLLIFETIME *lifetimes;
};
extern __declspec(thread) ThreadState tls_8;

// The lazily initialised pointer to the physical-register overlap bit vectors.
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoWriteLock {
public:
    rwlock *m_lock;                                 // 0x0
    bool locked;                                    // 0x4
    AutoWriteLock(rwlock *, char *, int);
};

struct tagBV;
class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};

template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
public:
    T volatile value;
    operator T();
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;

template<class T, rwlock *&Lock, class Init>
__forceinline SingletonPtr<T, Lock, Init>::operator T()
{
    if (!NColPhysregOverlapsBvs.value) {
        AutoWriteLock lock(Lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = Init::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

unsigned char SbvAnyCommon(tagBV *, tagBV *);
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *, unsigned);
void NColRewriteAsTree(tagNCOLLIFETIME *);

static __forceinline tagNCOLTUPRGN *NColTupInRegion(tagNCOLREGION *r, unsigned pos)
{
    for (tagNCOLTUPRGN *range = r->ranges; range; range = range->next) {
        if (pos < range->start)
            return 0;
        if (pos <= range->end)
            return range;
    }
    return 0;
}

// One level of the search in removeuse.cpp is inlined here.
static __forceinline tagNCOLREGION *findRegion(tagNCOLLIFETIME *life, unsigned pos)
{
    if (life->flags & 0x100) {
        NColRewriteAsTree(life);
        life->flags &= ~0x100;
    }
    tagNCOLREGION *r = life->tree;
    if (!r)
        return 0;
    if (pos < r->start)
        return NColFindRegionInTree(r->shorter, pos);
    if (pos > r->end)
        return NColFindRegionInTree(r->longer, pos);
    if (NColTupInRegion(r, pos))
        return r;
    return NColFindRegionInTree(r->middle, pos);
}

// @ 0x1006b7b0 open 84% frame: padding moves the home and lock slots. The original shifts the register number before loading the overlap vector.
int NColPhysregInOprList(Tuple *cur, unsigned pos, tagSYM *sym)
{
    tagSYM *home = sym->home;
    for (; cur; cur = cur->next) {
        if (cur->kind == KIND_REG) {
            tagSYM *reg = cur->reg;
            if (!reg) {
                ThreadState *state = &tls_8;
                __assume(state != 0);
                tagNCOLLIFETIME *life = &state->lifetimes[cur->sym->home->candidate];
                tagNCOLREGION *region = findRegion(life, pos);
                if (!region || !region->physreg)
                    continue;
                reg = region->physreg;
            }
            if (reg->home == home && (reg == sym ||
                (reg->offset < sym->size + sym->offset && sym->offset < reg->size + reg->offset)))
                return 1;
        } else if (cur->kind == 0xa) {
            if (SbvAnyCommon((tagBV *)cur->sym, NColPhysregOverlapsBvs[sym->number]))
                return 1;
        }
    }
    return 0;
}
