// build: ltcg /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 8
    char field_9[11];
    int lifetime;           // 0x14
};
struct RefList {
    RefList *next;
    Tuple *instruction;
};
struct RefLifetimeInfo {
    Tuple *operand;         // 0
    char field_4[4];
    RefList *definitions;   // 8
    char field_c[0xc];
    unsigned char field_18; // 0x18
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

struct tagBLOCK { char field_0[0x1c]; Tuple *marker; };
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; tagGRAPH *graph; };

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class RefCounting {
    LifetimeMap lifetimes;
    bool FixupLifetimes(tagFUNC *func);
    void FixupInlineReturn(Tuple *, Tuple *);
    void CreateRefLifetime(Tuple *, Tuple *);
    Tuple *IsBirthedByCall(Tuple *);
    Tuple *DefinedByRefBirth(Tuple *);
};

// @ 0x1008b870 open 77% regalloc: the original keeps this=ebx, t=esi, dst=edi and spills t and src to two slots; ours rotates them (this=edi, t=esi, dst=ebx), rotates the tuple loop and tail-merges one CreateRefLifetime call 77%
bool RefCounting::FixupLifetimes(tagFUNC *func)
{
    Tuple *t = func->graph->first->marker;
    while (t) {
        if ((t->flags & 1) && t->opcode == 0x510) {
            Tuple *dst = t->dst;
            unsigned mask = (1u << dst->kind) & 0xe;
            __assume(mask <= 0xe);
            tagSYM *sym;
            if (mask && (sym = dst->sym)->kind != 2 && sym->lifetime) {
                signed char kind = (signed char)dst->kind;
                _ReadWriteBarrier();
                unsigned test = (1u << kind) & 0xe;
                __assume(test <= 0xe);
                int key = test ? sym->lifetime : 0;
                RefLifetimeInfo *info = lifetimes[key];
                Tuple *src = t->src;
                if (info->definitions) {
                    info->field_18 = 1;
                    return false;
                }
                if (src->kind == 7) {
                    CreateRefLifetime(t, dst);
                } else if (!src->prev) {
                    CreateRefLifetime(src, dst);
                } else {
                    Tuple *birth = IsBirthedByCall(src);
                    if (birth) {
                        FixupInlineReturn(birth, dst);
                    } else {
                        Tuple *def = src->prev;
                        Tuple *next = def->prev;
                        if (next->opcode == 0x529) {
                            for (Tuple *p = next->src; p; p = p->next) {
                                Tuple *found = DefinedByRefBirth(p);
                                if (found) {
                                    FixupInlineReturn(found, dst);
                                    break;
                                }
                            }
                        } else {
                            Tuple *found = DefinedByRefBirth(def);
                            if (found)
                                FixupInlineReturn(found, dst);
                            else
                                CreateRefLifetime(def, dst);
                        }
                    }
                }
            }
        }
        t = t->next;
    }
    return true;
}
