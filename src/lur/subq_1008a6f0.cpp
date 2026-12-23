// @ 0x1008a6f0 open 66% regalloc: the 2005-source port matches the overall PAS/indirect-reference logic, but the frame is 0xc vs 0x10, the two LurBaseValue branches and the conservative/realIndex tails keep different registers, and the original's cold blocks (0x102a89dd/0x102a89e8/0x102a890f) carry the CmpLeafs cross-check that this draft inlines.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;        // 0x08
    char field_9[0xf];
    tagSYM *field_18;          // 0x18
    char field_1c[0x10];
    int field_2c;              // 0x2c
};
struct tagLOOP;

enum { TK_SYM = 2, SK_TMP = 3 };
enum { OPASSIGN = 0x510 };

int __fastcall LurBaseValue(Tuple *, Tuple **);
int __fastcall LurHasUnknownLeaf(Tuple *, tagLOOP *);
Tuple *__fastcall DisamCalcBinary(Tuple *, Tuple *, unsigned, void *);
Tuple *__fastcall DisamLinearizedLevelZero(Tuple *, unsigned);
tagSYM *__fastcall ItfNewPAS(tagSYM *, long, unsigned);
tagSYM *__fastcall ItfNewValuePas(tagSYM *);
tagSYM *__fastcall ItfGetRealIndex(tagSYM *);
void __fastcall ItfUpdatePasIndex(Tuple *, tagSYM *);

extern unsigned NextPasIndex;
struct PASMAPENTRY { tagSYM *pas; };
extern PASMAPENTRY PASMap[];

#define TKBIT(l) (1u << (l)->kind)

static void Conservative(Tuple *op, unsigned pas)
{
    pas = (unsigned)op->reg;
    if ((int)NextPasIndex <= (int)pas)
        pas = (unsigned)PASMap[pas - NextPasIndex].pas;
    op->reg = (tagSYM *)pas;
}
static void RealIndex(Tuple *op)
{
    op->reg = ItfGetRealIndex(op->reg);
}

void __fastcall LurProcessIndirInterf(unsigned pas, Tuple *op, Tuple *origOp, Tuple *newInstr,
                                      Tuple *origInstr, tagLOOP *loop)
{
    Tuple *ob = origOp->src;
    Tuple *nb = op->src;
    Tuple *r;
    tagSYM *save = 0;
    int k;

    if ((TKBIT(nb) & 6) && nb->sym->field_18 != 0) {
    } else if ((TKBIT(nb) & 6) && nb->sym->kind == SK_TMP && nb->sym->field_18 == 0) {
        if ((TKBIT(ob) & 6) && ob->sym->kind == SK_TMP && ob->sym->field_18 == 0 && nb->sym == ob->sym)
            return;
        k = LurBaseValue(newInstr, &nb);
        if (k == 1) {
            Conservative(op, pas);
            return;
        }
        if (k == 2) {
            RealIndex(op);
            return;
        }
    }
    if ((TKBIT(ob) & 6) && ob->sym->field_18 != 0) {
    } else {
        if ((TKBIT(ob) & 6) && ob->sym->kind == SK_TMP && ob->sym->field_18 == 0) {
            k = LurBaseValue(origInstr, &ob);
            if (k == 1) {
                Conservative(op, pas);
                return;
            }
            if (k == 2) {
                RealIndex(op);
                return;
            }
        }
        if (ob->kind == TK_SYM && nb->kind == TK_SYM && ob->sym == nb->sym)
            return;
    }
    if (LurHasUnknownLeaf(ob, loop)) {
        Conservative(op, pas);
        return;
    }
    if ((TKBIT(nb) & 6) && nb->sym->field_18 != 0) {
        save = (tagSYM *)nb->sym->field_18->field_2c;
        nb->sym->field_18->field_2c = 0;
    }
    r = DisamCalcBinary(nb, ob, 0x1c, (void *)loop);
    if (r->opcode != OPASSIGN || (TKBIT(r->src) & 0x380) == 0)
        r = DisamLinearizedLevelZero(r, 0x1004);
    if (r == 0) {
        ItfUpdatePasIndex(op, ItfNewValuePas(op->reg));
    } else if ((TKBIT(r) & 0x1ffe) && (TKBIT(r) & 0x380)) {
        op->reg = ItfNewPAS(op->reg, *(long *)&r->field_24, (unsigned short)op->type.bits & 0xfff);
    } else {
        r = r->src;
        if ((TKBIT(r) & 0x380) && r->field_24 != 0)
            op->reg = ItfNewPAS(op->reg, *(long *)&r->field_24, (unsigned short)op->type.bits & 0xfff);
        else if ((TKBIT(r) & 0x380) == 0)
            ItfUpdatePasIndex(op, ItfNewValuePas(op->reg));
    }
    if ((TKBIT(nb) & 6) && nb->sym->field_18 != 0)
        nb->sym->field_18->field_2c = (int)save;
}
