// Renumbering of the EH states (ComEhRecalcStates, sehgenw.obj).
#include "tuple.h"

struct tagBLOCK;
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;      // +8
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
struct CommonState {
    CommonState *next;
    int state;
    int last;
};
struct TCF {
    void *info;
    int kind;
    TCF *next;
};
struct EHCATCH {
    EHCATCH *next;          // +0
    char field_4[0x1c];
    Tuple *scopeExit;       // +0x20
    int stateHigh;          // +0x28
    int stateLow;           // +0x2c
};
struct EHTRY {
    char field_0[0x10];
    int tryLow;             // +0x10
    int tryHigh;            // +0x14
};
struct EHFINALLY {
    char field_0[0x14];
    int stateHigh;          // +0x14
    int stateLow;           // +0x18
};
struct tagEXCEPTINFO {
    EHCATCH *field_0;       // +0
};
struct tagSEHINFO {
    void *field_0;          // EHCATCH *
    int kind;               // +4
    void *field_8;          // EHFINALLY *
    int state;              // +0xc
    void *field_10;         // EHTRY *
    int parentState;        // +0x14
    int handlerState;       // +0x18
    char field_1c[4];
    tagSYM *handler;        // +0x20
    char field_24[0xc];
    tagSYM *exitLabel;      // +0x30
    char field_34[0xc];
    unsigned flags;         // +0x40
};

extern __declspec(thread) CommonState *tls_12988, *tls_1298c;
extern __declspec(thread) int tls_12990;
extern __declspec(thread) TCF *tls_129a4, *tls_129a8;
extern __declspec(thread) int tls_dd48;

int __fastcall ComEHState();
int __fastcall ComEHStatePush();
void __fastcall TCFpushCatch(tagEXCEPTINFO *);
tagEXCEPTINFO *__fastcall TCFgetCatch();
tagSEHINFO *__fastcall TCFenclosingSEHTry();
tagSEHINFO *__fastcall TCFenclosingSEHTryOrHandler();
void __fastcall TCFpushSEH(tagSEHINFO *);
unsigned long MapOpcode(unsigned long);
tagSYMBOL *newlabel();

// @ 0x10183b80 open 75% layout: ported from the 2005 source; the profiled original moved the catch-return body and shared state pops to the cold piece, has a wider frame and a TLS slot order this build does not pick
void __fastcall ComEhRecalcStates(tagFUNC *f)
{
    Tuple *end;
    Tuple *t;
    Tuple *next;

    tls_1298c = tls_12988 = 0;
    tls_12990 = tls_dd48;
    tls_129a8 = tls_129a4 = 0;
    end = f->blocks[1]->last;
    for (t = f->blocks[0]->first->next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x548: {                           // OPCATCHRET
            int depth = 0;
            Tuple *p;
            Tuple *n = Tuple::FindNextLabelOrInstr(t);
            tagSYM *lbl = t->src->sym;
            if (n == lbl->target) {
                tagEXCEPTINFO *a;
                EHCATCH *c;
                Tuple *anchor;
                Tuple *nl;
                for (p = n->next; p; p = p->next) {
                    if (p->kind == 0x16) {       // TK_PRAGMA
                        if (p->opcode == 0x5a3)
                            depth++;
                        else if (p->opcode == 0x5a4)
                            depth--;
                    } else if (p->flags & TUPLE_IS_INSTR) {
                        if (p->opcode == 0x547 && depth == 0)      // OPGOTO
                            break;
                        if (p->opcode == 0x548) {                  // OPCATCHRET
                            if (Tuple::FindNextLabelOrInstr(p) != p->src->sym->target)
                                break;
                        }
                    }
                }
                a = TCFgetCatch();
                c = a->field_0;
                while (c->next)
                    c = c->next;
                anchor = Tuple::FindNextLabelOrInstr(c->scopeExit);
                nl = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(anchor, nl);
                Tuple::ReplaceBranchTarget(t, nl, 0);
                Tuple::MoveRangeBefore(anchor, n, p);
            }
            t->opcode = MapOpcode(0x547);
            break;
        }
        case 0x57e:                             // OPCATCH
            TCFpushCatch((tagEXCEPTINFO *)t->field_3c);
            break;
        case 0x589: {                           // OPEHENDCATCH
            TCF *top = tls_129a4;
            TCF *saved = top->next;
            top->next = tls_129a8;
            tls_129a8 = tls_129a4;
            tls_129a4 = saved;
            break;
        }
        }
    }
    for (t = f->blocks[0]->first; t; t = t->next) {
        if (t->kind == 0x1a) {                   // TK_LABEL
            ((tagSYM *)t->field_2c)->state = ComEHState();
        } else if (t->kind == 0x14) {            // TK_EHINSTR
            tagSEHINFO *r = (tagSEHINFO *)t->field_3c;
            switch (t->opcode) {
            case 0x56d: {                       // OPTRY
                tagSEHINFO *e;
                r->state = ComEHStatePush();
                e = TCFenclosingSEHTry();
                r->parentState = e ? e->state : tls_dd48;
                e = TCFenclosingSEHTryOrHandler();
                r->handlerState = e ? e->state : tls_dd48;
                TCFpushSEH((tagSEHINFO *)t->field_3c);
                ((tagSEHINFO *)t->field_3c)->flags &= ~8u;
                break;
            }
            case 0x56e: {                       // OPTRYEND
                TCF *top = tls_129a4;
                TCF *saved = top->next;
                top->next = tls_129a8;
                tls_129a8 = tls_129a4;
                tls_129a4 = saved;
                r->flags |= 8;
                break;
            }
            case 0x570:                         // OPFINALLYEND
            case 0x572: {                       // OPEXCEPTEND
                CommonState *top = tls_1298c;
                r->flags &= ~8u;
                tls_1298c = top->next;
                top->next = tls_12988;
                tls_12988 = top;
                break;
            }
            case 0x57d:                         // OPEHTRY
                ((EHTRY *)r->field_10)->tryLow = ComEHStatePush();
                break;
            case 0x57e:                         // OPCATCH
                ((EHCATCH *)r->field_0)->stateLow = ComEHStatePush();
                break;
            case 0x57f: {                       // OPEHENDTRY
                CommonState *top = tls_1298c;
                tls_1298c = top->next;
                top->next = tls_12988;
                tls_12988 = top;
                ((EHTRY *)r->field_10)->tryHigh = top->last;
                break;
            }
            case 0x586:                         // OPEHFINALLY
            case 0x58b:                         // OPEHFAULT
                ((EHFINALLY *)r->field_8)->stateLow = ComEHStatePush();
                break;
            case 0x587:                         // OPEHFINALLYEND
            case 0x58c: {                       // OPEHFAULTEND
                CommonState *top = tls_1298c;
                tls_1298c = top->next;
                top->next = tls_12988;
                tls_12988 = top;
                ((EHFINALLY *)r->field_8)->stateHigh = top->last;
                break;
            }
            case 0x589: {                       // OPEHENDCATCH
                CommonState *top = tls_1298c;
                tls_1298c = top->next;
                top->next = tls_12988;
                tls_12988 = top;
                ((EHCATCH *)r->field_0)->stateHigh = top->last;
                break;
            }
            }
        }
    }
}
