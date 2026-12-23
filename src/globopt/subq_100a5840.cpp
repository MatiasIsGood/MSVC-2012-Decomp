// globopt.obj: re-enter a tuple's value in the hash table after it changed.
// Ported from the 2005 compiler's globopt.c; GoptRehashMemRefs is inlined by
// the 2012 build, so it is a static here.
#include "tuple.h"

struct tagSYM;
struct HSH;
struct HSHKILL;

struct tagSYM {
    char field_0[4];
    int kind;                       // +4
    char field_8[4];
    tagSYM *base;                   // +0xc
    tagSYM *equivNext;              // +0x10
    char field_14[4];
    void *def;                      // +0x18
    char field_1c[0xc];
    int size, offset;
    unsigned key;
    char field_30[0x18];
    unsigned gflags;                // +0x48
    HSH *hsh;                       // +0x4c
    tagBV *killVector;              // +0x50
    HSHKILL *kills;                 // +0x54
    unsigned char fl6;              // +0x58
    unsigned char fl7;              // +0x59
};

struct HSH {
    unsigned opcode;
    TupleType ty;
    tagSYM *var;
    Tuple *srcs;
};

struct HSHKILL {
    HSHKILL *next;
    tagSYM *killed;
};

extern __declspec(thread) unsigned char tls_0[];
extern int tls_index;
extern void *g_103e7930;
extern int Wvm_flag;

struct IntrinAttr {
    unsigned flags;
    char pad[20];
};
extern IntrinAttr Intrin_attrs[];

// hash.obj
unsigned __fastcall HshOperand(Tuple *, Tuple * = 0);
unsigned __fastcall HshGetLeafVal(unsigned, Tuple *);
tagSYM *__fastcall HshEnter(unsigned long, TupleType, Tuple *, Tuple *);
tagSYM *__fastcall HshEnterLocal(unsigned long, TupleType);
tagSYM *__fastcall HshEnterArgList(Tuple *);
tagSYM *__fastcall HshEnterSrcList(unsigned long, TupleType, unsigned, ...);
void __fastcall HshMakeSrcList(unsigned, ...);
void __fastcall HshInsertKill(Tuple *sym, Tuple *value);
void __fastcall HshAddToKillList(Tuple *sym, Tuple *value);
void __fastcall HshUpdateKillLists(tagSYM *);
tagSYM *__fastcall HshEnterAssign(Tuple *, unsigned char);
tagSYM *__fastcall HshEnterAssertion(unsigned long, TupleType, Tuple *, Tuple *);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char);
void __fastcall AddIndir(Tuple *t, void *symset);

// globopt.obj
void __fastcall GoptRehashDst(tagSYM *, Tuple *, TupleType, unsigned char);
void __fastcall GoptKillExpr(tagSYM *, tagSYM *);
void __fastcall GoptSymFree(tagSYM *);
void __fastcall GoptConvertConstant(TupleType, Tuple *);
unsigned long __fastcall MapOpcode(unsigned long);
int __fastcall MscCanCSEIntrin(unsigned short, Tuple *);
int __fastcall MscWantToCSEIntrin(Tuple *);
unsigned char __fastcall QuerySideEffectDst(Tuple *);

Tuple *MakeIntConst(TupleType type, __int64 value, void *pool);

// @ 0x100a5840 open 51%
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char sdsuDst, unsigned char dstFlag,
                                        unsigned char renameAssign, unsigned char killOld)
{
    Tuple *leaf = 0;
    Tuple *dst;

    // GoptRehashMemRefs(t), inlined: hash the memory operands of src and dst
    for (int which = 0; which < 2; which++) {
        for (Tuple *l = which ? t->dst : t->src; l; l = l->next) {
            if (!((1 << l->kind) & 0x60))
                continue;
            Tuple *c = MakeIntConst(l->type, l->field_28, g_103e7930);
            tagSYM *h = HshEnterLocal(0x4fe, l->type);
            if (h->gflags & 0x40) {
                tagSYM *old = (tagSYM *)l->sym;
                l->sym = h;
                if (old && old->killVector) {
                    Tuple *q = (Tuple *)old->kills;
                    while (q && q->next != (Tuple *)h)
                        q = q->next;
                    if (q && q->next == (Tuple *)h)
                        HshInsertKill((Tuple *)old, (Tuple *)h);
                    else
                        HshAddToKillList((Tuple *)old, (Tuple *)h);
                } else {
                    HshInsertKill((Tuple *)old, (Tuple *)h);
                }
                AddIndir(t, *(void **)(tls_0 + 0xeabc));
            } else {
                Tuple::Free(c);
            }
        }
    }

    switch (t->kind) {
    case 0x10:              // TK_INTRINSIC
        if (((Intrin_attrs[t->intrinNum].flags & 0x20) || MscCanCSEIntrin(t->intrinNum, t))
            && MscWantToCSEIntrin(t) && t->dst && !QuerySideEffectDst(t->dst))
            GoptRehashDst(HshEnterArgList(t), t, t->type, dstFlag);
        // fall through
    case 0x0f:              // TK_MBINSTR
    case 0x0e:              // TK_CALL
    case 0x0d:              // TK_TUPLIST
        dst = t->dst;
        if (dst && (((1 << dst->kind) & 6)) && dst->sym->def) {
            Tuple::FindUseSym(t, dst->sym, &leaf);
            if (leaf->operandFlags & 0x20)
                Tuple::ChangeSDSUtoSDMU(t);
        }
        break;
    case 0x0c: {            // TK_INSTR
        unsigned long op = t->opcode;
        if (op == 0x50d)     // OPARG
            break;
        if (op == 0x510) {   // OPASSIGN
            dst = t->dst;
            if (renameAssign && (((1 << dst->kind) & 6)) && dst->sym->def) {
                Tuple *use = Tuple::FindUseSym(t, dst->sym, &leaf);
                Tuple *h = Tuple::MakeHshSym(0x51a, t->type, (Tuple *)HshOperand(t->src), 0);
                tagSYM *old = t->dst->sym;
                TupleType ty;
                Tuple *nl;
                Tuple::ReplaceDst(t, t->dst, h);
                ty = leaf->type;
                nl = Tuple::ReplaceSrc(use, leaf, h);
                nl->type = ty;
                GoptSymFree(old->base);
                HshEnterAssign(t, 1);
                HshUpdateKillLists(nl->sym);
                return;
            }
            HshEnterAssign(t, 1);
            return;
        }
        if (Tuple::QuerySideEffectHelper(t, 1))
            break;
        if (op == 0x53d) {  // OPCMP
            Tuple *use;
            Tuple *src = t->src;
            Tuple *s1, *s2, *u1, *u2;
            unsigned long uop;
            TupleType uty;
            if (t->field_2c) {
                unsigned char cc = (unsigned char)t->field_3c;
                t->field_2c = (int)HshEnter(HshGetAssertionOpcode(cc), t->type, src, src->next);
                return;
            }
            use = Tuple::FindUseSym(t, t->dst->sym, &leaf);
            if (Tuple::QuerySideEffectHelper(use, 1))
                break;
            use->field_2c = (int)HshEnter(HshGetAssertionOpcode((unsigned char)use->field_3c), t->type, src, src->next);
            uop = use->opcode;
            uty = use->type;
            s1 = (Tuple *)HshOperand(t->src);
            s2 = (Tuple *)HshOperand(t->src->next);
            u1 = (Tuple *)HshOperand(use->src);
            u2 = (Tuple *)HshOperand(use->src->next);
            {
                TupleType t1, t2;
                t1.bits = 0x1004;
                t2.bits = 0x1004;
                HshEnterSrcList(uop, uty, 6, s1, s2, u1, u2,
                                MakeIntConst(t1, use->field_3c, g_103e7930),
                                MakeIntConst(t2, t->type.bits, g_103e7930));
            }
            return;
        } else {
            Tuple *src;
            Tuple *a;
            tagSYM *old;
            TupleType ty;
            dst = t->dst;
            if ((((1 << dst->kind) & 6)) && dst->sym->def && !sdsuDst)
                break;
            if (t->opcode == 0x52c && (dst->type.bits >> 12) == 1 && t->src->kind == 7) {
                Tuple *c = t->src;
                c->field_28 = -c->field_28;
                GoptConvertConstant(t->type, t->src);
                t->opcode = 0x52d;
                op = 0x52d;
            }
            src = t->src;
            ty = dst->type;
            a = (Tuple *)HshOperand(src);
            old = t->dst->sym;
            GoptRehashDst(HshEnter(op, ty, a, a ? (Tuple *)HshOperand(src->next) : 0), t, ty, dstFlag);
            if (killOld && t->dst->sym != old && old->killVector)
                GoptKillExpr(old, 0);
        }
        break;
    }
    default:
        break;
    }
}
