// @ 0x1016f3a0 open 86% regalloc: profile-moved cold blocks and register/spill assignment differ; call shapes and logic match
// build: ltcg
// OptFoldShifts: folds a shift of a multiply/shift by a constant.

struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    tagBLOCK *block;                    // 0x1c
    int line;                           // 0x20
    union { tagSYM *sym; unsigned char mark; };              // 0x24
    union { int field_28; tagSYM *reg; __int64 iconst; };    // 0x28
    union { int field_2c; tagSYM *indirect; };               // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};

enum {
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPSHR = 0x537,
    TK_ICONST = 7,
};

__int64 __fastcall OptAndMask(Tuple *);
__int64 __fastcall FixIval(__int64, TupleType);
int __fastcall MapOpcode(int);
void __fastcall RemoveSrc(Tuple *, Tuple *);
Tuple *__fastcall OptLiftSrc(Tuple *, Tuple *);
Tuple *__fastcall OptInsertConvert(Tuple *, Tuple *, TupleType);
int __fastcall OptIsDataRef(Tuple *);
void __fastcall OptModifyAddr(Tuple *, unsigned, long);
__int64 __fastcall OptLog2(unsigned __int64);
void __fastcall UnlinkSrc(Tuple *, Tuple *);
Tuple *__fastcall MakeTmpUnary(int, Tuple *, TupleType, Tuple *, Tuple *);
void __fastcall DetachInstrMemRefRegs(Tuple *);
void __fastcall AppendSrc(Tuple *, Tuple *);
Tuple *__fastcall OptIdentityCst(int, TupleType);

Tuple *__fastcall OptFoldShifts(Tuple *c, Tuple *cp, Tuple *t, Tuple *parent)
{
    Tuple *p, *k, *sh, *n, *r;
    __int64 cv, tv, diff;
    unsigned avail;

    if (t->opcode == OPSHR || c->opcode != OPMUL) {
        if (c->opcode != (t->opcode != OPSHR ? OPSHR : OPSHL))
            return 0;
        sh = c->src->next;
        if (sh->kind != TK_ICONST)
            return 0;
        cv = sh->iconst;
        for (k = t->src; k != 0 && k->kind != TK_ICONST; k = k->next)
            ;
        tv = k->iconst;
        if (tv < 0)
            return 0;
        if (t->opcode != OPSHR || (t->type.bits & 0x1f000) != 0x1000) {
            OptAndMask(t);
            if (t->opcode == OPMUL) {
                unsigned __int64 low = (unsigned __int64)tv & (unsigned __int64)-tv;
                if (OptLog2(low) < cv)
                    return 0;
                k->iconst = FixIval(tv >> cv, k->type);
            } else {
                diff = cv - tv;
                if (diff < 0)
                    diff = -diff;
                if (tv <= cv && (tv < cv || 0))
                    t->opcode = c->opcode;
                k->iconst = FixIval(diff, k->type);
            }
            sh->iconst = FixIval(OptAndMask(c), sh->type);
            sh->type = c->type;
            c->opcode = MapOpcode(OPAND);
            if (cp != 0) {
                UnlinkSrc(cp, c);
                n = MakeTmpUnary(cp->opcode, c, cp->type, 0, 0);
                if (((1u << n->kind) & 0xffe) != 0) {
                    DetachInstrMemRefRegs(n);
                    n->mark = 2;
                }
                UnlinkSrc(t, cp);
                n->src->next = t->src;
                AppendSrc(cp, n);
                t->src = cp;
                AppendSrc(t, OptIdentityCst(t->opcode, t->type));
            }
            return t;
        }
        if (tv & 7)
            return 0;
        avail = (t->type.bits & 0xfff) - (unsigned)(tv / 8);
        if ((int)avail < 1)
            return 0;
        if ((avail & (avail - 1)) != 0)
            return 0;
        if (tv - cv - 1 < 0x1f && ((tv - cv) & 7) == 0) {
            p = c->src;
            if (OptIsDataRef(p) != 0 && (avail == 1 || avail == 2)) {
                OptModifyAddr(p, avail, (long)((tv - cv) / 8));
            } else if (tv != cv) {
                return 0;
            }
        } else if (tv != cv) {
            return 0;
        }
        RemoveSrc(t, t->src->next);
        r = OptLiftSrc(t, parent);
        RemoveSrc(r, r->src->next);
        r = OptLiftSrc(r, 0);
        TupleType ty;
        ty.bits = (r->type.bits & 0xf000) | avail;
        OptInsertConvert(r, 0, ty);
        return OptInsertConvert(r, 0, t->type);
    } else {
        for (p = c->src; p != 0; p = p->next) {
            r = OptFoldShifts(p, c, t, parent);
            if (r != 0)
                return r;
        }
        return 0;
    }
}
