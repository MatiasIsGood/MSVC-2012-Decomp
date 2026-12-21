// Interface-info tuples: find the interface data shared by two tuples, and merge two lists.
#include "fleet/tuple_s033.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101788f0 forced 0,1,2,8,13,7,9,3,4,14,21,16,18,15,20,12,5,6,10,11,19,17,22,23; counts entry=1000 bi@1.0=0:0:0 bi@13.0=0:0:0 fill; speed off; reg kind bl; reg t2 eax; shrinkwrap off
Tuple *__fastcall FgGetInterfInfoToMerge(Tuple *t1, Tuple *t2)
{
    Tuple *result = nullptr;
    Tuple *p1 = t1;
    Tuple *head = t2;
    while (p1) {
        unsigned char kind = p1->kind;
        if (kind == 6 || kind == 0xb) {
            Tuple *p2 = head;
            while (p2) {
                if (kind == 6 && p2->kind == 6 && p1->field_28 == p2->field_28)
                    break;
                _ReadWriteBarrier(); // Keep the second kind check on the mismatch path.
                if (kind == 0xb && p2->kind == 0xb && p1->field_24 == p2->field_24)
                    break;
                p2 = p2->next;
            }
            if (!p2) {
                Tuple *set = Tuple::MakeSymSet(kind == 6 ? p1->field_28 : p1->field_24);
                set->next = result;
                result = set;
            }
        }
        p1 = p1->next;
    }
    return result;
}

// @ 0x10178800 open layout: the original splits the two merge loops into profile-ordered cold blocks; the build keeps them inline
void __fastcall FgMergeInterferenceInfo(Tuple *a, Tuple *b, Tuple *aEnd, Tuple *bEnd, Tuple *stop)
{
    Tuple *pa = a;
    Tuple *pb = b;
    while (pa && pb) {
        if (pa->kind == 0x1a || pa->kind == 0x16) {
            if (pa != aEnd) pa = pa->next;
            continue;
        }
        if (pb->kind == 0x1a || pb->kind == 0x19 || pb->kind == 0x16 || pb == stop) {
            if (pb != bEnd) pb = pb->next;
            continue;
        }
        if (pa->flags & TUPLE_IS_INSTR) {
            Tuple *dst = FgGetInterfInfoToMerge(pa->dst, pb->dst);
            if (dst) {
                Tuple *old = pb->dst;
                pb->dst = nullptr;
                Tuple::AppendDst(pb, old);
                Tuple *src = FgGetInterfInfoToMerge(pa->src, pb->src);
                if (src) {
                    old = pb->src;
                    pb->src = nullptr;
                    Tuple::AppendSrc(pb, old);
                }
            }
        }
        if (pa != aEnd) pa = pa->next;
        if (pb != bEnd) pb = pb->next;
    }
}
