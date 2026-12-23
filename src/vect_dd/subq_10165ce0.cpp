// @ 0x10165ce0 open 36% other: the opcode dispatch (0x510/0x514/0x516/0x52b-0x52e), the source-operand loop with the symbol-def recursion and part of the coefficient-node construction are reconstructed; the exact branch structure of the 2012 body (kind/flag conditions around Copy/MakeTmpBinary and DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand) is only approximated, and no 2005 counterpart exists.
// vect_dd.obj: build the coefficient list of one operand of a trapezoidal bound expression.
#include "vect.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;          // 0x18
};

class DataDependence {
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficients(Tuple *t, unsigned char flag,
                                                                  Coefficient *coef, Coefficient **out);
public:
    static unsigned char DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(Tuple *t, unsigned char flag,
                                                                               Coefficient *coef, Coefficient **out);
};

enum tagMEMPOOL { DependencePool = 0x21 };
char *getmem(unsigned pool, unsigned size);
Tuple *__fastcall Copy(Tuple *, int);
Tuple *__fastcall MakeIntConst(TupleType, int);
Tuple *__fastcall MakeTmpBinary(unsigned, TupleType, Tuple *, Tuple *, void *, Tuple *);

unsigned char DataDependence::DD_TrapezoidalAnalysisBuildCoefficients(Tuple *t, unsigned char flag,
                                                                      Coefficient *coef, Coefficient **out)
{
    unsigned char invert = flag;
    Tuple *l;
    int count = 0;

    switch (t->opcode) {
    case 0x510:                                   // assignment: follow the defined value
        l = t->src;
        if (l->prev == 0)
            return 0;
        l = l->prev;
        t = (Tuple *)l->prev;
        break;
    case 0x514:
        return 0;
    case 0x516:                                   // negation
        invert = !invert;
        break;
    case 0x52b: case 0x52c: case 0x52d: case 0x52e:
        break;
    default:
        return 0;
    }
    for (l = t->src; l; l = l->next) {
        count++;
        if ((1 << l->kind) & 6) {
            tagSYM *sym = l->sym;
            if (sym->field_18 != 0) {
                if (!DD_TrapezoidalAnalysisBuildCoefficients(sym->field_18, invert, coef, out))
                    return 0;
                continue;
            }
        }
        if (t->opcode == 0x52d) {
            Coefficient *node = (Coefficient *)getmem(DependencePool, 0x1c);
            node->next = *out;
            node->field_18 = (invert == 0) ? -1 : 0;
            *out = node;
            if (!DD_TrapezoidalAnalysisBuildCoefficientsMultiplicand(t, flag, node, out))
                return 0;
        } else {
            Tuple *copy = Copy(l, 0);
            Tuple *zero = MakeIntConst(l->type, 0);
            Tuple *sum = MakeTmpBinary((unsigned)(0x52c + (invert != flag)), l->type, copy, zero, 0, 0);
            coef->field_c = (int)sum;
        }
    }
    return 1;
}
