// MscProcessIntrinsic (misc.obj): lowers or retypes one intrinsic tuple (many cases; returns the tuple to continue from).
#include "tuple.h"

struct tagFUNC;
struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 0x08
};

extern TupleType g_103fa5e8;

void __fastcall MscTypeIntrinArgs(Tuple *t);
void __fastcall CgiIntrin(tagFUNC *f, Tuple *t);
Tuple *__fastcall RdrAddCvts(Tuple **pt, TupleType ty, Tuple *where);
Tuple *__fastcall MakeTmpVar(TupleType ty);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType ty, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MscCxxIntrin(tagFUNC *f, Tuple *t);
void __fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
void __fastcall RemoveDst(Tuple *t, Tuple *d);

// @ 0x100b7520 open 3% partial: only the entry dispatch and two small intrinsic cases (0x608/0x689/0x6b0, 0xa8, 0x151) of the 2005 source; the 2012 body is 5668 bytes with a 3317-byte cold area and hundreds of cases, not attempted
Tuple *__fastcall MscProcessIntrinsic(tagFUNC *f, Tuple *t)
{
    unsigned in = t->intrinNum;
    Tuple *r = t;

    switch (in) {
    case 0x608:
    case 0x689:
    case 0x6b0:
        break;
    case 0xa8:
        MscTypeIntrinArgs(t);
        CgiIntrin(f, t);
        {
            Tuple *dst = t->dst;
            return RdrAddCvts(&dst, g_103fa5e8, t);
        }
    case 0x151: {
        MscTypeIntrinArgs(t);
        Tuple *dst = t->dst;
        Tuple *src = t->src;
        Tuple *a = src->next;
        if (a->next != 0) {
            tagSYM *sym = (tagSYM *)a->sym;
            if (sym->kind == 3)
                break;
            Tuple *tmp = MakeTmpVar(t->type);
            ReplaceSrc(t, a, tmp);
        }
        break;
    }
    default:
        if (in >= 0x736 && in <= 0x73b)
            r = MscCxxIntrin(f, t);
        break;
    }
    return r;
}


