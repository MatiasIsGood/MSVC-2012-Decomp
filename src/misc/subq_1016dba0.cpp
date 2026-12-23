// @ 0x1016dba0 open 34% partial: first half only; the first half (source chain, element size, float constant normalisation)
// is transcribed; the make-store and mbarg tails are only sketched
#include "sym.h"

extern TupleType g_103e8168;
extern __declspec(thread) int tls_123f4;

// Normalises a memcpy/memset-style block intrinsic (0x96/0x97) to a legal element size.
// is transcribed; the make-store and mbarg tails are only sketched
void __fastcall MscHandleBlockIntrinsic(Tuple *t, TupleType type)
{
    unsigned short in = t->intrinNum;
    Tuple *a1 = t->src;
    Tuple *a2 = a1->next;
    Tuple *a3 = a2->next;
    int size = type.bits & 0xfff;
    unsigned cls = (type.bits >> 12) & 0x1f;
    Tuple *d1 = a1->sym->sdsu.definition;
    Tuple *d2 = a2->sym->sdsu.definition;
    Tuple *d3 = a3->sym->sdsu.definition;
    int alignLo = d3->src->field_28;
    unsigned char alog = 0;

    for (unsigned v = (unsigned)alignLo; v; v >>= 1)
        ++alog;
    ++alog;

    if (in == 0x97 && cls == 5) {
        if (size == 8) {
            // the 8-byte float path
        }
    }
    if (tls_123f4 == 0 && (size == 0 || (size & (size - 1)) != 0 || size > 4)) {
        if (in == 0x97) {
            if (size < 4)
                t->field_22 = 1;
            if (a1->src->kind == 1 && ((tagSYM *)a1->src->sym)->kind == 3 &&
                a1->src->sym->sdsu.definition)
                Tuple::ChangeSDSUtoSDMU(a1->src->sym->sdsu.definition);
        }
        int chunk = 4;
        while (size % chunk != 0) {
            chunk >>= 1;
            if (chunk == 0)
                break;
        }
        if (chunk == 0)
            chunk = size;
        size = chunk;
    }
    if (in == 0x97) {
        unsigned short ety = (unsigned short)d2->type.bits;
        unsigned ecls = ety >> 12;
        if (ecls == 5 || (ecls == 1 && size != (ety & 0xfff)) || (ecls == 2 && size != (ety & 0xfff))) {
            if (a2->src->kind == 1 && ((tagSYM *)a2->src->sym)->kind == 3 &&
                a2->src->sym->sdsu.definition)
                Tuple::ChangeSDSUtoSDMU(a2->src->sym->sdsu.definition);
            d2->src->type.bits = size | 0x1000;
            d2->type.bits = size | 0x1000;
        }
    }
    if (tls_123f4 == 0) {
        if (size < 2) {
            t->field_22 = (unsigned short)size;
            return;
        }
        Tuple *c;
        Tuple *sd;
        if (size != 0 && (size & (size - 1)) == 0 && ((1 << d3->src->kind) & 6) != 0 &&
            (sd = d3->src->sym->sdsu.definition) != 0 && sd->opcode == 0x530 &&
            sd->src->kind == 2) {
            c = Tuple::Copy(sd->src->next, 0);
            Tuple::Remove(sd, 0);
        } else {
            c = Tuple::MakeIntConst(g_103e8168, size);
            Tuple *r = Tuple::MakeTmpReg(d3->type);
            sd = Tuple::MakeBinary(0x534, d3->type, r, d3->src, c, Tuple::InsertBefore, d3);
            r->sym->sdsu.definition = sd;
            c = sd->dst;
        }
        Tuple::ReplaceSrc(d3, d3->src, c);
        t->field_22 = (unsigned short)size;
    } else {
        t->field_22 = 1;
    }
}
