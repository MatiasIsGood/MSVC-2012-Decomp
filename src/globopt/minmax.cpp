// Canonicalising and reverting the max/min idiom.
#include "globopt.h"
#include "accessors.h"

CHECKED_READ(field_3c)
CHECKED_READ(sym)

extern __declspec(thread) unsigned char tls[0xe000];
extern void *g_103e7930;
extern void *g_103e7934;

struct MmFunc {
    char pad_0[8];
    struct MmGraph *graph;
    char pad_c[0x3c];
    int line_base;
};
struct MmGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};

void RemoveSrc(Tuple *t, Tuple *src);
void ChangeToExtract(Tuple *t, Tuple *a, Tuple *b);
void ChangeLeafType(Tuple *t, void *type);
Tuple *MakeIntConst(TupleType type, __int64 value, void *pool);
void AppendSrc(Tuple *t, Tuple *a, Tuple *b);
Tuple *UnlinkDst(Tuple *t, Tuple *dst);
Tuple *ReplaceDst(Tuple *t, Tuple *dst, Tuple *with);
void SymSetSyDef(tagSYM *sym, Tuple *t);
void Remove(Tuple *t);
void ChangeToAddress(Tuple *t, TupleType *type);
Tuple *MakeTmpReg(TupleType type, void *pool);
Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *dst, Tuple *with);
Tuple *MakeIndir(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *d);
Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a,
                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);

// @ 0x1018af30 open 74% layout: the original has a cold arm for the type-mask comparison and keeps the block end and current instruction in registers; this build inlines the arm and spills them
void __fastcall GoptCanonicalizeMinMaxOpquestion(tagFUNC *fn)
{
    MmGraph *g = *(MmGraph **)((char *)fn + 8);
    tagBLOCK *last = *(tagBLOCK **)((char *)g->first + 0x20);
    Tuple *first = *(Tuple **)((char *)g->first + 0x1c);
    Tuple *t = first->next;
    Tuple *end = (Tuple *)last;
    if (t == end)
        return;

    while (t != end) {
        if (t->opcode == 0x512) {
            t = t->next;
            continue;
        }
        unsigned mask = (t->type.bits >> 12) & 0x1f;
        if (mask != 5 && ((1u << mask) & 0x1e) == 0) {
            Tuple *d = t->src;
            if (d && d->kind == 6) {
                Tuple *s = (Tuple *)((tagSYM *)Read_sym(d))->field_18;
                if (s && ((1 << s->kind) & 6) && ((tagSYM *)Read_sym(s))->field_18) {
                    Tuple *i = (Tuple *)((tagSYM *)Read_sym(s))->field_18;
                    if (i->opcode == 0x552) {
                        Tuple *p = (Tuple *)((tagSYM *)Read_sym(s))->field_18;
                        Tuple *x = p->src;
                        Tuple *y = x ? x->next : 0;
                        if (x && x->kind == 3 && y && y->kind == 3) {
                            ChangeToExtract(p, x, y);
                            ChangeToExtract(p, x, y);
                            ChangeLeafType(p, &t->type);
                            ChangeLeafType(p, &t->type);
                            p->type = t->type;
                            Tuple *c = MakeIntConst(t->type, (short)Read_field_3c(d), g_103e7930);
                            AppendSrc(p, c, p);
                            Tuple *c2 = MakeIntConst(t->type, (unsigned char)Read_field_3c(d), g_103e7930);
                            AppendSrc(p, c2, p);
                            Tuple *old = t->dst;
                            Tuple *r = ReplaceDst(t, old, p);
                            if (((1 << r->kind) & 6) && ((tagSYM *)Read_sym(r))->field_18) {
                                tagSYM *sym = (tagSYM *)Read_sym(r);
                                if (!((tagSYM *)sym->field_18)->field_10)
                                    sym->field_18 = (tagSYM *)p;
                                else
                                    SymSetSyDef(sym, p);
                            }
                            Remove(t);
                        }
                    }
                }
            }
        }
        t = t->next;
    }
}

// @ 0x1018eb30 open other: the original rebuilds the min/max operands into a temporary and an indirect store with a frame-based saved pair; this build uses a different register allocation around MakeTmpReg and MakeIndir
void __fastcall GoptRevertMinMaxOpquestion(tagFUNC *fn)
{
    MmGraph *g = *(MmGraph **)((char *)fn + 8);
    Tuple *end = *(Tuple **)((char *)g->first + 0x20);
    Tuple *first = *(Tuple **)((char *)g->first + 0x1c);
    Tuple *t = first->next;

    while (t != end) {
        if (t->opcode != 0x552) {
            t = t->next;
            continue;
        }
        Tuple *d = t->src;
        Tuple *a = d ? d->next : 0;
        Tuple *b = a ? a->next : 0;
        if (!b || b->next) {
            t = t->next;
            continue;
        }
        Tuple *x = (Tuple *)((tagSYM *)a->sym)->field_18;
        Tuple *y = (Tuple *)((tagSYM *)b->sym)->field_18;
        if (!x || x->kind != 7) {
            t = t->next;
            continue;
        }

        ChangeToAddress(x, &x->type);
        ChangeToAddress(y, &y->type);
        void *ty = *(void **)(tls + 0xdca0);
        ChangeLeafType(x, ty);
        ChangeLeafType(y, ty);
        t->type.bits = (unsigned)ty;
        Tuple *s1 = a->next;
        Tuple *s2 = b->next;
        RemoveSrc(t, s1);
        RemoveSrc(t, s2);

        Tuple *tmp = MakeTmpReg(t->type, g_103e7930);
        Tuple *old = t->dst;
        Tuple *r = ReplaceAndUnlinkDst(t, old, tmp);
        Tuple *sym = (Tuple *)((tagSYM *)r->sym)->field_18;
        if (sym && !((tagSYM *)sym->sym)->field_10)
            ((tagSYM *)sym->sym)->field_18 = (tagSYM *)t;
        else
            SymSetSyDef((tagSYM *)r->sym, t);

        Tuple *ind = MakeIndir(0x4fe, t->type, r, 0, 0, Tuple::InsertAfter, t);
        Tuple *mv = MakeUnary(0x512, t->type, tmp, Tuple::InsertAfter, t);
        if (((1 << t->kind) & 6) && ((tagSYM *)t->sym)->field_18) {
            SymSetSyDef((tagSYM *)t->sym, mv);
        }
        t = t->next;
    }
}
