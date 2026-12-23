// @ 0x100f0b00 open 72%
// Expanding an intrinsic: most intrinsics become calls into System.Math / System.Threading.Interlocked or the
// CRT, rotates become shifts, and a few are rewritten into other tuples in place.
struct tagFUNC;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple;
struct tagSYM {
    TupleType type;                                // 0x00
    tagSYMBOL *symbol;                             // 0x04
    unsigned char kind;                            // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                  // 0x0c
    tagSYM *field_10;                              // 0x10
    int field_14;                                  // 0x14
    Tuple *def;                                    // 0x18
    int field_1c;                                  // 0x1c
    int number;                                    // 0x20
    int field_24[3];                               // 0x24
    unsigned char align;                           // 0x30
};

class Tuple {
public:
    void *vtable;                                  // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    unsigned char flags;                           // 0x0d
    unsigned char field_e;                         // 0x0e
    unsigned char condition;                       // 0x0f
    TupleType type;                                // 0x10
    int field_14;                                  // 0x14
    Tuple *prev;                                   // 0x18
    unsigned field_1c;                             // 0x1c
    unsigned short line;                           // 0x20
    unsigned short field_22;                       // 0x22
    union { int field_24; tagSYM *sym; };           // 0x24
    union { int field_28; tagSYM *reg; };           // 0x28
    int field_2c;                                  // 0x2c
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    int field_38;                                  // 0x38
    int field_3c;                                  // 0x3c
    int field_40;                                  // 0x40
    int field_44;                                  // 0x44
    unsigned short intrinNum;                      // 0x48
    unsigned short field_4a;                       // 0x4a
};

extern TupleType g_103f99c4, g_103fa118, g_103fa10c, g_103fa128, g_103fa12c, g_103fa130;
extern void *g_1003ac88;

Tuple *__fastcall WvmLowerSrcToTmp(Tuple *, Tuple *);
Tuple *__fastcall Copy(Tuple *, int);
Tuple *__fastcall MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeMbUnary(unsigned, TupleType, Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall MakeTmpReg(TupleType);
void __fastcall Remove(Tuple *);
void __fastcall RemoveDst(Tuple *, Tuple *);
void __fastcall RemoveSrc(Tuple *, Tuple *);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall UnlinkDst(Tuple *, Tuple *);
Tuple *__fastcall UnlinkSrc(Tuple *, Tuple *);
Tuple *__fastcall FindUse(Tuple *, Tuple **);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
Tuple *__fastcall ReplaceSrcMemOpt(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ReplaceDstMemOpt(Tuple *, Tuple *, Tuple *);
int __fastcall MapOpcode(int);
void __fastcall InsertAfter(Tuple *, Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);
void __fastcall assert(const char *, int);
Tuple *__fastcall WvmChangeIntrinToCall(Tuple *, int);
Tuple *__fastcall WvmChangeToInterlocked(Tuple *, const unsigned short *, int, int);
Tuple *__fastcall WvmChangeToSystemMath(Tuple *, const unsigned short *, int, int, int, char *);
Tuple *__fastcall WvmGenerateRotate(Tuple *, Tuple *, Tuple *, int);
void __fastcall WvmReplaceIntrinsic(Tuple *, Tuple *);
void __fastcall WvmPromoteStructTemp(Tuple *, void *);
void *__fastcall WvmGetTypeSigIntrinsic(Tuple *, int);

#define ELEMENT_TYPE_I4 8

Tuple *__fastcall WvmExpandIntrin(tagFUNC *f, Tuple *t)
{
    unsigned short n = t->intrinNum;
    Tuple *leaf;
    Tuple *tmp;
    Tuple *use;
    (void)f;

    switch (n) {
    case 0x96: case 0x97: case 0xac: case 0xad:
        if (t->dst == 0 || t->dst->kind == 0xb)
            return t;
        use = t->src->sym->def;
        WvmLowerSrcToTmp(t->src, use);
        Copy(use->src, 0);
        tmp = MakeUnary(0x510, g_103fa118, t->dst, use->src, InsertAfter, t);
        RemoveDst(t, t->dst);
        if (((1 << tmp->dst->kind) & 6) && tmp->dst->sym->def != 0) {
            tagSYM *s = tmp->dst->sym;
            if (s->base->field_10 == 0)
                s->def = tmp;
            else
                SymSetSyDef(s, tmp);
        }
        if (tmp->dst->next == 0)
            return tmp;
        assert((const char *)0xa38, (int)g_1003ac88);

    case 0xf:   return WvmChangeToSystemMath(t, (const unsigned short *)L"Abs", 1, 0, 4, "int32");
    case 0x11:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Abs", 1, 1, 8, "float64");
    case 0x32f: return WvmChangeToSystemMath(t, (const unsigned short *)L"Abs", 1, 0, 8, "int64");
    case 0x5d:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Sqrt", 1, 1, 8, 0);
    case 0x61:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Exp", 1, 1, 8, 0);
    case 0x65:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Log", 1, 1, 8, 0);
    case 0x69:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Log10", 1, 1, 8, 0);
    case 0x6b:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Sin", 1, 1, 8, 0);
    case 0x6f:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Cos", 1, 1, 8, 0);
    case 0x73:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Tan", 1, 1, 8, 0);
    case 0x7f:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Asin", 1, 1, 8, 0);
    case 0x81:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Acos", 1, 1, 8, 0);
    case 0x83:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Atan", 1, 1, 8, 0);
    case 0x85:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Atan2", 2, 1, 8, 0);
    case 0xae:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Pow", 2, 1, 8, 0);
    case 0xc3:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Ceiling", 1, 1, 8, 0);
    case 0xc4:  return WvmChangeToSystemMath(t, (const unsigned short *)L"Floor", 1, 1, 8, 0);

    case 0x11b: case 0xe2:
        return WvmChangeToInterlocked(t, (const unsigned short *)L"Increment", 1, ELEMENT_TYPE_I4);
    case 0xe3: case 0x11c:
        return WvmChangeToInterlocked(t, (const unsigned short *)L"Decrement", 1, ELEMENT_TYPE_I4);
    case 0xe4: case 0x11d:
        return WvmChangeToInterlocked(t, (const unsigned short *)L"Exchange", 2, ELEMENT_TYPE_I4);
    case 0x13f:
        return WvmChangeToInterlocked(t, (const unsigned short *)L"CompareExchange", 3, ELEMENT_TYPE_I4);

    case 0x10: case 0x17: case 0x60: case 100: case 0x68: case 0x6a: case 0x6e: case 0x72: case 0x7e:
    case 0x80: case 0x82: case 0x84: case 0x86: case 0x88: case 0x8a: case 0xa3: case 0xa4: case 0xa5:
    case 0xa6: case 0xa7: case 0xa8: case 0xa9: case 0xaa: case 0xaf: case 0xb0: case 0xe0: case 0xe1:
    case 0xe6: case 0xe7: case 0xe8: case 0x34b: case 0x150: case 0x34c: case 0x34d: case 0x34e: case 0x34f:
        return WvmChangeIntrinToCall(t, 0);
    case 0x87: case 0x89: case 0x8b:
        return WvmChangeIntrinToCall(t, 0);

    case 0x18: case 0xd8: case 0xdc: case 0xdd: case 0xe9: case 0xea: case 0xeb: case 0xec: case 0xed:
    case 0x17b: case 0x17e: case 0x21a: case 0x21c: case 0x21e: case 0x21f: case 0x221:
    case 0x608: case 0x610: case 0x689: case 0x6b0: case 0x6dc: case 0x6e5: case 0x6e6: case 0x6ed:
    case 0x6ee: case 0x6ef: case 0x6f0: case 0x6f1: case 0x6f7: case 0x6f8: case 0x6fc:
    case 0x340: case 0x535:
        return t;

    case 0x9f: case 0xa1: case 0x32d: case 0x5f7: case 0x5f8:           // rotate left
        leaf = t->src;
        tmp = WvmGenerateRotate(leaf, leaf->next, t, 0);
        WvmReplaceIntrinsic(t, tmp);
        return tmp;
    case 0xa0: case 0xa2: case 0x32e: case 0x5f5: case 0x5f6:           // rotate right
        leaf = t->src;
        tmp = WvmGenerateRotate(leaf, leaf->next, t, 1);
        WvmReplaceIntrinsic(t, tmp);
        return tmp;

    case 0x17a: case 0x17c: case 0x21b: case 0x21d:
        leaf = t->dst;
        if (leaf != 0) {
            if (((1 << leaf->kind) & 6) && leaf->sym->def != 0) {
                Tuple *u = FindUse(leaf->sym->def, &use);
                if (u->opcode == 0x510 || u->opcode == 0x525)
                    leaf = u->dst;
            }
            if (((1 << leaf->kind) & 6) && leaf->sym->kind == 3 && leaf->sym->def == 0)
                WvmPromoteStructTemp(leaf, WvmGetTypeSigIntrinsic(t, 0));
        }
        return t;

    case 0x218: case 0x219: case 0x5f9:
        Remove(t);
        return 0;

    case 0x5fd: case 0x6f9: {
        // call through a function pointer made from a ldftn: peel the pointer argument off
        Tuple *a = t->src;
        Tuple *last = a;
        Tuple *p;
        Tuple *ft;
        Tuple *r;
        for (p = a->next; p != 0 && p->kind != 0xb; p = p->next)
            last = p;
        ft = last->sym->def->src->next;
        UnlinkSrc(last->sym->def, last->sym->def->src);
        Remove(last->sym->def);
        r = WvmChangeIntrinToCall(t, 0);
        r->field_3c = (int)ft;
        return r;
    }

    case 0x6e7:
        tmp = WvmGenerateRotate(t->src, t->src->next, t, 0);
        WvmReplaceIntrinsic(t, tmp);
        return tmp;

    case 0x6ec: {
        Tuple *u = FindUse(t->dst->sym->def, &use);
        if (((use->field_1c & 0x80) == 0 || u->opcode == 0x525) && (u->type.bits & 0xf000) != 0x7000)
            t->intrinNum = 0x6ed;
        if ((u->type.bits & 0xf000) != 0x7000) {
            unsigned ty = t->src->sym->type.bits;
            unsigned cls = (ty >> 12) & 0x1f;
            if ((cls == 6 || cls == 7) && u->type.bits != ty)
                t->intrinNum = 0x6ed;
        }
        return t;
    }

    case 0x6f2:
        if (t->dst == 0)
            return t;
        if (((1 << t->dst->kind) & 6) && t->dst->sym->def != 0)
            return t;
        assert((const char *)0x9d6, (int)g_1003ac88);

    case 0x6f3: case 0x6f4: {
        Tuple *def = t->src->sym->def;
        Tuple *arg = def->src;
        if (((1 << arg->kind) & 6) == 0 || arg->sym->def == 0) {
            Tuple *p;
            for (p = def->prev; p != 0; p = p->prev) {
                if ((p->flags & 1) && p->dst != 0 && p->dst->kind == 1 && p->dst->sym == arg->sym)
                    break;
            }
            tmp = MakeTmpReg(t->type);
            tmp->sym->def = p;
            ReplaceDst(p, p->dst, tmp);
            ReplaceSrc(def, def->src, tmp);
        }
        return t;
    }

    case 0x6fa: {
        Tuple *d = t->dst;
        Tuple *def;
        Tuple *src0;
        if (d == 0 || d->kind == 0xb)
            return t;
        def = t->src->sym->def;
        src0 = def->src;
        if (((1 << d->kind) & 6) == 0 || d->sym->def == 0) {
            if (d->type.BaseType() == 6 || d->type.BaseType() == 7)
                MakeMbUnary(0x525, d->type, d, src0, MakeIntConst(g_103fa10c, (int)(d->type.bits & 0xfff)),
                            InsertBefore, t);
            else
                MakeUnary(0x510, d->type, d, src0, InsertBefore, t);
        } else {
            Tuple *u = FindUse(d, &use);
            if ((use->field_1c & 0x80) == 0 || src0->kind != 1) {
                ReplaceSrcMemOpt(u, use, src0);
            } else {
                UnlinkDst(def, def->dst);
                u = MakeUnary(0x510, d->type, d, src0, InsertBefore, t);
                if (d->sym->base->field_10 == 0)
                    d->sym->def = u;
                else
                    SymSetSyDef(d->sym, u);
            }
        }
        Remove(t->src->sym->def);
        Remove(t);
        return 0;
    }

    case 0x6fb: {
        Tuple *def = t->src->next->sym->def;
        Tuple *use2 = t->src->sym->def;
        ReplaceDstMemOpt(use2, use2->dst, def->src);
        Remove(def);
        Remove(t);
        use2->opcode = (use2->opcode != 0x524) ? 0x510 : 0x525;
        return 0;
    }
    }
    assert((const char *)0xbc9, (int)g_1003ac88);
    return 0;
}
