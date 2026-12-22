// Remove redundant prefetch instructions from a loop's instruction chain.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(src)

struct tagLOOP;

void __fastcall SduRemoveTree(Tuple *t);

static __forceinline bool IsPrefetchCandidate(Tuple *p)
{
    if (p->flags & TUPLE_IS_INSTR) {
        if (p->kind == 0x12)
            return true;
    } else {
        unsigned short op = p->field_48;
        unsigned short wanted = 0x20b;
        if (op == wanted)
            return true;
    }
    return false;
}

// @ 0x101730e0 open 89% other: profile-moved cold blocks plus idiv-by-64 (build emits shift strength reduction) and an early push edi; candidate scan and SduRemoveTree paths are complete
void __fastcall LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *t, int a, int b)
{
    (void)loop;
    (void)b;
    if (!a || !t)
        return;
    for (Tuple *p = t; p; ) {
        Tuple *next = p->next;
        if (IsPrefetchCandidate(p)) {
            if (a == -1) {
                SduRemoveTree(p);
            } else {
                Tuple *q = (Tuple *)*(char **)((char *)Read_src(p) + 4);
                q = (Tuple *)*(char **)((char *)q + 4);
                q = (Tuple *)*(char **)((char *)q + 4);
                if (q) {
                    q = (Tuple *)*(char **)((char *)*(char **)((char *)*(char **)((char *)q + 0x24) + 0x18) + 0x30);
                    __int64 off = *(__int64 *)((char *)q + 0x28);
                    if (off < 0)
                        off = -off;
                    int lo = (int)off;
                    if ((a - 1) * lo / 64 == a * lo / 64)
                        SduRemoveTree(p);
                }
            }
        }
        p = next;
    }
}
