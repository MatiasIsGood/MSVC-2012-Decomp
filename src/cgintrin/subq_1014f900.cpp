// @ 0x1014f900 open 22% partial: the entry, the source-list alignment pass (CgiEnsureAlignedArg over the src leaves), the first LoMakeTmpVarReg/MakeUnary block, the label insertion and the TLS pas-index check are transcribed; the stride switch arms, the two MakeIndir lowerings and the branch/label loop body are not
// CgiMemcmpLoop: expands a memcmp intrinsic into a loop.
#include "tuple.h"

struct tagSYMBOL;
struct tagSYM {
    char pad[0x18];
    Tuple *definition;
};
struct LabelData {
    char pad[0x47];
    unsigned short flags;
};

extern TupleType g_103fa5bc, g_103fa608;
extern int FWvmSafe;
extern __declspec(thread) int tls_dcf4;
extern const unsigned char TupCCUnsigned[];

Tuple *__fastcall LoMakeTmpVarReg(TupleType);
Tuple *__fastcall CgiEnsureAlignedArg(Tuple *, Tuple *);
int __fastcall MscGetSrcPasIndex(Tuple *);
int __fastcall MscGetSrcNPasIndex(Tuple *, int);
unsigned __fastcall MapOpcode(unsigned);
unsigned char __fastcall CCPTupCondcode(Tuple *);
void __fastcall CCPChangeCC(Tuple *, unsigned char);
tagSYMBOL *__fastcall newlabel();
void __fastcall Init(void *, int, int);

Tuple *__fastcall CgiMemcmpLoop(Tuple *t, Tuple **pp, int width, int length, int stride,
                                Tuple *comparison, Tuple *consumer)
{
    int shift = 0;
    for (unsigned w = width >> 1; w; w >>= 1)
        shift++;
    TupleType type = t->type;
    Tuple **cursor = pp;

    for (Tuple *l = t->src; l; l = l->next) {
        if (((1 << l->kind) & 6) && l->sym->definition)
            *cursor = CgiEnsureAlignedArg(l->sym->definition, *cursor);
        cursor++;
    }
    if (stride == 4) {
        Init(&type, 2, width);
        Tuple *a = LoMakeTmpVarReg(type);
        Tuple *b = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *c = Tuple::MakeIntConst(g_103fa5bc, 0);
        Tuple *d = Tuple::MakeUnary(0x13b, g_103fa5bc, b, c, Tuple::InsertBefore, t);
        Tuple *e = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *f = Tuple::MakeUnary(0x13b, g_103fa5bc, e, pp[0], Tuple::InsertBefore, t);
        Tuple *g = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *h = Tuple::MakeUnary(0x13b, g_103fa5bc, g, pp[1], Tuple::InsertBefore, t);
        Tuple *i = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *j = Tuple::MakeUnary(0x13b, g_103fa5bc, i, pp[2], Tuple::InsertBefore, t);
        if (pp[2]->kind == 7) {
            Tuple *saved = g;
            Tuple *label = Tuple::MakeLabel(newlabel());
            ((LabelData *)label->field_2c)->flags |= 4;
            Tuple::InsertBefore(t, label);
            int pas = 0;
            if (tls_dcf4 && !FWvmSafe) {
                pas = MscGetSrcPasIndex(t);
                int npas = MscGetSrcNPasIndex(t, 2);
                (void)npas;
            }
            Tuple *k = Tuple::MakeIntConst(g_103fa5bc, 1);
            Tuple *l2 = Tuple::MakeBinary(3, g_103fa5bc, saved, saved, k, Tuple::InsertBefore, t);
            (void)a; (void)d; (void)f; (void)h; (void)j; (void)l2; (void)pas; (void)shift;
        }
    }
    return t;
}
