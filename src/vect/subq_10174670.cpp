// @ 0x10174670 open 58% layout: profile-moved cold block; the TLS list iteration calls folded list-iterator names we do not reproduce
// VECT_ScalarPromote_AfterCommit from vect.obj (vectoriser): after a commit, walk the
// tuples of the function and repair the scalar promotions held in three TLS lists.
// Reconstructed from the listing; helper names are the ones the original calls.
#include "vect.h"
#include "tuple.h"

struct tagFUNC;

enum ISA_AVAILABILITY { ISA_UNKNOWN = 0 };

struct tagSYMWALKDATA {
    Tuple *field_0;
    Tuple *field_4;
    Tuple *field_8;
    Tuple *field_c;
    Tuple *field_10;
    Tuple *field_14;
    Tuple *field_18;
};

typedef void (__fastcall *SymWalkCallback)(Tuple *, tagSYMWALKDATA *);

void SymWalkTuples(Tuple *, SymWalkCallback, tagSYMWALKDATA *);
void __fastcall VECT_ScalarPromote_CreateDefIntrinsic(Tuple *where, Tuple *src, Tuple *dst,
                                                      bool match, int flag, ISA_AVAILABILITY isa);
void ReplaceDst(Tuple *, Tuple *);
void SduMoveTreeBefore(Tuple *, Tuple *);
void __fastcall sub_10174e50(Tuple *, tagSYMWALKDATA *);

// Element of the promotion lists: the tuple and its promotion record.
struct PromoteEntry {
    PromoteEntry *next;
    PromoteEntry *prev;
    char field_8[0xc];
    Tuple *field_14;
    Tuple *field_18;
};

struct PromoteList {
    PromoteEntry *head;          // sentinel node, begin() is head->next
};

extern __declspec(thread) PromoteList *tls_f5c8;    // the three promotion lists
extern __declspec(thread) PromoteList *tls_f5cc;
extern __declspec(thread) PromoteList *tls_f5c4;

// One pass over a promotion list: kind 0x17 entries of this function get a new
// definition intrinsic (match 1) or their destination replaced.
static __forceinline void FixList(PromoteList *list, Tuple *funcTuple, int flag, ISA_AVAILABILITY isa)
{
    for (PromoteEntry *e = list->head->next; e != list->head; e = e->next)
        {
        Tuple *t = e->field_14;
        Tuple *u = *(Tuple **)((char *)t + 0x18);
        if (u->kind != 0x17)
            continue;
        if ((Tuple *)((char *)u->parameters + 0xac) == funcTuple)
            {
            VECT_ScalarPromote_CreateDefIntrinsic(u, u->src, e->field_18, true, flag, isa);
            }
        else
            ReplaceDst(u, e->field_18);
        }
}

void __fastcall VECT_ScalarPromote_AfterCommit(tagFUNC *func, Tuple *t, int flag, ISA_AVAILABILITY isa)
{
    tagSYMWALKDATA data = { 0 };
    Tuple *marker = *(Tuple **)((char *)t->field_3c + 0x24);
    SymWalkTuples(marker, sub_10174e50, &data);
    FixList(tls_f5c8, t, flag, isa);
    FixList(tls_f5cc, t, flag, isa);
    FixList(tls_f5c4, t, flag, isa);
}
