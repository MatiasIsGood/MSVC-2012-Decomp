// @ 0x100ecf30 open
#include "vect.h"

class DataDependence {
    static Subscript *DD_SortSubscriptList(Subscript *);
    static Coefficient *DD_SortCoefficientList(Coefficient *);
    static int __fastcall DD_SimplifyAndClassifyEquations(Tuple *, Tuple *, int);
};

int __fastcall DataDependence::DD_SimplifyAndClassifyEquations(Tuple *stmt, Tuple *ref, int depth)
{
    Subscript *sub = (Subscript *)stmt->field_14;
    Subscript *last = sub;
    while (last && last->coefficients)
        last = last->next;
    if (!last) {
        sub = DD_SortSubscriptList(sub);
        if (!sub->field_c || sub->number)
            return 0;
        int *count = &sub->number;
        Subscript *classes[8];
        int n = 0;
        for (Subscript *s = sub; s; s = s->next) {
            s->coefficients = DD_SortCoefficientList(s->coefficients);
            Coefficient *prev = 0;
            for (Coefficient *c = s->coefficients; c; ) {
                Coefficient *next = c->next;
                if (!c->field_10 && !c->field_14 && !c->field_18 && !c->iv && !c->field_8 && !c->field_c) {
                    if (prev)
                        prev->next = next;
                    else
                        s->coefficients = next;
                } else {
                    prev = c;
                }
                c = next;
            }
            if (n < 8)
                classes[n++] = s;
        }
        int k = 0;
        Subscript *link = sub;
        for (int i = n - 1; i >= 0; --i) {
            Subscript *s = classes[i];
            s->number = ++k;
            link->next = s;
            link = s;
        }
        link->next = 0;
        *count = k;
        return 1;
    }
    return 0;
}
