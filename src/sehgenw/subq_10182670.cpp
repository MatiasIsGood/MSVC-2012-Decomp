// @ 0x10182670 open 86% other: rebuilt from the 2005 source (sehgenw.c) and the 17.00 listing; the EH state machine details, the opcode mapping and the profile block placement still differ
// WvmEhStatesToTryFaults: turn the EH state numbers of the instructions into fault
// try / fault markers. The 2005 source (sehgenw.c) has the old shape.
#include "tuple.h"
#include <malloc.h>

struct tagLOOPFIELD { char field_0[0x18]; };
struct tagBLOCK { char field_0[0x1c]; Tuple *first; Tuple *end; };
struct tagFG { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagFG *fg;
    char field_c[0xd8];
    unsigned field_e4;      // e4
};
struct EHState {
    int state;
    EHState *next;
};
struct EhLink {
    int field_0;
    char *field_4;
    char field_8[8];
    char *field_10;
    int field_14;
    unsigned char field_18;
};
#define AUX(t) ((EhLink *)(t)->field_3c)
extern int security_cookie;
extern EHState *stateStack;
void WvmEhRealignClauses(tagFUNC *);
void WvmEhgSetUnknownEhState(tagFUNC *);
void WvmEhgPropagateEhState(tagFUNC *);
Tuple *WvmEhStateChange(int, Tuple *, int);
void WvmPushTCState(Tuple *);
void WvmPopTCState();
void WvmSplitTryFault(Tuple *, Tuple *, Tuple *);
Tuple *WvmTryEnclosedBy(Tuple *, Tuple *);
Tuple *FindNextInstr(Tuple *);
Tuple *FindPrevInstr(Tuple *);
Tuple *FindPrevLabelOrInstr(Tuple *);
void *getmem(unsigned, unsigned);
void __fastcall chkstk(unsigned);

void __fastcall WvmEhStatesToTryFaults(tagFUNC *f)
{
    struct LNODE { LNODE *next; Tuple *t; };
    Tuple *t;
    Tuple *next;
    Tuple *end;
    int state = 0;
    int cur = -1;
    LNODE *list = 0;
    int curTry = 0;

    WvmEhRealignClauses(f);
    WvmEhgSetUnknownEhState(f);
    if (f->field_e4 & 0x200000)
        WvmEhgPropagateEhState(f);
    end = f->fg->last->end;
    t = f->fg->first->first->next;
    if (t != end) {
        do {
            next = t->next;
            switch (t->opcode) {
            case 0x54d: {
                Tuple *nx;
                Tuple *pv;
                for (nx = next; nx && !(nx->flags & 1); nx = nx->next)
                    ;
                for (pv = t->prev; pv && !(pv->flags & 1); pv = pv->prev)
                    ;
                if (nx && pv && pv->field_2c != 0) {
                    LNODE *n = (LNODE *)_alloca(8);
                    n->next = list;
                    n->t = t;
                    list = n;
                }
                break;
            }
            case 0x579:
                Tuple::Free(t->src);
                t->src = 0;
                Tuple::Remove(t, 0);
                break;
            case 0x57d: {
                if (t->field_2c != cur && (f->field_e4 & 0x200000) && t->field_2c != -2) {
                    curTry = (int)WvmEhStateChange(cur, t, t->field_2c);
                    cur = t->field_2c;
                }
                EhLink *a = AUX(t);
                WvmPushTCState(*(Tuple **)(*(char **)((char *)a->field_10 + 8) + 0x18));
                t->field_2c = curTry;
                state = curTry;
                break;
            }
            case 0x57e: {
                if (t->field_2c != cur && (f->field_e4 & 0x200000) && t->field_2c != -2) {
                    curTry = (int)WvmEhStateChange(cur, t, t->field_2c);
                    cur = t->field_2c;
                }
                WvmPushTCState(*(Tuple **)((char *)AUX(t)->field_4 + 0x18));
                t->field_2c = curTry;
                state = curTry;
                Tuple *p = FindNextInstr(t);
                if (p->opcode == 0x54d) {
                    Tuple *q = p;
                    do
                        q = FindNextInstr(q);
                    while (q->opcode == 0x579);
                    p = q;
                }
                Tuple *p2 = FindNextInstr(p);
                p2->field_2c = curTry;
                next = p2->next;
                break;
            }
            default:
                if (t->flags & 1) {
                    if (t->field_2c != cur && (f->field_e4 & 0x200000) && t->field_2c != -2) {
                        state = (int)WvmEhStateChange(cur, t, t->field_2c);
                        cur = t->field_2c;
                        curTry = state;
                    }
                    t->field_2c = state;
                    if (t->opcode == 0x57f || t->opcode == 0x589) {
                        stateStack = stateStack->next;
                        t->field_2c = state;
                        Tuple *p;
                        for (p = t->next; p && !(p->flags & 1); p = p->next)
                            ;
                        next = p->next;
                        p->field_2c = state;
                    }
                }
                break;
            }
            t = next;
        } while (next != end);
        if (cur != -1) {
            Tuple *p;
            for (p = f->fg->last->end; p; p = p->prev)
                if ((p->flags & 1) || p->kind == 0x1a)
                    break;
            WvmEhStateChange(cur, p, -1);
        }
    }
    int again;
    do {
        again = 0;
        for (LNODE *l = list; l; l = l->next) {
            Tuple *lab = l->t;
            Tuple *p;
            int st;
            Tuple *br;
            for (p = lab->prev; p && !(p->flags & 1); p = p->prev)
                ;
            while (p->opcode == 0x57b)
                for (p = p->prev; p && !(p->flags & 1); p = p->prev)
                    ;
            st = p->field_2c;
            for (void **bl = (void **)*(void ***)&lab->field_28; bl && st; bl = (void **)*bl) {
                br = (Tuple *)bl[3];
                if (br->kind == 0x1a)
                    br = (Tuple *)br->field_24;
                if (br->opcode != 0x579 && br->opcode != 0x578) {
                    Tuple *s;
                    for (s = br->field_2c ? (Tuple *)br->field_2c : 0; s; s = s->field_2c ? (Tuple *)s->field_2c : 0)
                        if (s == (Tuple *)st)
                            break;
                    if (s == 0 || s != (Tuple *)st) {
                        WvmSplitTryFault(br, (Tuple *)bl, lab);
                        again = 1;
                        p = FindPrevInstr(br);
                        while (p->opcode == 0x57b)
                            for (p = p->prev; p && !(p->flags & 1); p = p->prev)
                                ;
                        st = p->field_2c;
                    }
                }
            }
        }
    } while (again);
}

