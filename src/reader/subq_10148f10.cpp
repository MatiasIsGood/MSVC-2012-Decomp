// @ 0x10148f10 open 26% inline: the original is 3511 bytes because it inlines RdrTopStackMerge, type_aryth, RdrAppendTuple, RdrCheckBasedComp and the MakeTmp* tuple makers (operator new -> getmem); this attempt reproduces the 2005 RdrBinaryOp logic with the 2012 helper calls and only part of that inlining
// reader.obj: lower a binary MSIL operator on the reader's tuple stack.

struct tagSYMBOL;
struct tagMOD;
class Tuple;
struct tagSYM;
extern int tls_index;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType() {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    Tuple *head;                                    // 0x04
    Tuple *tail;                                    // 0x08
    int field_c;                                    // 0x0c
    Tuple *list;                                    // 0x10
    tagTUPSTACK *prelist;                            // 0x14
    tagTUPSTACK *postlist;                           // 0x18
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    int field_14;                                   // 0x14
    Tuple *def;                                     // 0x18
    int field_1c;                                   // 0x1c
    unsigned key;                                   // 0x20
    unsigned size;                                  // 0x24
    unsigned offset;                                // 0x28
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    unsigned short intrinNum;                       // 0x48
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Free(Tuple *);
    static void FreeList(Tuple *);
    static void Unlink(Tuple *);
    static Tuple *Copy(Tuple *, int);
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *FixIval(__int64, TupleType);
    static Tuple *GetListTail(Tuple *);
};

extern __declspec(thread) tagTUPSTACK *tls_108e8;
extern TupleType g_103ea4cc, g_103ea4bc, g_103ea4b0, g_103ea4b4;
extern TupleType g_103f3870;
extern int FWvm_flag, RdrAddrBased;

extern char *getmem(unsigned, unsigned);
extern void *memset(void *, int, unsigned);
extern void __fastcall SymAlloc(int);
extern Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
extern TupleType __fastcall type_aryth(TupleType, TupleType);
extern Tuple *__fastcall RdrAddCvts(Tuple **, TupleType, Tuple **);
extern void __fastcall RdrCheckLongAddrAux(Tuple *, int);
extern void __fastcall RdrCheckBasedComp(Tuple *, Tuple *, int);
extern void __fastcall RdrAppendTuple(tagTUPSTACK *, Tuple *);
extern unsigned long __fastcall MapOpcode(unsigned long);
extern int __fastcall FPMOperationIsAllowed(int);
extern unsigned char __fastcall EquivType(const void *, const void *);
extern __int64 __fastcall aullshr(unsigned char, unsigned __int64);
extern void __fastcall SduRemoveNoEffect(tagSYM *, int);

static void RdrTopStackMergeInline(tagTUPSTACK **pstk, Tuple **pa, Tuple **pb, int keepList)
{
    Tuple *tail, *fl;
    tagTUPSTACK *pre, *old;
    Tuple *oldHead, *l;

    if (keepList == 0)
        *pb = RdrTopStackDst(*pstk, 0, g_103ea4cc);
    tagTUPSTACK *s = *pstk;
    tail = s->tail;
    fl = (Tuple *)s->prelist;
    s->prelist = 0;
    pre = s->postlist;
    s->postlist = 0;
    old = *pstk;
    oldHead = old->head->next;
    if (oldHead != 0)
        oldHead->prev = 0;
    *pstk = old->next;
    if (old->list != 0)
        Tuple::FreeList(old->list);
    old->head->next = 0;
    old->tail = old->head;
    old->next = tls_108e8;
    tls_108e8 = old;
    if (keepList == 0)
        *pa = RdrTopStackDst(*pstk, 0, g_103ea4cc);
    if ((*pstk)->prelist == 0) {
        (*pstk)->prelist = (tagTUPSTACK *)fl;
    } else if (fl != 0) {
        for (l = (Tuple *)(*pstk)->prelist; l->next != 0; l = l->next) {}
        l->next = fl;
    }
    if (pre != 0) {
        tagTUPSTACK *p = (*pstk)->postlist;
        (*pstk)->postlist = pre;
        if (p != 0) {
            tagTUPSTACK *last = pre;
            tagTUPSTACK *nx;
            while ((nx = last->next) != 0)
                last = nx;
            last->next = p;
        }
    }
    if (oldHead != 0) {
        Tuple *at = (*pstk)->tail;
        Tuple::InsertAfter(at, oldHead);
        (*pstk)->tail = tail;
    }
}

static TupleType TypeArythInline(TupleType a, TupleType b)
{
    unsigned ca = a.BaseType();
    unsigned cb = b.BaseType();

    if (ca == 3 || ca == 4) {
        if (cb == 3 || cb == 4) {
            if ((b.bits & 0xfff) < (a.bits & 0xfff)) {
                TupleType r;
                r.bits = (a.bits & 0xfff) | 0x1000;
                return r;
            }
            a.bits = (b.bits & 0xfff) | 0x1000;
        }
    } else {
        if (cb == 3 || cb == 4)
            return b;
        if (a.bits != b.bits) {
            if (ca != 5) {
                if (cb != 5) {
                    unsigned sa = a.bits & 0xfff, sb = b.bits & 0xfff;
                    if (sb < sa)
                        return a;
                    if (sb <= sa) {
                        if (ca == 2)
                            return a;
                    }
                }
                return b;
            }
            if (cb == 5 && (a.bits & 0xfff) < (b.bits & 0xfff))
                return b;
        }
    }
    return a;
}

static void RdrAppendTupleInline(tagTUPSTACK *s, Tuple *t)
{
    Tuple *a = s->tail;
    Tuple *n = a->next;
    Tuple *p;
    Tuple *last = t;
    a->next = t;
    t->prev = a;
    if (n) {
        for (p = t->next; p; p = p->next)
            last = p;
        last->next = n;
        n->prev = last;
    }
    s->tail = t;
}

static void RdrCheckBasedCompInline(Tuple *a, Tuple *b, int skipTypes)
{
    if (a->kind == 7)
        RdrCheckLongAddrAux(b, 0);
    if (b->kind == 7)
        RdrCheckLongAddrAux(a, 0);
    if (skipTypes == 0) {
        if (((1 << a->type.BaseType()) & 0x1e) != 0 &&
            a->type.BaseType() != 3 && a->type.BaseType() != 4)
            RdrCheckLongAddrAux(b, 0);
        if (((1 << b->type.BaseType()) & 0x1e) != 0 &&
            b->type.BaseType() != 3 && b->type.BaseType() != 4)
            RdrCheckLongAddrAux(a, 0);
    }
}

void __fastcall RdrBinaryOp(tagTUPSTACK **pstk, unsigned long opcode, int flag)
{
    Tuple *a;
    Tuple *b;
    TupleType ty;
    int bothPtr = 0;
    tagTUPSTACK *s;
    Tuple *t;

    RdrTopStackMergeInline(pstk, &a, &b, 0);
    s = *pstk;
    if (opcode == 0x537 || opcode == 0x530) {
        ty = a->type;
        if (FWvm_flag == 0) {
            TupleType bt = b->type;
            if ((bt.bits & 0xfff) <= 4) {
                if ((ty.bits & 0xfff) > 4)
                    RdrAddCvts((Tuple **)&b, (bt.bits & 0xf000) != 0x2000 ? g_103ea4b0 : g_103ea4b4, (Tuple **)&s->tail);
                else
                    RdrAddCvts((Tuple **)&b, ty, (Tuple **)&s->tail);
            } else {
                RdrAddCvts((Tuple **)&b, (bt.bits & 0xf000) != 0x2000 ? g_103ea4b0 : g_103ea4b4, (Tuple **)&s->tail);
            }
        } else {
            TupleType bt = b->type;
            if ((bt.bits & 0xfff) > 4)
                RdrAddCvts((Tuple **)&b, (bt.bits & 0xf000) != 0x2000 ? g_103ea4b0 : g_103ea4b4, (Tuple **)&s->tail);
        }
        RdrAddCvts((Tuple **)&a, ty, (Tuple **)&s->tail);
    } else {
        ty = TypeArythInline(a->type, b->type);
        bothPtr = (a->type.BaseType() == 3 || a->type.BaseType() == 4) &&
                  (b->type.BaseType() == 3 || b->type.BaseType() == 4);
        if (opcode == 0x53d && (ty.BaseType() == 3 || ty.BaseType() == 4 || bothPtr))
            ty.bits = (ty.bits & 0xfff) | 0x2000;
        RdrAddCvts((Tuple **)&a, ty, (Tuple **)&s->tail);
        RdrAddCvts((Tuple **)&b, ty, (Tuple **)&s->tail);
    }
    if (a->kind == 7) {
        switch (opcode) {
        case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53b: case 0x53c:
            if (RdrAddrBased == 0) {
                t = a;
                a = b;
                b = t;
            }
        }
    }
    if (b->kind == 7 && RdrAddrBased == 0) {
        int ident = 0;
        switch (opcode) {
        case 0x52c:
            while (((1 << a->kind) & 6) && a->sym->def != 0 && a->sym->def->opcode == 0x52c &&
                   a->sym->def->src->kind == 7) {
                Tuple *d = a->sym->def;
                if ((a->operandFlags & 0x10) == 0)
                    Tuple::Free(a);
                a = Tuple::Copy(d->src, 0);
                b->field_28 += d->src->field_28;
                b->field_28 = (int)Tuple::FixIval(*(__int64 *)&b->field_28, ty);
                if (a->type.bits != ty.bits)
                    a->type = ty;
                if (s->tail == d)
                    s->tail = d->prev;
                Tuple::Unlink(d);
                Tuple::Free(d);
            }
            // fall through
        case 0x52d: case 0x537: case 0x530:
            ident = (b->field_28 == 0);
            break;
        case 0x52e: case 0x534:
            ident = (b->field_28 == 1);
            break;
        case 0x531:
            ident = (b->field_28 == (int)((unsigned __int64)-1 >> (64 - (ty.bits & 0xfff) * 8)) || 0);
            break;
        case 0x532:
            if (b->field_28 == 0)
                ident = 1;
            break;
        }
        if (ident) {
            if ((b->operandFlags & 0x10) == 0)
                Tuple::Free(b);
            if (a->operandFlags & 0x10)
                a = Tuple::Copy(a, 0);
            RdrAppendTupleInline(s, a);
            s->field_c |= 0x80;
            return;
        }
    }
    if (opcode != 0x53d) {
        s->tail = Tuple::MakeTmpBinary(opcode, ty, a, b, Tuple::InsertListAfter, s->tail);
        return;
    }
    t = Tuple::MakeTmpCompare(0x53d, ty, a, b, Tuple::InsertListAfter, s->tail);
    RdrCheckBasedCompInline(a, b, 0);
    s->tail = t;
}
