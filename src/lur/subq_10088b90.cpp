// @ 0x10088b90 open 86%
// LurClassifySecondaryLinearCycle (lur.obj): is the cycle ending at instr a
// secondary linear induction variable; if so, record it on the loop.
// Ported from the 2005 reference source (MSVC-2005-Decomp/c2/lur.c:1427) to the
// 17.00 offsets and helper names.

struct tagLOOP;
struct tagBLOCK;
class Tuple;

struct TupleType {
    unsigned bits;                  // 0x10
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    int IsCompatibleWith(TupleType) const;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char pad_e[2];
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    union { tagBLOCK *block; void *field_1c; };  // 0x1c
    char pad_20[0x10];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagBLOCK {
    char pad_0[0xac];
    tagLOOP *loop;                  // 0xac
};

struct tagLOOP {
    tagLOOP *next;                  // 0x00
    tagLOOP *nested;                // 0x04
    char field_8[0xc];
    tagBLOCK *header;               // 0x14
    char field_18[0x28];
    void *lur;                      // 0x40
    void *field_44;                 // 0x44
    void *field_48;                 // 0x48
};

struct tagSCCNODE { Tuple *instr; tagSCCNODE *next; };

// A recorded secondary induction variable (chain at tagLOOP::field_44).
struct tagCONS_CELL {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    Tuple *instr;                   // 0x08
    char pad_c[8];                  // 0x0c
    tagCONS_CELL *next;             // 0x14
};

struct TlsLoopState {
    char pad_0[0xefcc];
    tagSCCNODE *sccTop;             // 0xefcc
    int sccBot;                     // 0xefd0
};
extern __declspec(thread) char tls_0[];

int __fastcall LurGatherCycle(tagLOOP *, Tuple *);
Tuple *__fastcall LurDeriveInitial(tagLOOP *, Tuple *, __int64 *, Tuple **, int *, int);
Tuple *__fastcall LurDeriveStep(tagCONS_CELL *, __int64 *);
int __fastcall LurTmpRestrictToSi32(Tuple *);
int __fastcall LurAdmissibleConstIvInc(Tuple *);
int __fastcall CmpLeafs(Tuple *, Tuple *);
Tuple *__fastcall TupleCopy(Tuple *, int);
void *__fastcall getmem(unsigned, unsigned);

enum {
    OP_ASSIGN = 0x510,
    OP_ADD = 0x529,
    OP_SUB = 0x52c,
    OP_PHI = 0x52d,
    TK_BLOCK = 0x19,
};

int __fastcall LurClassifySecondaryLinearCycle(tagLOOP *loop, Tuple *instr)
{
    TlsLoopState *state = (TlsLoopState *)tls_0;
    tagSCCNODE *p;
    Tuple *t;
    Tuple *q;
    Tuple *ivInstr = 0;
    Tuple *init = 0;
    Tuple *stepT;
    Tuple *initTuple = 0;
    tagCONS_CELL *c;
    tagLOOP *lp;
    __int64 initVal = 0, stepVal = 0;
    int initOk = 0;
    int cnt1 = 0, cnt2 = 0;
    unsigned op;

    state->sccTop = 0;
    state->sccBot = 0;
    LurGatherCycle(loop, instr);
    p = state->sccTop;
    if (p == 0)
        return 0;
    do {
        t = p->instr;
        op = t->opcode;
        if (op != OP_ADD && op != OP_SUB && op != OP_PHI && op != OP_ASSIGN)
            return 0;
        if (op == OP_ASSIGN && CmpLeafs(t->dst, instr->dst) != 0)
            return 0;
        if (p->instr->opcode == OP_PHI) {
            init = 0;
            for (q = p->instr->prev; q; q = q->prev) {
                if (q->kind == TK_BLOCK) {
                    lp = q->block->loop;
                    if (lp != 0 && lp->header == q->block) {
                        init = LurDeriveInitial(lp, p->instr, &initVal, &initTuple, &initOk, 1);
                        break;
                    }
                }
            }
            cnt1++;
            if (cnt1 > 2)
                return 0;
        }
        t = p->instr;
        if (t->opcode == OP_ADD || t->opcode == OP_SUB) {
            if (!LurTmpRestrictToSi32(t))
                return 0;
            cnt2++;
            if (cnt2 > 1)
                return 0;
            if (!LurAdmissibleConstIvInc(t))
                return 0;
            ivInstr = t;
        }
        p = p->next;
    } while (p);
    if (cnt1 != 0 && init != 0 && ivInstr != 0 &&
        (instr == 0 || instr == state->sccTop->instr)) {
        stepT = LurDeriveStep((tagCONS_CELL *)state->sccTop, &stepVal);
        if (initVal != 0 && ((TupleType *)&initVal)->IsCompatibleWith(ivInstr->type)) {
            c = (tagCONS_CELL *)getmem(0x16, sizeof(tagCONS_CELL));
            c->iv = TupleCopy(instr->dst, 0);
            c->step = TupleCopy(stepT, 0);
            c->instr = ivInstr;
            if (c->iv->type.BaseType() == 6 || c->iv->type.BaseType() == 7)
                c->iv->type = ivInstr->type;
            c->next = (tagCONS_CELL *)loop->field_44;
            loop->field_44 = c;
            return 1;
        }
    }
    return 0;
}
