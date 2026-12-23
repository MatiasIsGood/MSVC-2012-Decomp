// EH state sync walk over a function (ehexcept.obj).
#include "tuple.h"

// @ 0x10097d20 open 65% regalloc: opcode mapping of the EH marker cases guessed, frame/register allocation differs
struct SharedHandler {
    char field_0[0x64];
    unsigned refs;
};
struct _eh_info {
    _eh_info *hashNext;     // 0x00
    _eh_info *next;         // 0x04
    _eh_info *stackNext;    // 0x08
    _eh_info *original;     // 0x0c
    unsigned flags;         // 0x10
    int state;              // 0x14
    int previousState;      // 0x18
    void *owner;            // 0x1c
    int field_20;           // 0x20
    unsigned long flag;     // 0x24
    tagSYM *flagSymbol;     // 0x28
    int field_2c;           // 0x2c
    int field_30;           // 0x30
    SharedHandler *handler; // 0x34
    char field_38[0xc];     // 0x38
};
void ehstate_push(_eh_info *);
struct BLOCK {
    BLOCK *next;            // +0
    BLOCK *prev;            // +4
    char field_8[0x14];     // +8
    Tuple *first;           // +0x1c
    Tuple *end;             // +0x20
};struct FLOWGRAPH {
    BLOCK *first;           // +0
    BLOCK *last;            // +4
};
struct tagFUNC {
    char field_0[8];
    FLOWGRAPH *fg;          // +8
    char field_c[0xd8];
    unsigned flags_e4;      // +0xe4
};

extern __declspec(thread) int tls_db2c;      // EH_StateCount
extern __declspec(thread) _eh_info *tls_db40; // EH_Stack
extern __declspec(thread) _eh_info *tls_db34; // EH_ReturnUDT
extern __declspec(thread) _eh_info *tls_db50[32]; // EHInfo_Hash
void reinit_ehinfo();
int __fastcall NumOPPOPSTATE(Tuple *, int, int);
int __fastcall NumOPDTORACTION(Tuple *, int, int);

enum {
    OPRET = 0x528,
    OPCALL = 0x545,
    OPDTORACTION = 0x579,
    OPPUSHSTATE = 0x57a,
    OPPOPSTATE = 0x57b,
    OPDTOREND = 0x57c,
    OPNEWSTATE = 0x581,
    OPINLINESTART = 0x5a3,
    OPINLINEEND = 0x5a4,
};

struct EHAux {
    Tuple *f00;             // 0x00
    void *f04;              // 0x04
    unsigned flags08;       // 0x08
};
static EHAux *aux(Tuple *t) { return (EHAux *)t->field_3c; }

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;         // +0x20
};

int __fastcall EhSyncWalk(tagFUNC *f, int arg)
{
    unsigned mayThrow = 0;
    unsigned sawDead = 0;
    int depth = 0;
    int first = 1;
    int noCall = 0;
    unsigned ret = 0;
    _eh_info *udt;
    Tuple *p;
    Tuple *nextT;
    Tuple *end = f->fg->last->end;

    reinit_ehinfo();
    p = f->fg->first->first->next;
    udt = tls_db34;
    if (p != end) {
        do {
            nextT = p->next;
            switch (p->opcode) {
            case OPRET:
                if (depth != 0) {
                    depth--;
                    if (--udt->field_30 == 0) {
                        if (arg == 0) {
                            if (!(udt->flags & 0x800))
                                mayThrow = 1;
                            else {
                                sawDead = 1;
                                udt->flags &= ~0x400u;
                            }
                        } else if (udt->flags & 0x400) {
                            tls_db34 = 0;
                            udt = 0;
                        }
                    }
                }
                break;
            case OPCALL:
                if (arg == 0 && noCall == 0) {
                    tagSYMBOL *callee = Tuple::GetCallFeSym(p);
                    if (!callee || !(callee->flags & 0x800)) {
                        _eh_info *e;
                        for (e = tls_db40; e && !(e->flags & 0x800); e = e->stackNext)
                            e->flags |= 0x800;
                        if (udt)
                            udt->flags |= 0x800;
                    }
                }
                break;
            case OPPUSHSTATE: {
                _eh_info *e = (_eh_info *)aux(p)->f04;
                if ((e->flags & 0xff) == 4) {
                    if (first) {
                        e->field_30 = e->handler->refs;
                        first = 0;
                    }
                    depth++;
                } else {
                    ehstate_push(e);
                    e->field_30 = e->field_2c;
                }
                if (arg == 0)
                    e->flags = (e->flags & ~0x800u) | 0x400;
                else if (e->flags & 0x400) {
                    Tuple::Remove(p, 0);
                    udt = tls_db34;
                }
                break;
            }
            case OPDTOREND:
            case OPPOPSTATE:
            case OPDTORACTION: {
                int r;
                if (p->opcode == OPDTOREND)
                    p = (Tuple *)aux(p)->f00;
                if ((aux(p)->flags08 & 7) == 2)
                    r = NumOPPOPSTATE(p, arg, 0);
                else
                    r = NumOPDTORACTION(p, 0, arg);
                udt = tls_db34;
                if (r != -1) {
                    if (arg == 0) {
                        mayThrow |= r & 1;
                        sawDead |= ((unsigned)r >> 1) & 1;
                    }
                    if (aux(p)->f00 == 0) {
                        if (p->opcode == OPDTORACTION) {
                            Tuple *q;
                            for (q = p->next; q->opcode != OPDTOREND || aux(q)->f00 != p; q = q->next)
                                ;
                            Tuple::Remove(q, 0);
                        }
                        if (p->dst) {
                            Tuple *use;
                            Tuple *u = Tuple::FindUseSym(p, (tagSYM *)p->dst->sym, &use);
                            Tuple::RemoveSrc(u, use);
                            Tuple::RemoveDst(p, p->dst);
                        }
                        Tuple::Remove(p, 0);
                        udt = tls_db34;
                    }
                }
                break;
            }
            case OPNEWSTATE:
                if (arg == 0) {
                    _eh_info *e = (_eh_info *)aux(p)->f04;
                    if (!(e->flags & 0x800))
                        mayThrow = 1;
                    else {
                        e->flags &= ~0x400u;
                        sawDead = 1;
                    }
                }
                break;
            case OPINLINESTART:
                if (((tagSYMBOL *)p->reg)->flags & 0x800)
                    noCall++;
                break;
            case OPINLINEEND:
                if (((tagSYMBOL *)p->reg)->flags & 0x800)
                    noCall--;
                break;
            }
            p = nextT;
            ret = mayThrow;
        } while (nextT != end);
    }
    if (arg == 0 && sawDead == 0)
        f->flags_e4 &= ~0x40000u;
    return ret;
}
