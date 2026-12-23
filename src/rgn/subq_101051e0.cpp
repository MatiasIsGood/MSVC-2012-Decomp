// @ 0x101051e0 open 87% regalloc: prologue TLS hoist and frame (0x4 vs 0xc) differ; block order is profile-split
// RgnCleanupInitialEh: turns each region into its EH-table record and rewrites the
// transfers and new-states of the tuple stream (rgn.obj).
#include "handlers.h"

extern __declspec(thread) int tls_123f4, tls_dcf4;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

#pragma pack(push, 1)
struct FuncExtra {
    char pad[0xa4];
    int field_a4;
    char pad2[0x10];
    int field_b8;
};
#pragma pack(pop)

void RgnPropagateRegionInfo(tagFUNC *);
void RgnTranslateTry(tagREGION *);
void RgnTranslateExcept(tagREGION *);
void RgnTranslateFinally(tagREGION *);
void RgnTranslateFilter(tagREGION *);
void RgnTranslateCatch(tagREGION *);
void RgnCleanupTransfer(tagFUNC *, Tuple *);
void RgnCleanupNewStates(tagFUNC *, Tuple *);
void RgnAllocateSEHSymbols(tagFUNC *);
void RgnSehOptConstraints(tagFUNC *);
void RgnCxxEhOptConstraints(tagFUNC *);
void RgnMdGenSehIntrin(Tuple *, int);

void __fastcall RgnCleanupInitialEh(tagFUNC *f)
{
    if (tls_123f4)
        return;
    ((FuncExtra *)f)->field_a4 = 0;
    ((FuncExtra *)f)->field_b8 = 0;
    RgnPropagateRegionInfo(f);
    for (tagREGIONLIST *n = f->regions; n; n = n->next) {
        tagREGION *r = n->region;
        switch (r->kind) {
        case RK_TRY: RgnTranslateTry(r); break;
        case RK_EXCEPT: RgnTranslateExcept(r); break;
        case RK_FINALLY: RgnTranslateFinally(r); break;
        case RK_FILTER: RgnTranslateFilter(r); break;
        case RK_CATCH: RgnTranslateCatch(r); break;
        case 7: r->id = -1; break;
        }
    }
    if (f->flags & 0x4000000)
        RgnAllocateSEHSymbols(f);
    if ((f->flags & 0xa00000) && tls_dcf4 && !FWvmSafe.value)
        RgnCxxEhOptConstraints(f);
    if (tls_dcf4 && !FWvmSafe.value)
        RgnSehOptConstraints(f);

    tagREGIONLIST *n = f->regions;
    n->region = f->root;
    Tuple *end = f->graph->exit->last;
    Tuple *next;
    for (Tuple *t = f->graph->entry->first->next; t != end; t = next) {
        next = t->next;
        if ((1u << t->kind) & 0xa0000) {
            switch (t->kind) {
            case 0x11: RgnCleanupTransfer(f, t); break;
            case 0x13: RgnCleanupNewStates(f, t); break;
            }
        } else if ((unsigned)(t->opcode - 0x553) <= 0x2e) {
            if (t->opcode == 0x579) {
                RgnCleanupTransfer(f, t);
                Tuple::Remove(t, 0);
            } else if (t->opcode == 0x576) {
                n = n->next;
                n->region = t->region;
            } else if (t->prev->opcode == 0x510) {
                Tuple *q = Tuple::FindNextOpcode(t->prev, 0x528);
                if (q && Tuple::CmpLeafs(t->prev->dst, q->src) == 0) {
                    Tuple *p = t->prev;
                    q = Tuple::FindNextOpcode(p, 0x528);
                    Tuple::ReplaceDst(p, p->dst, q->src);
                }
            } else {
                Tuple *x = (Tuple *)t->field_3c;
                if (x->next->dst) {
                    int *p = (int *)((Tuple *)x->next->dst)->field_2c;
                    if (*p == -1) {
                        n = n->next;
                        n->region = (tagREGION *)p;
                        *p = 0;
                    }
                }
            }
        } else if (t->intrinNum == 0xd7 || t->intrinNum == 0xd9 || t->intrinNum == 0xda) {
            RgnMdGenSehIntrin(t, 0);
        }
    }
}
