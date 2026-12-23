// @ 0x100b00b0 open 52%
// The final lowering pass over every instruction of the function (finlower.obj).
#include "tuple.h"

struct tagSYMBOL;
struct tagBLOCK;

struct tagSYM {
    TupleType field_0;                              // 0
    char pad_4[8];                                  // 4
    union { int key; tagSYM *base; };                // 0xc
    char pad_10[8];                                 // 0x10
    Tuple *def;                                     // 0x18
    char pad_1c[8];                                 // 0x1c
    tagSYM *field_24;                               // 0x24
    char pad_28[0xc];                               // 0x28
    unsigned char kind;                             // 0x34
    char pad_35[7];                                 // 0x35
    void *ssr;                                      // 0x3c
};
struct LeafInfo { int value; char pad_4[4]; unsigned char kind; };
static TupleType TT(unsigned bits) { TupleType t; t.bits = bits; return t; }

struct tagFUNC {
    char pad_0[8];
    struct LoBody *field_8;                         // 8
    char pad_c[0x48 - 0xc];
    int baseLine;                                   // 0x48
    char pad_4c[0x70 - 0x4c];
    Tuple *field_70;                                // 0x70
    char pad_74[0xac - 0x74];
    int flags;                                      // 0xac
    char pad_b0[0xe4 - 0xb0];
    unsigned field_e4;                              // 0xe4
};

struct LoBlock {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

struct LoBody {
    LoBlock *first;                                 // 0
    LoBlock *last;                                  // 4
};

struct tagMOD {
    char pad_0[0x394];
    unsigned flags454;                              // 0x394
};

extern int tls_index;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_ec38;
extern __declspec(thread) tagMOD *tls_850;
extern int FWvmSafe;
extern int Speed;
extern int FWvmManagedNative;
extern int Wvm_flag;
extern int lowerGenIntSSE2Scalar;
extern int PogoFlag;

// Tuple helpers the original keeps as calls.
void __fastcall LoFinalXorRegReg(Tuple *t, int setCC);
int __fastcall LoFinalLEAtoMOV(Tuple *t);
int __fastcall MdmRegsEqual(Tuple *a, Tuple *b);
void __fastcall TrySignBitTestPeep(Tuple *t);
void __fastcall MscVolatileCleanup(tagFUNC *f);
tagSYMBOL *__fastcall newlabel();
void __fastcall InsertBefore(Tuple *where, Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
int __fastcall LfTryAnd0ToXorPeep(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall PpExtraCompare(Tuple *t, Tuple *a, Tuple *b, Tuple *c, int *out);
Tuple *__fastcall LoMakePopReg(int reg, Tuple *t);
Tuple *__fastcall LoMakePushReg(int reg, Tuple *t);
Tuple *__fastcall try_fxch_peep(Tuple *t);
Tuple *__fastcall try_fld_fstp_peep(Tuple *t);
Tuple *__fastcall try_rev_op_peep(Tuple *t);
Tuple *__fastcall try_op_pop_peep(Tuple *t);
void __fastcall LfFPCanonicalFormSrc(Tuple *t);
void __fastcall LfFPCanonicalFormDst(Tuple *t);
int __fastcall LoFinalTupIsCommutative(Tuple *t);
int __fastcall LoFinalIncDecOpt(Tuple *t, Tuple **next);
void __fastcall LoFinalAddToIncOpt(Tuple *t);
void __fastcall LoFinalSHLtoADD(Tuple *t);
int __fastcall LoFinalLeftShiftToAdd(int n);
void __fastcall LoFinalNoopInst(Tuple *t, tagSYM *pend);
void __fastcall LoFinalSahfOpt(Tuple *t);
int __fastcall CgiFinalLowerHardIntrin(Tuple *t);
Tuple *__fastcall SehAddNBRefLabel(Tuple *t);
int __fastcall LoRewriteOpscale(Tuple *t, Tuple *leaf);
int __fastcall LoRewriteEBPOpindexed(Tuple *t, Tuple *leaf, int isSrc);
int __fastcall LoTryCMOVBlock(Tuple *t);
void __fastcall TupRemove(Tuple *t);
Tuple *__fastcall TupFindNextInstr(Tuple *t);
int __fastcall TupCmpLeafs(Tuple *a, Tuple *b);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned cc);
Tuple *__fastcall TupFindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
Tuple *__fastcall TupFindSrcSym(Tuple *t, tagSYM *sym);
void __fastcall CCSetUse(Tuple *t);
void __fastcall TupPrependDst(Tuple *t, Tuple *d);
extern unsigned char TupCCReverse[];
extern "C" __int64 __cdecl FixIval(__int64, TupleType);

// Tuple::kind values used here.
enum { TK_REG = 1, TK_SYM = 2, TK_ICONST = 4, TK_EA = 5, TK_CODEADDR = 9, TK_SWITCH = 0x11,
       TK_INTRINSIC = 6, TK_RETURN = 0x13, TK_EXIT = 0x14 };

void __fastcall LoFinalLower(tagFUNC *f)
{
    tagSYM *pend = 0;
    Tuple *movSrc = 0;
    Tuple *movDst = 0;
    Tuple *flagLeaf = 0;
    Tuple *end = f->field_8->last->end;
    Tuple *t;
    Tuple *nxt = 0;
    Tuple *p, *q, *l, *tmpuse;
    unsigned op;
    tagSYM *flagsSym = (tagSYM *)(tls_113f4 + 0x89e4);



    auto remove_t = [&]() {
        Tuple::Remove(t, 0);
        nxt = 0;
    };
    auto op33 = [&]() {
        if (t->opcode == 0x33)
            TrySignBitTestPeep(t);
    };
    auto fp_canon = [&]() {
        LfFPCanonicalFormSrc(t);
        LfFPCanonicalFormDst(t);
    };
    auto case_45 = [&]() {
        nxt = try_rev_op_peep(t);
        if (nxt == t->next)
            nxt = try_op_pop_peep(t);
    };
    auto case_4b = [&]() {
        nxt = try_op_pop_peep(t);
    };
    // The floating-point compare folding; returns true when the next tuple is next.
    auto case_5d = [&]() -> bool {
        p = t->prev;
        if (p->opcode == 0x60 && p->src->kind == KIND_REG && p->src->reg->kind == 3
            && p->src->reg->key == 0x2f) {
            l = t->src->next;
            if (l->kind == KIND_REG && l->reg->kind == 3 && l->reg->key != 0x2f)
                Tuple::ReplaceSrc(t, t->src->next, Tuple::MakePhysReg(l->reg->key, l->type));
            Tuple::ReplaceSrc(t, t->src, t->prev->src);
            t->opcode = (t->opcode != 0x5d ? 0xab : 0) + 0x5c;
            LfFPCanonicalFormDst(t);
            Tuple::Remove(t->prev, 0);
            return true;
        }
        if (op == 0x108) {
            for (q = p; q != 0; q = q->prev) {
                if (q->opcode == 0xb9)
                    continue;
                if (nxt != 0) {
                    Tuple *q2 = q->prev;
                    Tuple *q3 = q2 ? q2->prev : 0;
                    if (t->src->next->kind == KIND_REG && t->src->next->reg->kind == 3
                        && t->src->next->reg->key == 0x30 && nxt->opcode == 0x63
                        && nxt->src->kind == KIND_REG && nxt->src->reg->kind == 3
                        && nxt->src->reg->key == 0x2f) {
                        unsigned qop = q->opcode;
                        if (qop == 0x60
                            && ((q->src->kind == KIND_REG && q->src->reg->kind == 3)
                                || t->type.bits == q->type.bits)
                            && q2 != 0 && q2->opcode == 0x60 && q2->src->kind == KIND_REG
                            && q2->src->reg->kind == 3 && q2->src->reg->key == 0x2f) {
                            Tuple::Remove(q2, 0);
                            p = nxt->next;
                            Tuple::Remove(nxt, 0);
                            nxt = p;
                            l = q->src;
                            if (l->kind == KIND_REG && l->reg->kind == 3 && l->reg->key != 0x2f)
                                Tuple::ReplaceSrc(q, q->src, Tuple::MakePhysReg(l->reg->key, l->type));
                            return true;
                        }
                        if (qop == 0x5f && q->src->kind == KIND_REG && q->src->reg->kind == 3
                            && q->src->reg->key == 0x30 && q2 != 0 && q2->opcode == 0x60
                            && ((q2->src->kind == KIND_REG && q2->src->reg->kind == 3)
                                || t->type.bits == q2->type.bits)
                            && q3 != 0 && q3->opcode == 0x60 && q3->src->kind == KIND_REG
                            && q3->src->reg->kind == 3 && q3->src->reg->key == 0x2f) {
                            Tuple::Remove(q3, 0);
                            l = q2->src;
                            if (l->kind == KIND_REG && l->reg->kind == 3 && l->reg->key != 0x2f)
                                Tuple::ReplaceSrc(q2, q2->src, Tuple::MakePhysReg(l->reg->key, l->type));
                            t->opcode = 0x107;
                            LfFPCanonicalFormDst(t);
                            p = nxt;
                            TupPrependDst(p, Tuple::MakePhysReg(0x30, t->src->type));
                            return true;
                        }
                        if (qop == 0x60 && q->src->kind == KIND_REG && q->src->reg->kind == 3
                            && q->src->reg->key == 0x30) {
                            l = t->src;
                            if (((1u << t->dst->kind) & 0x7e) != 0 && t->dst->sym->def != 0) {
                                Tuple *u1 = TupFindUseSym(t, t->dst->sym, 0);
                                if (u1->opcode == 0xa6) {
                                    Tuple *u2 = TupFindUseSym(u1, u1->dst->sym, 0);
                                    Tuple *c = u2->src;
                                    if (c->next->kind == TK_ICONST && c->next->field_28 == 0x44) {
                                        Tuple *u3 = TupFindUseSym(u2, u2->dst->sym, 0);
                                        unsigned char cc = CCPTupCondcode(u3);
                                        if (cc == 0xd || cc == 0xe) {
                                            Tuple::Remove(q, 0);
                                            p = nxt->next;
                                            Tuple::Remove(nxt, 0);
                                            nxt = p;
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            }
            return false;
        }
        // 0x5d: not the foldable form
        if (p->opcode != 0x60 || t->type.bits != p->type.bits || ((1u << t->src->kind) & 0x60) == 0
            || t->src->kind != KIND_REG || t->src->reg->kind != 3 || t->src->reg->key != 0x2f
            || t->src->next->kind != KIND_REG || t->src->next->reg->kind != 3
            || t->src->next->reg->key != 0x30) {
            if (nxt->opcode == 99 && tls_dcf4 != 0 && FWvmSafe == 0
                && t->src->kind == KIND_REG && t->src->next->kind == KIND_REG
                && t->src->reg->key == 0x2f && t->src->next->reg->key == 0x30
                && nxt->src->reg->key == 0x2f) {
                t->opcode = 0x5e;
                p = nxt->next;
                Tuple::Remove(nxt, 0);
                nxt = p;
            }
            LfFPCanonicalFormSrc(t);
            LfFPCanonicalFormDst(t);
            return false;
        }
        t->opcode = 0x5c;
        LfFPCanonicalFormDst(t);
        Tuple::ReplaceSrc(t, t->src->next, t->prev->src);
        Tuple::Remove(t->prev, 0);
        if (((1u << t->dst->kind) & 0x7e) == 0 || t->dst->sym->def == 0) {
            Tuple::Remove(t, 0);
            nxt = 0;
            return true;
        }
        l = t->dst;
        q = TupFindUseSym(t, l->sym, &l);
        q = TupFindUseSym(q, q->dst->sym, &l);
        q = TupFindUseSym(q, q->dst->sym, &l);
        CCPChangeCC(q, TupCCReverse[CCPTupCondcode(q)]);
        return true;
    };

    for (t = f->field_8->first->first->next; t != end; t = nxt) {
        nxt = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = f->baseLine + t->line;
        l = Tuple::FindSrcRegInterf(t, flagsSym);
        if (l != 0 && ((1u << l->kind) & 6) != 0 && l->sym->def != 0)
            pend = 0;
        l = Tuple::FindDstRegInterf(t, flagsSym);
        if (l != 0 && ((1u << l->kind) & 6) != 0 && l->sym->def != 0)
            pend = l->sym;
        if (t->src) {
            LoRewriteOpscale(t, t->src);
            LoRewriteEBPOpindexed(t, t->src, 1);
            if (t->src->next)
                LoRewriteEBPOpindexed(t, t->src->next, 1);
        }
        if (t->dst)
            LoRewriteEBPOpindexed(t, t->dst, 0);

        op = t->opcode;
        if (op > 0x108) {
            if (op > 0x269) {
                if (op - 0x294 < 0x46) {
                    switch (op) {
                    case 0x294:
                        continue;
                    case 0x298:
                        if (CgiFinalLowerHardIntrin(t) != 0)
                            remove_t();
                        break;
                    case 0x2d2:
                    case 0x2d7:
                        if (op == 0x2d7)
                            *(unsigned *)((char *)t->field_2c + 0x2c) = (unsigned)SehAddNBRefLabel(t);
                        else
                            *(unsigned *)((char *)t->field_2c + 0x20) = (unsigned)SehAddNBRefLabel(t);
                        break;
                    case 0x2d9:
                        l = t->dst;
                        if (l != 0 && ((1u << l->kind) & 0x7e) != 0 && l->sym->def != 0) {
                            tmpuse = TupFindUseSym(t, l->sym, &q);
                            if (tmpuse->kind == TK_SWITCH || tmpuse->kind == TK_INTRINSIC
                                || tmpuse->opcode == 0x298)
                                Tuple::AppendDst(tmpuse, Tuple::MakePhysReg(t->dst->reg->key, t->dst->type));
                        }
                        break;
                    }
                }
                LoFinalNoopInst(t, pend);
                continue;
            }
            if (op > 0x267) {
                if (t->dst->kind == KIND_REG && t->src->kind == KIND_REG && t->dst->reg == t->src->reg) {
                    t = t->prev;
                    Tuple::Remove(t->next, 0);
                }
                if (lowerGenIntSSE2Scalar != 0 && t->opcode == 0x1fc) {
                    unsigned cd = t->dst->type.bits >> 12;
                    if (cd == 0xd || cd == 0xe || cd == 0xf) {
                        unsigned cs;
                        l = t->src;
                        cs = l->type.bits >> 12;
                        if ((cs == 0xd || cs == 0xe || cs == 0xf) && t->dst->kind == KIND_REG
                            && l->kind == KIND_REG && l->sym->base->ssr != 0)
                            t->opcode = 0x1fd;
                    }
                }
                LoFinalNoopInst(t, pend);
                continue;
            }
            switch (op) {
            case 0x11f: case 0x125: case 0x17f: case 0x181: case 0x189: case 0x1fd:
                if (t->dst->kind == KIND_REG && t->src->kind == KIND_REG && t->dst->reg == t->src->reg) {
                    t = t->prev;
                    Tuple::Remove(t->next, 0);
                }
                if (lowerGenIntSSE2Scalar != 0 && t->opcode == 0x1fc) {
                    unsigned cd = t->dst->type.bits >> 12;
                    if (cd == 0xd || cd == 0xe || cd == 0xf) {
                        unsigned cs;
                        l = t->src;
                        cs = l->type.bits >> 12;
                        if ((cs == 0xd || cs == 0xe || cs == 0xf) && t->dst->kind == KIND_REG
                            && l->kind == KIND_REG && l->sym->base->ssr != 0)
                            t->opcode = 0x1fd;
                    }
                }
                break;
            case 0x1cb:
                p = t->src->next;
                t->opcode = 0x2c;
                t->src = Tuple::Copy(t->dst, 0);
                t->src->next = Tuple::Copy(t->dst, 0);
                t->src->next->next = p;
                break;
            case 0x1cc:
                p = t->src;
                t->src = Tuple::Copy(t->dst, 0);
                t->src->next = Tuple::Copy(t->dst, 0);
                t->src->next->next = p;
                break;
            case 0x1cd:
                Tuple::Remove(t, 0);
                continue;
            case 0x1ce: case 0x1cf: case 0x1d0: case 0x1d1: {
                int copy2 = 0;
                if (op == 0x1d0) {
                    t->opcode = 0x140;
                } else if (op == 0x1cf) {
                    t->opcode = 0xfc;
                    copy2 = 1;
                } else if (op == 0x1d1) {
                    t->opcode = 0x19c;
                } else {
                    t->opcode = 0x34;
                    copy2 = 1;
                }
                if (!copy2) {
                    l = t->dst;
                    if (((1u << l->kind) & 0x7e) != 0 && l->sym->def != 0) {
                        tmpuse = TupFindUseSym(t, l->sym, &q);
                        p = TupFindSrcSym(tmpuse, l->sym);
                        if ((tmpuse->opcode == 0x125 || tmpuse->opcode == 0x189)
                            && tmpuse->src->kind != KIND_REG && tmpuse->src->next == p
                            && tmpuse->dst->reg == l->reg) {
                            Tuple::RemoveSrc(tmpuse, tmpuse->src->next);
                            Tuple::Remove(t, 0);
                            continue;
                        }
                    }
                    copy2 = 1;
                }
                if (copy2) {
                    t->src = Tuple::Copy(t->dst, 0);
                    t->src->next = Tuple::Copy(t->dst, 0);
                }
                break;
            }
            }
            LoFinalNoopInst(t, pend);
            continue;
        }
        if (op == 0x108) {
            if (case_5d())
                continue;
            LoFinalNoopInst(t, pend);
            continue;
        }
        if (op - 1 > 0xfd) {
            LoFinalNoopInst(t, pend);
            continue;
        }

        switch (op) {
        case 1: {
            // mov
            Tuple *dst = t->dst;
            Tuple *src;
            if (dst->kind == KIND_REG) {
                if (pend == 0) {
                    movSrc = t->src;
                    movDst = dst;
                    src = t->src;
                    if ((1u << src->kind) & 0x380) {
                        int c = src->field_28;
                        if (c == 0) {
                            t->opcode = 0x34;
                            Tuple::Free(src);
                            t->src = Tuple::UseLeaf(dst);
                            t->src->next = Tuple::UseLeaf(dst);
                            Tuple::AppendDst(t, Tuple::MakePhysReg(0x75, TT(0x9000)));
                            break;
                        }
                        if (c == (int)FixIval(-1, src->type)) {
                            t->opcode = 0x30;
                            t->src = Tuple::UseLeaf(dst);
                            t->src->next = src;
                            Tuple::AppendDst(t, Tuple::MakePhysReg(0x75, TT(0x9000)));
                            break;
                        }
                        if (Speed == 0 && (t->type.bits & 0xfff) == 4 && c == (int)FixIval(1, src->type)) {
                            t->opcode = 0x34;
                            Tuple::Free(src);
                            t->src = Tuple::UseLeaf(dst);
                            t->src->next = Tuple::UseLeaf(dst);
                            Tuple::AppendDst(t, Tuple::MakePhysReg(0x75, TT(0x9000)));
                            t = Tuple::MakeUnary(0x21, t->type, t->dst, t->src, InsertAfter, t);
                            Tuple::AppendDst(t, Tuple::MakePhysReg(0x75, TT(0x9000)));
                            break;
                        }
                    } else {
                        p = t->prev;
                        if (LoFinalTupIsCommutative(p) != 0 && src->next == 0 && src->kind == KIND_REG
                            && src->reg->kind == 3 && src->sym->def != 0 && p->dst->kind == KIND_REG
                            && p->src->next->kind == KIND_REG && dst->reg != src->reg
                            && p->dst->reg == src->reg && dst->reg == p->src->next->reg
                            && dst->next == 0) {
                            Tuple *a = p->src;
                            Tuple *b = a->next;
                            p->src = b;
                            b->next = a;
                            a->next = 0;
                            Tuple::ReplaceDst(p, p->dst, Tuple::MakePhysReg(p->src->reg->key, p->dst->type));
                            Tuple::ReplaceSrc(t, t->src, Tuple::MakePhysReg(p->dst->reg->key, t->src->type));
                        } else if (movDst->kind == KIND_REG && movSrc->kind == KIND_REG
                                   && movSrc->sym->kind == 4
                                   && ((LeafInfo *)movSrc->sym->field_24)->kind == TK_ICONST
                                   && ((LeafInfo *)movSrc->sym->field_24)->value == 0
                                   && movDst->reg != movSrc->reg) {
                            t->opcode = 0x34;
                            Tuple::ReplaceSrc(t, movSrc, dst);
                            Tuple::AppendSrc(t, t->dst, 0);
                            CCSetUse(t);
                            break;
                        }
                    }
                }
                // mov_tail
                src = t->src;
                if (src->kind == KIND_REG && t->dst->reg == src->reg
                    && (FWvmManagedNative == 0 || Wvm_flag != 0
                        || ((src->sym->kind ^ t->dst->sym->kind) & 0x40) == 0)) {
                    Tuple::Remove(t->prev->next, 0);
                } else if (Speed == 0 && src->kind == TK_ICONST && (t->type.bits & 0xfff) == 4
                           && (int)(signed char)src->field_28 == src->field_28) {
                    Tuple *push = Tuple::MakeBinary(0xd, TT(0x1004), Tuple::MakePhysReg(5, TT(0x1004)),
                                                    Tuple::MakeIntConst(TT(0x1004), (__int64)src->field_28),
                                                    Tuple::MakePhysReg(5, TT(0x1004)), InsertAfter, t);
                    p = LoMakePopReg(t->dst->reg->key, push);
                    Tuple::Remove(t, 0);
                    t = p;
                }
            } else if (Speed == 0 && pend == 0 && ((1u << t->src->kind) & 0x380)
                       && (dst->operandFlags & 0x40) == 0) {
                src = t->src;
                if ((t->type.bits & 0xfff) > 1) {
                    if (src->field_28 == 0) {
                        p = Tuple::MakeBinary(0x2e, t->type, dst, src, 0, 0, 0);
                        Tuple::Replace(t, p);
                        Tuple::AppendDst(p, Tuple::MakePhysReg(0x75, TT(0x9000)));
                    } else if (src->field_28 == (int)FixIval(-1, t->type)) {
                        p = Tuple::MakeBinary(0x30, t->type, dst, src, 0, 0, 0);
                        Tuple::Replace(t, p);
                        Tuple::AppendDst(p, Tuple::MakePhysReg(0x75, TT(0x9000)));
                    }
                }
            }
            break;
        }
        case 0xe: {
            // a load of ecx that a following `add esp,n` can absorb
            if (Speed == 0 && nxt->opcode == 0x2d && nxt->dst->kind == KIND_REG
                && nxt->dst->reg->key == 5 && nxt->src->next->kind == TK_ICONST
                && Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + 0x89e4 + 2 * 0x30)) != 0) {
                int n = nxt->src->next->field_28;
                if (n == 4) {
                    Tuple::Remove(nxt, 0);
                    nxt = LoMakePopReg(2, t);
                } else if (n == 8) {
                    Tuple::Remove(nxt, 0);
                    LoMakePopReg(2, t);
                    nxt = LoMakePopReg(2, t);
                }
            }
            break;
        }
        case 0x1e:
        case 0x21:
            if (pend != 0 || LoFinalIncDecOpt(t, &nxt) == 0)
                break;
            continue;
        case 0x2d:
        case 0x32: {
            // add / sub
            if (pend == 0) {
                if (nxt != 0 && nxt->opcode == (op != 0x2d ? 0x2d : 0x32)
                    && Tuple::AreSameFinalLeaf(t->dst, nxt->dst) != 0
                    && (((1u << t->dst->kind) & 0x7e) == 0 || (t->dst->operandFlags & 0x40) == 0)
                    && (((1u << nxt->dst->kind) & 0x7e) == 0 || (nxt->dst->operandFlags & 0x40) == 0)
                    && Tuple::AreSameFinalLeaf(t->src->next, nxt->src->next) != 0
                    && (((1u << t->src->next->kind) & 0x7e) == 0 || (t->src->next->operandFlags & 0x40) == 0)
                    && (((1u << nxt->src->next->kind) & 0x7e) == 0 || (nxt->src->next->operandFlags & 0x40) == 0)
                    && ((l = Tuple::FindDstRegInterf(t, flagsSym)) == 0
                        || ((1u << l->kind) & 0x7e) == 0 || l->sym->def == 0)) {
                    p = t->prev;
                    Tuple::Remove(t, 0);
                    Tuple::Remove(nxt, 0);
                    nxt = p->next;
                    continue;
                }
                if (t->src->kind == TK_REG && t->src->next->kind == TK_ICONST) {
                    if (LoFinalIncDecOpt(t, &nxt) != 0)
                        continue;
                    if (t->opcode != 0x2d && t->opcode != 0x32)
                        break;
                }
            }
            if (Speed == 0 && t->src->kind == TK_REG && t->src->next->kind == TK_ICONST
                && (t->type.bits & 0xfff) == 4) {
                if (pend != 0) {
                    q = t->next;
                    l = flagLeaf;
                    while (q != 0 && (!(q->flags & TUPLE_IS_INSTR) || (l = TupFindSrcSym(q, pend)) == 0))
                        q = q->next;
                    flagLeaf = l;
                    if (flagLeaf == 0 || flagLeaf->reg->key != 0x7d)
                        break;
                }
                LoFinalAddToIncOpt(t);
            }
            if (FWvmManagedNative == 0 || Wvm_flag != 0) {
                if (t->opcode == 0x32 && t->dst->kind == KIND_REG && t->dst->reg->key == 5
                    && t->src->next->kind == TK_ICONST && PogoFlag != 1 && pend == 0) {
                    int n = t->src->next->field_28;
                    if (n == 4) {
                        p = LoMakePushReg(2, t);
                        if (t == f->field_70)
                            f->field_70 = 0;
                        Tuple::Remove(t, 0);
                        t = p;
                        break;
                    }
                    if (Speed == 0 && n == 8) {
                        p = LoMakePushReg(2, t);
                        nxt = LoMakePushReg(2, p);
                        if (t == f->field_70)
                            f->field_70 = 0;
                        Tuple::Remove(t, 0);
                        t = p;
                        break;
                    }
                }
                if (t->opcode == 0x2d && t->dst->kind == KIND_REG && t->dst->reg->key == 5
                    && t->src->next->kind == TK_ICONST) {
                    Tuple *r = TupFindNextInstr(t);
                    if (r != 0 && r->kind == TK_RETURN) {
                        int n = t->src->next->field_28;
                        if (n == 4) {
                            p = LoMakePopReg(2, t);
                            Tuple::Remove(t, 0);
                            t = p;
                        } else if (Speed == 0 && n == 8) {
                            p = LoMakePopReg(2, t);
                            nxt = LoMakePopReg(2, p);
                            Tuple::Remove(t, 0);
                            t = p;
                        }
                    }
                }
            }
            break;
        }
        case 0x2e:
        case 0x30: {
            // and / or
            if (tls_dcf4 == 0 || FWvmSafe != 0) {
                op33();
                break;
            }
            if (nxt->opcode == op && t->src->next->kind == TK_ICONST && nxt->src->next->kind == TK_ICONST
                && Tuple::AreSameFinalLeaf(t->dst, nxt->dst) != 0) {
                Tuple *c = nxt->src->next;
                unsigned val = c->field_28;
                if (t->opcode == 0x30)
                    val |= t->src->next->field_28;
                else
                    val &= t->src->next->field_28;
                c->field_28 = (int)FixIval((__int64)val, t->src->next->type);
                Tuple::Remove(t, 0);
                continue;
            }
            if (t->opcode != 0x2e || LfTryAnd0ToXorPeep(t) == 0) {
                op33();
                break;
            }
            continue;
        }
        case 0x2f: {
            // cmp
            nxt = PpExtraCompare(t, (Tuple *)&pend, 0, 0, 0);
            if (t->prev->opcode != 0x2f)
                continue;
            if (t->opcode == 0x2f) {
                movDst = t->src;
                if (movDst->kind == KIND_REG && movDst->sym->kind == 4
                    && ((LeafInfo *)movDst->sym->field_24)->kind == TK_ICONST
                    && ((LeafInfo *)movDst->sym->field_24)->value == 0) {
                    movSrc = movDst;
                    movDst = movDst->next;
                } else {
                    movSrc = movDst->next;
                }
            }
            l = t->src;
            if (l->kind == KIND_REG && l->next->kind == TK_ICONST && l->next->field_28 == 0) {
                t->opcode = 0x33;
                Tuple::ReplaceSrc(t, l->next, l);
            }
            break;
        }
        case 0x33:
            op33();
            break;
        case 0x2a: {
            // shl
            if (tls_dcf4 != 0 && FWvmSafe == 0 && t->src->kind == KIND_REG) {
                l = t->src->next;
                if ((1u << l->kind) & 0x380) {
                    unsigned lo = l->field_28;
                    int hi = l->field_2c;
                    if ((lo == 1 && hi == 0)
                        || (hi >= 0 && (hi > 0 || lo > 1) && LoFinalLeftShiftToAdd(lo) != 0))
                        LoFinalSHLtoADD(t);
                }
            }
            break;
        }
        case 0xae:
            if (Speed != 0 || (tls_850->flags454 & 0x10) != 0)
                LoFinalSahfOpt(t);
            break;
        case 0xd2:
        case 0xd3:
            fp_canon();
            break;
        case 0x5d:
            if (case_5d())
                continue;
            break;
        case 0x5e: {
            // fxxx st0,st(i) ; fnstsw ; sahf forms
            p = t->prev;
            if (p->opcode != 0x60 || (t->type.bits != p->type.bits && p->src->kind != KIND_REG)
                || (p->src->kind == KIND_REG && p->src->reg->key != 0x2f) || nxt->opcode != 0x6e) {
                fp_canon();
                break;
            }
            q = nxt->next;
            while (q->opcode == 0xb9)
                q = q->next;
            if (q->opcode != 0xae)
                break;
            l = p->src;
            if (l->kind == KIND_REG && l->reg->kind == 3)
                l = Tuple::MakePhysReg(l->reg->key - 1, t->type);
            t->opcode = 0x5d;
            Tuple::ReplaceSrc(t, t->src->next, l);
            LfFPCanonicalFormSrc(t);
            LfFPCanonicalFormDst(t);
            tmpuse = TupFindUseSym(q, q->dst->sym, &l);
            CCPChangeCC(tmpuse, TupCCReverse[CCPTupCondcode(tmpuse)]);
            Tuple::Remove(p, 0);
            continue;
        }
        case 0x60:
            // shortcut: the fld-after-fst fold needs the pragma state of the current function.
            if (t->src->kind != KIND_REG || t->src->reg->kind != 3)
                break;
            nxt = try_fld_fstp_peep(t);
            continue;
        case 0x5f:
            nxt = try_fxch_peep(t);
            continue;
        case 0x45: case 0x47: case 0x48: case 0x49: case 0x4a:
            case_45();
            break;
        case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f: case 0x50:
            case_4b();
            break;
        default:
            break;
        }
        LoFinalNoopInst(t, pend);
    }
    if (tls_ec38)
        MscVolatileCleanup(f);
}
