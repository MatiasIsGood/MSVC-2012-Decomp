// build: ltcg
// mulshift.obj, codew.obj and warn.obj pieces (batch 141).
#include "symtab.h"
#include "tuple.h"

// ---------------------------------------------------------------------------
// MsFindSequence (mulshift.obj): the cheapest multiply/shift sequence for a
// constant, memoised in the node that MsLookup keeps for it.

enum MulOp { MUL_NONE = 0, MUL_2 = 2, MUL_3 = 3, MUL_4 = 4 };  // the option numbers of the arms below

struct msnode {
    msnode *previous;                               // 0x00
    __int64 value;                                  // 0x08
    unsigned cost;                                  // 0x10
    MulOp op;                                       // 0x14
    msnode *next;                                   // 0x18
};

msnode *MsLookup(msnode **table, __int64 value);
MulOp MsFindLea(__int64 factor);
void MsTryOption(__int64 value, msnode *node, MulOp op, __int64 divisor);
__int64 MsMakeOdd(__int64 n, __int64 *shift);

// @ 0x10195970 open 81% frame: the original aligns esp to eight (and esp,-8), which this compiler only does with /Oy from a whole-program decision; the divisor loop and register homes differ too
msnode *__fastcall MsFindSequence(__int64 value, unsigned cost)
{
    msnode *node = MsLookup(*(msnode ***)(tls_0 + 0xf600), value);
    if (node->previous)
        return node;
    if (node->cost != 500)
        return node;
    node->cost = cost;
    __int64 bit = 8;
    __int64 shift;
    if (value > 0) {
        do {
            if (bit <= value) {
                __int64 divisor = bit + 1;
                if (value % divisor == 0)
                    MsTryOption(value / divisor, node, MsFindLea(divisor), divisor);
            }
            bit >>= 1;
        } while (bit >= 2);
        MsTryOption(MsMakeOdd(value - 1, &shift), node, MUL_2, shift);
        MsTryOption(MsMakeOdd(value + 1, &shift), node, MUL_3, shift);
    } else {
        do {
            if (bit >= value) {
                __int64 divisor = bit + 1;
                if (value % divisor == 0)
                    MsTryOption(value / divisor, node, MsFindLea(divisor), divisor);
            }
            bit >>= 1;
        } while (bit >= 2);
        MsTryOption(MsMakeOdd(-value, &shift), node, MUL_4, shift);
    }
    if (!node->previous)
        node->cost = 500;
    return node;
}

// ---------------------------------------------------------------------------
// WvmEmitEITForEH (codew.obj): emits the EIT record of every exception clause
// of a method into a data buffer.

struct DATABUF;
struct tagCILMETASCOPE;
extern const unsigned short g_1001abfc[];
unsigned long IMetaClassToken(tagCILMETASCOPE *scope, const unsigned short *name);
void WvmEmitEITHeader(unsigned count, DATABUF *buf);
long __fastcall WvmCoGetLabelOffset(Tuple *tuple);
void __fastcall WvmEmitEITRecord(unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                                 unsigned long e, unsigned long f, int handler, tagSYMBOL *sym,
                                 DATABUF *buf);

// One clause of the method's EH table: the label tuples of its try, handler and
// filter, a kind, and the next clause.
struct EitEntry {
    Tuple *field_0;
    Tuple *field_4;
    Tuple *field_8;
    int field_c;
    EitEntry *field_10;
};
extern __declspec(thread) EitEntry *tls_1241c;
extern __declspec(thread) unsigned tls_12424;

// The tuple chain of a typed clause: a symbol tuple with a label tuple at 0x10.
struct ClauseNode {
    char field_0[0x18];
    long field_18;                                  // a code offset
    char field_1c[0x10];
    ClauseNode *field_2c;
};
struct ClauseSym {
    char field_0[0xc];
    tagSYMBOL *field_c;
    ClauseNode *field_10;
    ClauseNode *field_1c;
    char field_20[4];
    ClauseNode *field_24;
};
struct ClauseAux {
    char field_0[4];
    ClauseNode *field_4;
    char field_8[4];
    ClauseNode *field_c;
};
struct EitClause {
    ClauseSym *field_0;
    char field_4[4];
    ClauseAux *field_8;
    char field_c[4];
    Tuple *field_10;
};

// @ 0x100c4940 open 88% regalloc: the original keeps the thread state in esi and shares one slot between two record arguments; this build has a 4-byte larger frame
void __fastcall WvmEmitEITForEH(tagFUNC *func, long offset, DATABUF *buf)
{
    (void)func;
    WvmEmitEITHeader(tls_12424, buf);
    offset += 0xc;
    EitEntry *entry = tls_1241c;
    while (entry) {
        unsigned long a, b, c, d, e, f, handler, sym;
        if (entry->field_c) {
            a = 4;
            b = WvmCoGetLabelOffset(entry->field_0) - offset;
            c = d = WvmCoGetLabelOffset(entry->field_4) - offset;
            e = WvmCoGetLabelOffset(entry->field_8) - offset;
            f = IMetaClassToken((tagCILMETASCOPE *)((char *)tls_850 + 0x2f4), g_1001abfc);
            handler = 1;
            sym = 0;
        } else {
            EitClause *clause = (EitClause *)entry->field_0;
            Tuple *p = clause->field_10;
            c = (unsigned long)p;                   // the label tuple sits in the first argument's slot until it is overwritten
            b = WvmCoGetLabelOffset(p->dst) - offset;
            ClauseSym *q = clause->field_0;
            if (!q) {
                f = IMetaClassToken((tagCILMETASCOPE *)((char *)tls_850 + 0x2f4), g_1001abfc);
                sym = 0;
                c = d = clause->field_8->field_4->field_18 - offset;
                a = 2;
                e = clause->field_8->field_c->field_2c->field_18 - offset;
                handler = 1;
            } else {
                if (q->field_24) {
                    f = q->field_24->field_2c->field_18 - offset;
                    sym = 0;
                    handler = 0;
                    a = 1;
                } else {
                    f = 0;
                    sym = (unsigned long)q->field_c;
                    handler = 1;
                    a = 0;
                }
                c = WvmCoGetLabelOffset((Tuple *)p->field_3c) - offset;
                d = q->field_10->field_18 - offset;
                e = q->field_1c->field_2c->field_18 - offset;
            }
        }
        WvmEmitEITRecord(a, b, c, d, e, f, handler, (tagSYMBOL *)sym, buf);
        entry = entry->field_10;
    }
}

// ---------------------------------------------------------------------------
// WrnIsMMIntrinApparentlyLegalUseBeforeDef (warn.obj): whether a use of a
// multimedia intrinsic before its definition is apparently legal.

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;                                   // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
    int field_1c;
    int field_20;
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

int __fastcall WrnIsPackedBitfieldIntrin(Tuple *t);
int __fastcall WrnIsMMIntrinProvidesDefOfArg(Tuple *t, Tuple *arg);

// @ 0x100faa00 open 88% layout: the original's rare blocks are moved to a cold piece and its prologue saves every register; this build keeps them in line and puts the first use in edi
int __fastcall WrnIsMMIntrinApparentlyLegalUseBeforeDef(Tuple *t, Tuple *b)
{
    if (t->opcode != 0x50d && t->opcode != 0x524)
        return 0;
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    unsigned base = t->type.BaseType();
    if (base == 0xf || (base == 0xc && size <= 0x10) || (base == 0xd && size <= 0x10) ||
        (base == 0xe && size <= 0x10)) {
        Tuple *use;
        Tuple *u = Tuple::FindUse(t, &use);
        if (u->kind != 0x12)
            return 0;
        Tuple *walk = u;
        int flag = WrnIsPackedBitfieldIntrin(u);
        Tuple *dst;
        for (;;) {
            dst = walk->dst;
            if (!dst || !((1 << dst->kind) & 6) || !dst->sym->definition)
                break;
            walk = Tuple::FindUse(walk, 0);
            if (WrnIsPackedBitfieldIntrin(u))
                flag = 1;
        }
        if (flag && dst && dst->kind == 2) {
            tagSYM *s = dst->sym;
            tagSYM *sym = b->sym;
            if (s->root == sym->root &&
                (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                return 1;
        }
        return WrnIsMMIntrinProvidesDefOfArg(u, use) != 0;
    }
    return 0;
}
