// @ 0x100601e0 open 74% regalloc: adapted from the 2005 source; opcode values (0x53d CMP, 0x552 SWITCH, 0x510 ASSIGN), leaf/TK constants and the 64-bit case values are from the listing, several fields are guesses
// globdf.obj: GdfInsertArtificialAssign. x == K on one arm of a CMP+branch, a
// SWITCH case, or an assume: make an assign of K to x at the head of the arm
// that holds. Adapted from the 2005 source; 2012 opcodes and fields from the listing.

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[0x14];
    struct tagSSR *ssr;             // 0x14
    char field_18[8];
    struct tagSYM *def;             // 0x20
    char field_24[0x10];
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    int field_14;
    union { Tuple *prev; __int64 iconValue; };     // 0x18
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; int field_24; };          // 0x24
    union { tagSYM *reg; int field_28; };          // 0x28
    union { int field_2c; Tuple *parameters; };    // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *Copy(Tuple *, int);
    static int CmpLeafs(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
typedef Tuple TUPLE;

struct tagSSR {
    char field_0[0x14];
    unsigned attr;                  // 0x14
};

struct tagLABEL {
    char field_0[0x18];
    Tuple *tuple;                   // 0x18
};

struct tagBLOCK_N {
    tagBLOCK_N *next;               // 0x00
    struct tagBLOCK *block;         // 0x04
    char field_8[4];
    struct tagBLOCK_N *succs;       // 0x0c
    struct tagBLOCK_N *next_succ;   // 0x10
    struct tagBLOCK_N *preds;       // 0x14
    struct tagBLOCK_N *next_pred;   // 0x18
};
struct tagBLOCK {
    tagBLOCK_N n;                   // 0x00
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};
struct tagFUNC {
    char field_0[8];
    unsigned flags2;                // 0x08
    char field_c[0x3c];
    int baseLine;                   // 0x48
};

extern int Wvm_flag;
extern int FWvmSafe;
extern int LineOffset;
extern int LineNumber;
extern int ModuleFlags454;
extern void *GoptGlobalRefs;

void WvmInsertMPtrInit(tagFUNC *, int);
tagBLOCK *GdfLabelBlock(Tuple *);
tagSYM *GdfSymKeyToSymInl(unsigned);
Tuple *GoptFindCopyInitValue(tagFUNC *, tagSYM *, TupleType, int);
void HshEnterAssign(Tuple *, int);

#define LEAF_IS_SYM(x) ((x)->kind == 1)
#define TKBIT(x) (1 << (x)->kind)

__int64 FixIval(__int64, __int64 *, TupleType);

// Set INSTRHDR.seqno's high byte (the optimizer's mark byte at +0x1d)
#define GDF_MARK(t, m) (((unsigned char *)(t))[0x1d] = (unsigned char)(m))
#define GDF_SET_LINE(f, instr) do { Tuple *n_ = (instr); if (n_ && n_->line) { LineOffset = n_->line; \
    LineNumber = (f)->baseLine + LineOffset; } } while (0)
#define LABEL_USER(lab) (((unsigned char *)(lab)->sym)[0x22] & 1)

enum {
    OPCMP = 0x53d,
    OPSWITCH = 0x552,
    OPASSUME = 0x56e,
    OPASSIGN = 0x510,
    OPADD = 0x52c,
    OPSUB = 0x548,
    OPQUESTION = 0x4e2,
    TK_BRANCH = 0x10,
    TK_ICONST = 7,
    TK_LABEL = 0x1a,
    TK_SYM = 1,
    CC_NE = 4,
    CC_EQ = 5,
    GMARK_ARTIFICIAL = 1,
};

void __fastcall GdfInsertArtificialAssign(tagFUNC *f, Tuple *t, tagBLOCK *blk)
{
    Tuple *a, *b, *use, *var, *konst, *where, *leaf;
    TupleType ty;
    tagBLOCK *tb;

    if (!blk->n.succs)
        return;
    if (t->opcode == OPCMP) {
        a = t->src;
        if (LEAF_IS_SYM(a) && a->sym->def)
            return;
        b = a->next;
        if (LEAF_IS_SYM(b) && b->sym->def)
            return;
        use = Tuple::FindUseSym(t, t->dst->reg, &leaf);
        if (!use || use->kind != TK_BRANCH)
            return;
        if ((use->type.bits & 0xf) != CC_NE && (use->type.bits & 0xf) != CC_EQ)
            return;
        if (!(TKBIT(a) & 0x180)) {
            konst = b;
            var = a;
        } else {
            if (TKBIT(b) & 0x180)
                return;
            konst = a;
            var = b;
        }
        if (konst->kind != TK_ICONST)
            return;
        if (!LEAF_IS_SYM(var) || var->sym->def)
            return;
        if ((use->type.bits & 0xf) == CC_EQ) {
            where = use->src->sym ? ((tagLABEL *)use->src->sym)->tuple : 0;
            tb = GdfLabelBlock(where);
        } else {
            tb = (tagBLOCK *)blk->n.next;
            where = tb->first->next;
            if (where->kind != TK_LABEL)
                where = tb->first;
        }
        if (!tb->n.preds || tb->n.preds->next_pred)
            return;
        if (where->next->kind == TK_LABEL && LABEL_USER(where->next))
            return;
        if (!blk->n.succs->next_succ)
            return;
        {
            __int64 cur = konst->iconValue;
            Tuple *prev = 0;
            Tuple *p;
            for (p = use->prev; p != t; p = p->prev) {
                if (p->opcode - OPASSIGN == 0) {
                    if (Tuple::CmpLeafs(var, p->dst))
                        return;
                    prev = p->src;
                } else if (p->opcode - OPADD == 0) {
                    if (Tuple::CmpLeafs(prev, p->dst) || Tuple::CmpLeafs(var, p->src))
                        return;
                    if (p->src->next->kind != TK_ICONST)
                        return;
                    cur += p->src->next->iconValue;
                } else if (p->opcode - OPSUB == 0) {
                    if (Tuple::CmpLeafs(prev, p->dst) || Tuple::CmpLeafs(var, p->src))
                        return;
                    if (p->src->next->kind != TK_ICONST)
                        return;
                    cur -= p->src->next->iconValue;
                } else
                    return;
            }
            if (cur != konst->iconValue) {
                konst = Tuple::Copy(konst, 0);
                konst->iconValue = FixIval(cur, &konst->iconValue, konst->type);
            }
        }
        GDF_SET_LINE(f, Tuple::FindNextInstr(where));
        ty = use->type;
        ty = t->type;
        {
            Tuple *asg = Tuple::MakeUnary(OPASSIGN, ty, var, konst, Tuple::InsertAfter, where);
            GDF_MARK(asg, GMARK_ARTIFICIAL);
            HshEnterAssign(asg, 1);
        }
        return;
    }
    if (t->opcode == OPSWITCH) {
        var = t->src;
        if (LEAF_IS_SYM(var) && var->sym->field_18 == (void *)7) {
            Tuple *pv = t->prev;
            if (pv->opcode == OPASSIGN && Tuple::CmpLeafs(pv->dst, var) == 0)
                var = pv->src;
        }
        if (LEAF_IS_SYM(var) && var->sym->def)
            return;
        if (var->kind == TK_ICONST)
            return;
        {
            Tuple *cs = t->parameters;
            if (!cs)
                return;
            for (; cs; cs = cs->next) {
                if (cs->field_14 == cs->field_2c) {
                    Tuple *lab = cs->dst;
                    tagBLOCK *cb = (tagBLOCK *)lab->line;
                    if (cb->n.preds && !cb->n.preds->next_pred && !lab->dst->next) {
                        GDF_SET_LINE(f, Tuple::FindNextInstr(lab));
                        {
                            Tuple *k2 = Tuple::MakeIntConst(var->type, FixIval(cs->iconValue, &cs->iconValue, var->type));
                            Tuple *asg = Tuple::MakeUnary(OPASSIGN, var->type, var, k2, Tuple::InsertAfter, lab);
                            GDF_MARK(asg, GMARK_ARTIFICIAL);
                            HshEnterAssign(asg, 1);
                        }
                    }
                }
            }
        }
        return;
    }
    {
        Tuple *q = t->prev;
        Tuple *cmp;
        Tuple *k1, *k2, *c1;
        if (!LEAF_IS_SYM(t->src) || !q || q->opcode != OPQUESTION)
            return;
        cmp = q->prev;
        if (!cmp || cmp->opcode != OPCMP)
            return;
        if (Tuple::CmpLeafs(t->src, q->dst) || Tuple::CmpLeafs(q->src, cmp->dst))
            return;
        if (q->field_e != CC_EQ)
            return;
        k1 = q->src->next;
        if (k1->kind != TK_ICONST)
            return;
        k2 = k1->next;
        if (k2->kind != TK_ICONST)
            return;
        if (k1->iconValue == 0)
            return;
        if (k2->iconValue != 0)
            return;
        c1 = cmp->src;
        if (c1->kind == TK_ICONST) {
            if (c1->next->kind == TK_ICONST)
                return;
            var = c1->next;
            konst = c1;
        } else {
            var = c1;
            konst = c1->next;
        }
        if (!LEAF_IS_SYM(var) || var->sym->def)
            return;
        if (!t->next)
            return;
        GDF_SET_LINE(f, Tuple::FindNextInstr(t));
        ty = cmp->type;
        {
            Tuple *asg = Tuple::MakeUnary(OPASSIGN, ty, var, konst, Tuple::InsertAfter, t);
            GDF_MARK(asg, GMARK_ARTIFICIAL);
            HshEnterAssign(asg, 1);
        }
    }
}
