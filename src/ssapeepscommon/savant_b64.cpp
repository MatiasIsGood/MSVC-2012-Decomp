// Late SSA peepholes: the fold of a shift, and the two pattern tests they share.
//
// The layouts are read off 17.00.61030. A thread-local name states its offset
// in the thread's block (AGENTS.md, "How names are checked").

class Tuple;

enum TyBaseType { TY_BASE_DEFAULT = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                  // 0x00
    TupleType() {}
    TupleType(TyBaseType base, unsigned short type, TyFEAlign align) { Init(base, type, align); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *base;                   // 0x0c
    char field_10[0x10];            // 0x10
    unsigned number;                // 0x20
};

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    union { Tuple *prev; Tuple *udLink; };          // 0x18
    union { void *block; unsigned flags_1c; };      // 0x1c
    unsigned field_20;              // 0x20
    union { void *field_24; Tuple *symTuple; };     // 0x24
    union {
        struct { union { tagSYM *reg; int field_28; }; int field_2c; }; // 0x28
        __int64 value;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *__fastcall FindMemRef(Tuple *, Tuple *, Tuple **);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static __int64 __fastcall FixIval(__int64, TupleType);
    void __fastcall set_ssa_DefNo(unsigned);
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) int *tls_114c4;
extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) char *tls_850;

extern const unsigned long RegAttrib[];

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
int __fastcall PpSsaNotUseCarryOverflow(Tuple *, Tuple *, int);
unsigned char __fastcall CCPTupCondcode(Tuple *);
Tuple *__fastcall ItfUseInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
tagSYM *__fastcall RegGetSubRegIfCan(tagSYM *, int, int);

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
__forceinline int Reg12Mask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int Reg56Mask(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1019c6d0 open 85% regalloc: the original keeps the mask, the def-use index and the use tuple in the frame across calls where this build keeps them in registers
int __fastcall PpSsaFoldShl(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (dst->reg->base != src->reg->base)
        return 0;
    Tuple *shift = src->next;
    unsigned char shiftKind = shift->kind;
    if (shiftKind != 7)
        return 0;
    int amount = src->next->field_28;
    if (amount != 4 && (unsigned __int64)amount > 3)
        return 0;

    Tuple *interf = Tuple::FindDstRegInterf(t, (tagSYM *)(tls_113f4 + 0x89e4));
    if (tls_114cc[interf->field_14 >> 2].count != 0)
        return 0;

    unsigned dstIdx = dst->field_14 >> 2;
    unsigned short mask = 0xfff;
    unsigned i = 0;
    unsigned short ttype = t->type.bits & mask;
    while (i < tls_114cc[dstIdx].count) {
        Tuple *name = *(Tuple **)tls_114cc[dstIdx].list[i].sym;
        Tuple *use = tls_114cc[dstIdx].list[i].use;
        if (((unsigned short)name->type.bits & mask) > ttype)
            return 0;
        if (!(name->flags_1c & 0x80))
            return 0;
        Tuple *head;
        Tuple *mem = Tuple::FindMemRef(use, name, &head);
        Tuple *mdst = mem->dst;
        if (mdst) {
            if (mem->flags_1c & 0xf)
                return 0;
        }
        if (amount == 4) {
            if (!mdst)
                return 0;
        }
        Tuple *msrc = mem->src;
        if (msrc && mdst && msrc->udLink == mdst->udLink)
            return 0;
        Tuple *udst = use->dst;
        if (udst && udst->next) {
            Tuple *n = udst->next;
            if (Reg12Mask(n->kind) && ((Tuple *)n->field_24)->prev)
                return 0;
        }
        i++;
    }

    Tuple *srcDef = src->udLink;
    unsigned j = 0;
    while (j < tls_114cc[dstIdx].count) {
        Tuple *name = *(Tuple **)tls_114cc[dstIdx].list[j].sym;
        Tuple *use = tls_114cc[dstIdx].list[j].use;
        if (amount != 4)
            SsaRemoveAllUses(use);
        {
            Tuple *p = use->dst;
            int pass = 0;
            for (;;) {
                while (p && !Reg56Mask(p->kind))
                    p = p->next;
                if (p || pass++)
                    break;
                p = use->src;
            }
            if (p) {
                unsigned block = p->flags_1c;
                if ((block & 0xf) == 0) {
                    Tuple *psrc = p->src;
                    Tuple *pdst = p->dst;
                    if ((psrc && psrc->udLink == dst) || (pdst && pdst->udLink == dst)) {
                        switch (p->opcode) {
                        case 0x4fe:
                            p->src = 0;
                            p->dst = psrc;
                            p->opcode = MapOpcode(0x501);
                            break;
                        case 0x4ff:
                            if (psrc->udLink == dst) {
                                p->src = pdst;
                                p->dst = psrc;
                            }
                            break;
                        }
                        if (amount == 4) {
                            p->flags_1c = (block & ~0xcu) | 3;
                        } else {
                            p->flags_1c = (block & ~0xfu) | (amount & 0xf);
                            Tuple *r = Tuple::ReplaceSrc(use, p->dst, srcDef);
                            unsigned short rtype = (unsigned short)r->type.bits;
                            unsigned short otype = (unsigned short)pdst->type.bits;
                            if ((mask & (rtype ^ otype)) != 0) {
                                TupleType ty;
                                ty.bits = otype;
                                Tuple *leaf = Tuple::ChangeLeafType(r, ty);
                                unsigned sub = (otype & mask) << 3;
                                tagSYM *rsym = leaf->reg;
                                leaf->reg = RegGetSubReg((tagSYM *)(tls_113f4 + rsym->base->number * 0x64), sub, 0);
                                leaf->field_14 &= ~3u;
                                leaf->set_ssa_DefNo(0);
                                leaf->udLink = srcDef;
                                r = leaf;
                            }

                        }
                    }
                }
            }
            if (amount != 4)
                SsaAddAllUses(use);
            if (tls_114cc[dstIdx].list[j].sym == name)
                j++;
        }
    }

    if (amount != 4) {
        Tuple *next = t->next;
        PpSsaTupRemove(t);
        *out = next->udLink;
        return 1;
    }
    t->opcode = MapOpcode(3);
    SsaRemoveAllUses(t);
    Tuple::ReplaceSrc(t, t->src->next, t->src);
    SsaAddAllUses(t);
    *out = t;
    return 1;
}

// @ 0x1007ff90 open 79% regalloc: the original reloads t, src and the flag from the frame around calls and builds its switch tree differently
int __fastcall PpSsaTest(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;

    Tuple *src = t->src;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    Tuple *second = src->next;
    if (second->kind != 1 || !second->reg || second->reg->kind != 1)
        return 0;
    if (src->reg->number != second->reg->number)
        return 0;

    unsigned char kind = src->kind;
    if (!Reg12Mask(kind) && !Reg56Mask(kind))
        return 0;
    if (kind == 1 && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4))
        return 0;
    if (!src->prev)
        return 0;

    Tuple *dst = t->dst;
    unsigned idx = dst->field_14 >> 2;
    if (tls_114cc[idx].count != 1)
        return 0;
    Tuple *use = tls_114cc[idx].list[0].use;
    if (!use->next)
        return 0;

    Tuple *prev = 0;
    Tuple *def = PpSsaFindDef(src, &prev);
    if (!def)
        return 0;

    int flag = 0;
    int carry = flag;
    if (def->opcode == 0x75 || def->opcode == 0xf7) {
        Tuple *def2 = 0;
        if (PpSsaFindDef(def->src, &def2)) {
            unsigned op = def2->opcode;
            if (op == 0x11f || op == 0x123 || op == 0x124 || op == 0x126 || op == 0x2b2)
                carry = 1;
        }
    }
    if (!PpSsaNotUseCarryOverflow(src, dst, carry))
        return 0;

    unsigned char cc = CCPTupCondcode(use);
    flag = cc == 1 || cc == 2;

    unsigned mask = 0xfff;
    unsigned short ttype = t->type.bits & mask;
    int t2c = t->field_2c;
    int path = 0;
    for (;;) {
        if (def->field_2c != t2c)
            return 0;
        unsigned short dtype = (unsigned short)def->type.bits & mask;
        if (dtype != ttype) {
            if ((int)dtype <= (int)ttype || !flag)
                return 0;
            if (*(unsigned short *)(tls_850 + 0x35c) != 1)
                return 0;
            if (def->opcode != 0x28a)
                return 0;
            Tuple *opsrc = def->src;
            if (opsrc->next->kind != 7)
                return 0;
            __int64 amount = opsrc->next->value;
            if ((__int64)(ttype << 3) + amount != (__int64)(dtype << 3))
                return 0;
            ttype = dtype;
        }
        unsigned op = def->opcode;
        switch (op) {
        case 0x13b:
            def = PpSsaFindDef(def->src, &prev);
            if (!def)
                return 0;
            continue;
        case 0x15b:
        case 0x15c:
        case 0x15d:
            ttype = (unsigned short)def->src->type.bits & mask;
            def = PpSsaFindDef(def->src, &prev);
            if (!def)
                return 0;
            continue;
        case 0x160:
        case 0x161:
        case 0x162:
            if (flag) {
                ttype = (unsigned short)def->src->type.bits & mask;
                def = PpSsaFindDef(def->src, &prev);
                if (!def)
                    return 0;
                continue;
            }
            break;
        }
        switch (def->opcode) {
        case 0x16d: case 3: case 0xa: case 0x75: case 0xf7:
        case 0x169: case 0x29e: case 0x2b5:
            path = 1;
            break;
        case 0x21a: case 0x288: case 0x28a:
            path = 2;
            break;
        default:
            return 0;
        }
        break;
    }

    if (path == 2) {
        Tuple *opsrc = def->src;
        Tuple *c = opsrc->next;
        if (c->kind != 7)
            return 0;
        int amount = opsrc->next->field_28;
        int high = opsrc->next->field_2c;
        if (amount <= 0)
            return 0;
        if (amount >= (int)(ttype << 3))
            return 0;
        if (amount != 1 && *(unsigned short *)(tls_850 + 0x35c) != 1)
            return 0;
    }

    // L2d0
    bool doWalk = false;
    if (def->src->next && Reg56Mask(def->src->next->kind)) {
        doWalk = true;
    } else if (ItfUseInRange(def->next, src->prev, prev)) {
        doWalk = true;
    } else if (def->src->next && !PpSsaDefInRange(def->next, src->prev, def->src->next)) {
        doWalk = false;
    } else {
        doWalk = true;
    }

    Tuple *victim = 0;
    if (!doWalk) {
        Tuple *interf = Tuple::FindDstRegInterf(def, (tagSYM *)(tls_113f4 + 0x89e4));
        if (tls_114cc[interf->field_14 >> 2].count != 0) {
            doWalk = true;
        } else {
            Tuple::MoveBefore(src, def);
            victim = src;
        }
    }

    if (doWalk) {
        Tuple *end = src->prev->next;
        Tuple *next = 0;
        for (Tuple *p = def->next; p != end; p = next) {
            next = p->next;
            if (!(p->flags & 1))
                continue;
            if (!Tuple::FindDstRegInterf(p, (tagSYM *)(tls_113f4 + 0x89e4)))
                continue;
            if (p->opcode != 0x2b5)
                return 0;
            Tuple *ps = p->src;
            if (ps->kind != 1 || !ps->reg || ps->reg->kind != 1)
                return 0;
            Tuple *pn = ps->next;
            if (pn->kind != 1 || !pn->reg || pn->reg->kind != 1)
                return 0;
            if (ps->reg->number != pn->reg->number)
                return 0;
            Tuple *interf = Tuple::FindDstRegInterf(def, (tagSYM *)(tls_113f4 + 0x89e4));
            if (tls_114cc[interf->field_14 >> 2].count != 0)
                return 0;
            if (ItfUseOrDefInRange(def, p->udLink, p->dst))
                return 0;
            if (ItfUseOrDefInRange(next, t->udLink, p->dst))
                return 0;
            Tuple::MoveBefore(def, p);
        }
        victim = t;
    }

    Tuple *i2 = Tuple::FindDstRegInterf(def, (tagSYM *)(tls_113f4 + 0x89e4));
    if (tls_114cc[i2->field_14 >> 2].count != 0)
        return 0;
    Tuple *f3 = Tuple::FindDstRegInterf(victim, (tagSYM *)(tls_113f4 + 0x89e4));
    PpSsaTupReplaceSpecificDst(def, i2, f3);
    *out = victim->next;
    PpSsaTupRemove(victim);
    return 1;
}

// @ 0x1007ec40 open 82% regalloc: the original builds the TupleType in the outgoing argument slot and reloads its locals around calls
int __fastcall PpSsaCmp(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *second = src->next;
    unsigned char kind = src->kind;
    int one = 1;
    Tuple *def = 0;
    Tuple *def2 = 0;
    int flag = 0;
    Tuple *prev = 0;
    unsigned type = 0;

    if (kind != 7) {
        if (kind != 1)
            return 0;
        if (!src->reg || src->reg->kind != kind)
            return 0;
        def = PpSsaFindDef(src, &prev);
        if (!def)
            return 0;
        if (def->field_2c != t->field_2c)
            return 0;
        if (tls_114c4[def->field_14 >> 2] != one)
            return 0;
        {
            unsigned op = def->opcode;
            if (op < 0x15b)
                return 0;
            if (op > 0x15d) {
                if (op - 0x160 > 2)
                    return 0;
                flag = one;
            }
        }
    }

    {
        unsigned char k2 = second->kind;
        if (k2 != 7) {
            if (k2 != kind)
                return 0;
            if (!second->reg || second->reg->kind != kind)
                return 0;
            def2 = PpSsaFindDef(second, &prev);
            if (!def2)
                return 0;
            if (def2->field_2c != t->field_2c)
                return 0;
            if (tls_114c4[def2->field_14 >> 2] != one)
                return 0;
            unsigned op = def2->opcode;
            if (op < 0x15b)
                return 0;
            if (op <= 0x15d) {
                flag = 0;
            } else {
                if (op - 0x160 > 2)
                    return 0;
                flag = one;
            }
        }
    }

    prev = 0;
    if (def) {
        if (def2) {
            if (def->opcode != def2->opcode)
                return 0;
            Tuple *d1 = def->src;
            Tuple *d2 = def2->src;
            if (((d1->type.bits ^ d2->type.bits) & 0xfff) != 0)
                return 0;
            if (!(d1->kind == 1 || d2->kind == (unsigned char)one))
                prev = (Tuple *)one;
            if (PpSsaDefInRange(def->next, t->udLink, def->src))
                return 0;
            type = def->src->type.bits;
        } else {
            if (PpSsaDefInRange(def->next, t->udLink, def->src))
                return 0;
            type = def->src->type.bits;
        }
    }
    if (def2) {
        if (PpSsaDefInRange(def2->next, t->udLink, def2->src))
            return 0;
        type = def2->src->type.bits;
    }

    if (((unsigned short)type & 0xfff) > ((unsigned short)t->type.bits & 0xfff))
        type = t->type.bits;

    {
        Tuple *d = t->dst;
        unsigned idx = d->field_14 >> 2;
        if (tls_114cc[idx].count != 1)
            return 0;
        Tuple *use = tls_114cc[idx].list[0].use;
        unsigned char cc = CCPTupCondcode(use);
        if (cc == 0)
            return 0;
        if (cc > 2) {
            if (cc <= 6) {
                if (flag)
                    return 0;
            } else if (cc <= 0xa) {
                if (!flag)
                    return 0;
            } else {
                return 0;
            }
        }
    }

    if (src->kind == 7) {
        int low = src->field_28;
        int high = src->field_2c;
        TupleType ty((TyBaseType)((def != 0) + 1), (unsigned short)(type & 0xfff), (TyFEAlign)0xfff);
        __int64 v = Tuple::FixIval(src->value, ty);
        if (low != (int)v || high != (int)(v >> 32))
            return 0;
    }
    if (second->kind == 7) {
        int low = second->field_28;
        int high = second->field_2c;
        TupleType ty((TyBaseType)((flag != 0) + 1), (unsigned short)(type & 0xfff), (TyFEAlign)0xfff);
        __int64 v = Tuple::FixIval(second->value, ty);
        if (low != (int)v || high != (int)(v >> 32))
            return 0;
    }

    if (prev) {
        if (!RegGetSubRegIfCan(src->reg, (int)(type & 0xfff), 0))
            return 0;
        if (!RegGetSubRegIfCan(src->next->reg, (int)(type & 0xfff), 0))
            return 0;
    }

    t->type.bits = type;
    src->type.bits = type;
    second->type.bits = type;
    if (!def) {
        TupleType ty;
        ty.bits = type;
        __int64 v = Tuple::FixIval(src->value, ty);
        src->field_28 = (int)v;
        src->field_2c = (int)(v >> 32);
    } else if (prev) {
        Tuple *dd = def->dst;
        def->type.bits = type;
        dd->type.bits = type;
        tagSYM *r = RegGetSubReg((tagSYM *)(tls_113f4 + dd->reg->base->number * 0x64),
                                (int)((type & 0xfff) << 3), 0);
        dd->reg = r;
        src->reg = r;
        def->opcode = MapOpcode(0x13b);
    } else {
        PpSsaTupReplaceSrc(t, src, def->src);
        PpSsaTupRemove(def);
    }

    if (def2) {
        if (!prev) {
            PpSsaTupReplaceSrc(t, second, def2->src);
            PpSsaTupRemove(def2);
        } else {
            Tuple *dd = def2->dst;
            def2->type.bits = type;
            dd->type.bits = type;
            tagSYM *r = RegGetSubReg((tagSYM *)(tls_113f4 + dd->reg->base->number * 0x64),
                                    (int)((type & 0xfff) << 3), 0);
            dd->reg = r;
            second->reg = r;
            def2->opcode = MapOpcode(0x13b);
        }
    } else {
        TupleType ty;
        ty.bits = type;
        __int64 v = Tuple::FixIval(second->value, ty);
        second->field_28 = (int)v;
        second->field_2c = (int)(v >> 32);
    }

    *out = t;
    return 1;
}
