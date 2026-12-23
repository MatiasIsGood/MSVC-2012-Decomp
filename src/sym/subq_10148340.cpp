// sym.obj: the view of a symbol's variable with a type, size and offset; finds or creates it and
// fixes the base's extent. Logic follows the 2005 reference (MSVC-2005-Decomp/c2/sym.c:614),
// names and layouts are the 2012 ones read off this object and src/sym.
#include "equiv_types.h"

int InDPStubProcessing();
void ItfChangePasSymEquivBase(tagSYM *, tagSYM *);
void SSSetBESym(tagSYMBOL *, tagSYM *);
unsigned char MscRestrictAlign(TupleType, int);
void Init(TupleType *, int, unsigned long, int);
struct SymExtra { char pad_0[0x34]; unsigned char kind; };
struct SymName { char pad_0[0x1c]; long offset; };

tagSYM *__fastcall SymFindEquiv(tagSYM *, TupleType, unsigned long, unsigned long, tagSYM **);
tagSYM *__fastcall SymNewEquiv(tagSYM *, TupleType, unsigned long, long);
void __fastcall SymNewBaseEquiv(tagSYM *, tagSYM *, tagSYM *);
void __fastcall SymChangeAlignment(tagSYM *, unsigned char);
void __fastcall SymInsertEquivAt(tagSYM *, tagSYM *, tagSYM *);

// @ 0x10148340 open 63% frame: the original aligns the frame (and esp, -8) for an 8-byte local that a volatile double does not reproduce; block order (profile cold split) and register allocation also differ
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset)
{
    volatile double aligner = (double)(unsigned)sym;
    tagSYM *base = sym->base;
    tagSYM *prev;
    tagSYM *n;
    unsigned long newSize;
    long boff, noff;
    long abs = sym->offset + offset;
    TupleType ty = type;

    (void)aligner;
    if ((size & 0xfff) != 0)
        ty.bits = size & 0xfff;
    n = SymFindEquiv(sym, ty, size, abs, &prev);
    if (n == 0) {
        n = SymNewEquiv(sym, ty, size, abs);
        boff = base->offset;
        noff = n->offset;
        if ((boff > noff || (long)(base->size + boff) < (long)(n->size + noff)) && base->base->symbol != 0) {
            unsigned char nk = ((SymExtra *)n)->kind;
            unsigned cls = (type.bits >> 12) & 0x1f;
            newSize = (unsigned long)(n->size - boff) + noff;
            if (((nk != 3 && nk != 4 && nk != 5 && nk != 6 && nk != 8) ||
                 ((cls == 0xd || cls == 0xe || cls == 0xf) &&
                  ((newSize - 1 <= 0xf && (int)newSize > 0) && (newSize & (newSize - 1)) == 0))) ||
                (int)(newSize - ((SymName *)base->base)->offset) <= 4) {
                if ((base->type.bits & 0xfff) != 0) {
                    if (noff == 0) {
                        tagSYM *orig = n;
                        unsigned bc = (base->type.bits >> 12) & 0x1f;
                        if ((bc == 6 || bc == 7) && cls != 6 && cls != 7) {
                            tagSYM *t2;
                            n->base = base;
                            n->nextEquiv = prev->nextEquiv;
                            prev->nextEquiv = n;
                            TupleType t2type; t2type.bits = (type.bits & 0xf000) | 0x6000; t2 = SymNewEquiv(base, t2type, newSize, noff);
                            prev = n;
                            n = t2;
                        }
                        ItfChangePasSymEquivBase(base, n);
                        n->symbol = base->symbol;
                        SSSetBESym(n->symbol, n);
                        SSSetBESym(n->symbol, n);
                        base->symbol = 0;
                        SymNewBaseEquiv(base, n, prev);
                        return orig;
                    }
                    {
                        TupleType t3;
                        tagSYM *r;
                        if ((cls == 0xd || cls == 0xe || cls == 0xf) &&
                            ((newSize - 1 <= 0xf && (int)newSize > 0) && (newSize & (newSize - 1)) == 0))
                            t3.bits = (type.bits & 0xf000) | (newSize & 0xffff);
                        else if (newSize < 0x1000)
                            t3.bits = (newSize & 0xffff) | 0x6000;
                        else
                            t3.bits = 0x6000;
                        if (prev == base && noff >= 0) {
                            r = SymMakeEquiv(base, t3, newSize, 0);
                            n->base = r;
                            n->nextEquiv = r->nextEquiv;
                            r->nextEquiv = n;
                            return n;
                        }
                        r = SymMakeEquiv(base, t3, newSize, 0);
                        n->base = r;
                        n->nextEquiv = prev->nextEquiv;
                        prev->nextEquiv = n;
                        return n;
                    }
                }
                base->size = newSize;
            }
        }
        if (((SymExtra *)n)->kind == 3 && n->size > base->size && n->offset == 0) {
            unsigned sz = n->type.bits & 0xfff;
            unsigned v;
            int k = 0;
            SymNewBaseEquiv(base, n, prev);
            if (sz != 0) {
                v = sz * 2 - 1;
                while ((v >>= 1) != 0)
                    k++;
                SymChangeAlignment(n, MscRestrictAlign(n->type, k + 1));
                return n;
            }
            v = 4;
            do {
                k++;
                v >>= 1;
            } while (v != 0);
            SymChangeAlignment(n, MscRestrictAlign(n->type, k + 1));
            return n;
        }
        n->base = base;
        n->nextEquiv = prev->nextEquiv;
        prev->nextEquiv = n;
    }
    return n;
}
