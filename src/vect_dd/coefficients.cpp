// build: ltcg /Ob1
#include "vect.h"
class DataDependence {
    static Coefficient *DD_SortCoefficientList(Coefficient *);
public:
    static int DD_DeriveDoLoopLevelFromIv(Tuple *);
};

// Pull out the deepest remaining coefficient and prepend it to the result.
// @ 0x100ed040 forced 0,1,2,4,5,6,8,9,11,12,13,15,16,17,18,7,3,10,14; reg head edx; reg best edi; reg p esi; speed off
Coefficient *DataDependence::DD_SortCoefficientList(Coefficient *head)
{
    Coefficient *result = 0;
    while (head) {
        Coefficient *prev = 0;
        Coefficient *before = 0;
        Coefficient *p = head;
        Coefficient *best = p;
        int level = head->iv ? DD_DeriveDoLoopLevelFromIv(head->iv) : 0;
        for (; p; p = p->next) {
            int current = p->iv ? DD_DeriveDoLoopLevelFromIv(p->iv) : 0;
            if (current > level) {
                best = p;
                before = prev;
                level = current;
            }
            prev = p;
        }
        if (before)
            before->next = best->next;
        else
            head = head->next;
        best->next = result;
        result = best;
    }
    return result;
}

// The linked level query preserves the list head in edx.
__declspec(noinline) int DataDependence::DD_DeriveDoLoopLevelFromIv(Tuple *iv)
{
    Tuple *loop = iv->prev;
    if (loop->opcode != 0x556)
        loop = loop->prev;
    return ((VectInfo *)loop->field_3c)->level;
}
