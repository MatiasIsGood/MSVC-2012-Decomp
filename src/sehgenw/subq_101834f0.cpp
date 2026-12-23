// SEH post-processing of a function's EH markers (ComEhPostprocess, sehgenw.obj).
#include "tuple.h"

struct tagBLOCK;
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;      // +8
    char field_c[0x3c];
    int lineBase;           // +0x48
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;           // +0x1c
    Tuple *last;            // +0x20
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[2];
    tagSYM *base;
    int field_10, field_14;
    Tuple *definition;
    char field_1c[0x1b];
    Tuple *target;          // +0x37
    int state;              // +0x3b
};
#pragma pack(pop)

struct EHCATCH {
    EHCATCH *next;          // +0
    char field_4[8];
    tagSYM *field_c;        // +0xc
    char field_10[4];
    tagSYM *field_14;       // +0x14
    char field_18[8];
    Tuple *scopeExit;       // +0x20
    int field_24;           // +0x24
    int stateHigh;          // +0x28
    int stateLow;           // +0x2c
};
struct EHFINALLY {
    char field_0[0x10];
    Tuple *scopeExit;       // +0x10
    int stateHigh;          // +0x14
    int stateLow;           // +0x18
};
struct EHTRY {
    char field_0[8];
    void *state;            // +8
    char field_c[4];
    int tryLow;             // +0x10
    int tryHigh;            // +0x14
    char field_18[0x28];    // 0x18..0x40
    EHFINALLY *finally;     // +0x40
    char field_44[4];
    Tuple *scopeExit;       // +0x48
};
struct EHINFO {
    char field_0[0x10];
    unsigned kindFlags;     // +0x10
    char field_14[4];
    int parentState;        // +0x18
    char field_1c[0x18];
    tagFUNC *funclet;       // +0x34
};
struct EHAUX {
    EHCATCH *f00;           // +0
    EHINFO *f04;            // +4
    EHFINALLY *f08;         // +8
    void *f0c;              // +0xc
    EHTRY *f10;             // +0x10
};
struct TCF {
    void *info;
    int kind;
    TCF *next;
};
struct ModuleState {
    char field_0[0x388];
    unsigned char flags;
};
// The thread state this file reads, at the offsets the code uses (tls_0 is offset 0 of the block).
struct ThreadBlock {
    char field_0[0x850];
    ModuleState *module;            // +0x850
    char field_854[0xdcb0 - 0x854];
    int absLine;                    // +0xdcb0
    char field_dcb4[8];
    int line;                       // +0xdcbc
    char field_dcc0[0xdd48 - 0xdcc0];
    int defaultTryLevel;            // +0xdd48
    char field_dd4c[0x129a4 - 0xdd4c];
    TCF *tcfStack;                  // +0x129a4
    TCF *tcfFree;                   // +0x129a8
};
__declspec(thread) ThreadBlock tls_0;

struct ScopeCase {
    char field_0[0x18];
    tagSYM *label;          // +0x18
};
struct LabelRef {
    char field_0[0x2c];
    tagSYM *label;          // +0x2c
};

extern TupleType g_103fa154, g_103fa158;

void __fastcall ComEhRecalcStates(tagFUNC *);
void __fastcall TCFpushTry(void *);
void __fastcall TCFpushCatch(void *);
void __fastcall TCFpushFinally(void *);
void *__fastcall TCFinFinally();
void *__fastcall TCFinTry();
void *__fastcall TCFinCatch();
void __fastcall ExceptInsertScopeExit(Tuple *, Tuple *, Tuple *, Tuple *);
EHINFO *get_ehinfo(int);
tagSYMBOL *newlabel();
tagSYMBOL *newname(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);

// @ 0x101834f0 open 84% layout: whole body ported from the 2005 source with the 2012 opcodes recovered from the original's switch table; the profiled original moved its rare blocks to the cold piece, and register/slot assignment in the finally/except paths still differs
void __fastcall ComEhPostprocess(tagFUNC *f)
{
    EHAUX *cat = 0;
    EHFINALLY *fin = 0;
    EHTRY *tr = 0;
    Tuple *end;
    Tuple *t;
    Tuple *next;

    ComEhRecalcStates(f);
    end = f->blocks[1]->last;
    tls_0.tcfFree = 0;
    tls_0.tcfStack = 0;
    for (t = f->blocks[0]->first->next; t != end; t = next) {
        next = t->next;
        tls_0.line = t->line;
        if (t->line)
            tls_0.absLine = f->lineBase + t->line;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x547:             // OPGOTO
        case 0x54e:             // OPEXITGOTO
        case 0x54f:             // OPLEAVE
        case 0x551: {           // OPSCOPEEXIT
            int lo, hi;
            Tuple *scope;
            Tuple *outer;
            if (tr == 0) {
                if (cat == 0) {
                    if (fin == 0)
                        break;
                    lo = fin->stateLow;
                    hi = fin->stateHigh;
                    scope = fin->scopeExit;
                } else {
                    EHCATCH *c = cat->f00;
                    lo = c->stateLow;
                    hi = c->stateHigh;
                    scope = c->scopeExit;
                }
            } else {
                lo = tr->tryLow;
                hi = tr->tryHigh;
                scope = tr->scopeExit;
            }
            outer = (tr == 0 || tr->finally == 0) ? 0 : tr->finally->scopeExit;
            if (t->opcode == 0x551) {
                for (Tuple *cs = (Tuple *)t->field_40; cs; cs = cs->next) {
                    int st = ((LabelRef *)((ScopeCase *)cs)->label)->label->state;
                    if (hi < st || st < lo)
                        ExceptInsertScopeExit(t, cs, scope, outer);
                }
            } else {
                int st = ((tagSYM *)t->src->sym)->state;
                if (hi < st || st < lo)
                    ExceptInsertScopeExit(t, 0, scope, outer);
            }
            break;
        }
        case 0x57d:             // OPEHTRY
            tr = ((EHAUX *)t->field_3c)->f10;
            cat = 0;
            fin = 0;
            TCFpushTry(tr);
            break;
        case 0x57e: {           // OPCATCH
            cat = (EHAUX *)t->field_3c;
            tr = 0;
            fin = 0;
            TCFpushCatch(cat);
            if (!(tls_0.module->flags & 4)) {
                Tuple *n = Tuple::FindNextInstr(t);
                while (n->opcode == 0x54d)
                    n = Tuple::FindNextInstr(n);
                if (n->opcode != 0x588) {
                    Tuple *m = Tuple::MakeExcept(0x588, g_103fa154);
                    EHCATCH *c;
                    tls_0.line = t->line;
                    if (t->line)
                        tls_0.absLine = f->lineBase + t->line;
                    Tuple::InsertAfter(t, m);
                    c = cat->f00;
                    if (c->field_14 != 0 && c->field_24 == 0) {
                        Tuple *v = Tuple::MakeUserVar((tagSYMBOL *)c->field_14);
                        Tuple::AppendDst(m, v);
                        m->type = m->dst->type;
                        if (m->type.BaseType() == 7)
                            Tuple::AppendSrc(m, Tuple::MakeUserVar((tagSYMBOL *)c->field_c));
                    }
                }
            }
            break;
        }
        case 0x57f:             // OPEHENDTRY
        case 0x587:             // OPEHFINALLYEND
        case 0x589:             // OPEHENDCATCH
        case 0x58c: {           // OPEHFAULTEND
            TCF *top = tls_0.tcfStack;
            tls_0.tcfStack = top->next;
            top->next = tls_0.tcfFree;
            tls_0.tcfFree = top;
            fin = (EHFINALLY *)TCFinFinally();
            tr = (EHTRY *)TCFinTry();
            cat = (EHAUX *)TCFinCatch();
            break;
        }
        case 0x581: {           // OPNEWSTATE
            EHINFO *e;
            if (fin != 0)
                break;
            if (tr == 0) {
                if (cat == 0)
                    break;
                e = cat->f04;
            } else
                e = (EHINFO *)tr->state;
            while (e) {
                __int64 v = *(__int64 *)&t->src->field_28;
                unsigned kf;
                if (v < -1 || e->parentState < (int)v)
                    break;
                kf = e->kindFlags;
                if ((kf & 0xff) != 6 && (kf & 0xff) != 7 && !(kf & 0x2000)) {
                    tagFUNC *fl = e->funclet;
                    Tuple *p;
                    Tuple *first;
                    Tuple *var;
                    Tuple *ins;
                    e->kindFlags = kf | 0x2000;
                    p = Tuple::FindPrevLabelOrInstr(Tuple::FindPrevInstr(fl->blocks[1]->last));
                    if (p->kind != 0x1a) {
                        Tuple *l = Tuple::MakeLabel(newlabel());
                        Tuple::InsertAfter(p, l);
                        p = l;
                    }
                    first = Tuple::FindNextInstr(fl->blocks[0]->first);
                    var = Tuple::MakeUserVar(newname(2, 1, 1, 0, 4, 0));
                    ins = Tuple::MakeUnaryNoDst(0x5c8, g_103fa158, var, Tuple::InsertBefore, first);
                    Tuple::MakeBranch(0x629, 2, p, 0, 0, Tuple::InsertAfter, ins);
                    for (p = fl->blocks[0]->first; p != fl->blocks[1]->last; p = p->next)
                        p->line = 0;
                }
                if (e->parentState < 0)
                    break;
                e = get_ehinfo(e->parentState);
            }
            break;
        }
        case 0x586:             // OPEHFINALLY
        case 0x58b:             // OPEHFAULT
            fin = ((EHAUX *)t->field_3c)->f08;
            tr = 0;
            cat = 0;
            TCFpushFinally(fin);
            break;
        }
    }
}
