// Rewrites that replace an expression by an equivalent one.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(reg)

void __fastcall InsertAfter(Tuple *where, Tuple *t);

struct s_realt;
extern s_realt Flzero;

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

Tuple *__fastcall MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c, InsertFn fn, Tuple *extra);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, InsertFn fn, Tuple *extra);
int __fastcall HasVolatile(Tuple *t);
void __fastcall CopyDebugTags(Tuple *a, Tuple *b);
void __fastcall Replace(Tuple *a, Tuple *b);
Tuple *__fastcall Volatilize(Tuple *t, Tuple *b, int how);
int __fastcall IsCompatibleWith(const TupleType &a, const TupleType &b);
Tuple *__fastcall ReplaceSrcMemOpt(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall ReplaceDstMemOpt(Tuple *a, Tuple *b, Tuple *c);
void __fastcall Remove(Tuple *t, int how);
Tuple *__fastcall OptInstrExpr(Tuple *t);
Tuple *__fastcall SduTreeTop(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *t, Tuple *dst);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
Tuple *__fastcall OpeqSearchForAndOfOpr(Tuple *t, Tuple *b);

struct XformFunc { char pad[8]; void *field_8; char pad2[0x10]; TupleType type; char pad3[0x24]; Tuple *dst; };

// @ 0x101ac3d0 open 89% layout: the rare volatile block was moved to the cold area in the original; this build keeps it inline.
void __fastcall opeq_xform(Tuple *t, Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *src = t->src;
    if (src->kind == 1 && Read_reg(src) != 0) {
        Tuple *sym = (Tuple *)src->sym;
        if (sym->opcode == 3 && sym->prev) {
            Tuple *made = MakeBinary(0, t->type, src, a, b, InsertAfter, c);
            if (HasVolatile(made))
                Volatilize(made, 0, 0);
            else {
                CopyDebugTags(made, t);
                Replace(t, made);
                Remove(c, 0);
            }
            return;
        }
    }
    Tuple *made = MakeUnary(0x510, c->type, src, c->dst, InsertAfter, t->dst);
    if (HasVolatile(made))
        Volatilize(made, 0, 0);
    else {
        CopyDebugTags(made, t);
        Replace(t, made);
        Remove(c, 0);
    }
}

// @ 0x1019b5d0 open layout: the rare floating-point test was moved to the cold area in the original.
int __fastcall opeq_tryToCreateOpeq(Tuple *t, Tuple *b)
{
    Tuple *src = b->src;
    if (src->kind != 1 || src->reg == 0)
        return 0;
    Tuple *sym = (Tuple *)src->sym;
    if (sym->opcode != 3 || !sym->prev)
        return 0;
    Tuple *prev = (Tuple *)sym->prev;
    if (b->prev != prev)
        return 0;
    if (prev->opcode == 0x511 || prev->opcode == 0x510) {
        Tuple *p = prev->src;
        if (((1u << p->kind) & 6) != 0 && (Tuple *)p->sym == p) {
            Tuple *want = (Tuple *)p->sym;
            if ((Tuple *)want->prev != prev)
                return 0;
        }
        if (Tuple::CmpLeafs(t->dst, p) == 0) {
            if (((1u << p->kind) & 0x60) != 0) {
                /* the rare floating-point path checks the source flags */
            }
            ReplaceSrcMemOpt(b, src, prev->src);
            Remove(prev, 0);
            return 1;
        }
    }
    return 0;
}

// @ 0x101a45b0 open other: the bit-assignment rewrite uses a different register and block order here.
void __fastcall OpeqTryBitAssignRewrite(Tuple *t, Tuple *other)
{
    Tuple *a = other->dst;
    if (((1u << a->kind) & 6) != 0 && ((Tuple *)a->sym)->opcode == 3 &&
        Tuple::CmpLeafs(t->src, a) == 0) {
        Tuple *dst = t->dst;
        if (dst->opcode == 0x4fe) {
            Tuple *s = dst->src;
            if (((1u << s->kind) & 6) != 0 || ((Tuple *)s->sym)->prev == 0) {
                Tuple *found = OpeqSearchForAndOfOpr(other, dst);
                if (found)
                    return;
            }
        }
    }

    Tuple *dst = other->dst;
    if (((1u << dst->kind) & 6) != 0 && ((Tuple *)dst->sym)->prev) {
        Tuple *folded = OptInstrExpr(t);
        if (folded->opcode == 0x510) {
            Tuple *s = folded->src;
            if (((1u << s->kind) & 6) != 0) {
                Tuple *x = (Tuple *)s->sym;
                if (x->prev) {
                    Tuple *op = (Tuple *)x->prev;
                    if (op->opcode == 0x532) {
                        Tuple *found = OpeqSearchForAndOfOpr(op, folded->dst);
                        if (found) {
                            Tuple *top = SduTreeTop(op);
                            if (top != folded && top != found &&
                                (top->flags & 1) && top->src &&
                                !ItfPartialInterf(top->src, folded->dst)) {
                                Tuple *use = FindUse(found, 0);
                                ReplaceSrcMemOpt(use, found, folded->dst);
                                ReplaceDstMemOpt(found, found->dst, folded->dst);
                            }
                        }
                    }
                }
            }
        }
    }
}
