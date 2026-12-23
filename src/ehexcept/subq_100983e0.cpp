// @ 0x100983e0 open 80% regalloc: reconstructed from the 2005 source (MSVC-2005-Decomp/c2/ehexcept.c:2198) with the 2012 helper names from the listing (analyze_dtorlist, EhSyncCheckDead, EhSyncCleanDtor, EhgUpdateEhState, ehstate_pop/push, ehlist_add, new_copy_ehinfo, MakeExcept(0x579), MscRevList<_eh_list>, Remove, getmem(0,0x1c)); frame differs (orig sub esp,0x28, ours 0x30), registers differ, and the profiled cold piece is laid out inline here
// Numbering / syncing the states a destructor action unwinds (ehexcept.obj).
class Tuple;

struct EHAUX {
    void *f00;         // +0
    void *f04;         // +4
    unsigned flags08;  // +8
    void *f0c;         // +c
};
struct EHNODE {
    Tuple *data;       // +0
    EHNODE *next;      // +4
};
struct EHLIST {
    void *data;        // +0
    EHLIST *next;      // +4
};
struct EHINFO {
    int f00;           // +0
    int f04;           // +4
    void *f08;         // +8
    EHINFO *orig;      // +c
    unsigned kindFlags; // +10
    int state;         // +14
    EHINFO *outer;     // +18
    int parentState;   // +1c
    int f20, f24, f28, f2c, f30;
};

class Tuple {
public:
    void *vtable;      // +0
    Tuple *next;       // +4
    int opcode;        // +8
    unsigned char kind; // +c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int f10, f14;
    Tuple *prev;       // +18
    int f1c, f20, f24, f28, f2c, f30, f34, f38;
    EHAUX *aux;        // +3c
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) EHINFO *tls_db40;
extern TupleType g_103fa54c;

EHLIST *__fastcall analyze_dtorlist(EHLIST *, int);
int __fastcall EhSyncCheckDead(Tuple *, EHINFO *);
void __fastcall EhSyncCleanDtor(Tuple *, EHINFO *, EHLIST *);
Tuple *__fastcall EhgUpdateEhState(int, int, EHINFO *, Tuple *);
void __fastcall Remove(Tuple *);
EHLIST *__fastcall ehlist_add(EHLIST *, EHINFO *);
EHINFO *__fastcall ehstate_pop();
void __fastcall ehstate_push(EHINFO *);
EHINFO *__fastcall new_copy_ehinfo(EHINFO *);
Tuple *__fastcall MakeExcept(unsigned long, TupleType);
char *__fastcall getmem(unsigned, unsigned);
void __fastcall InsertAfter(Tuple *, Tuple *);
template<class T> T *__fastcall MscRevList(T *);
void __cdecl assert(int, int);

int __fastcall NumOPDTORACTION(Tuple *t, int numbering, int sync)
{
    EHAUX *a = t->aux;
    unsigned kind = a->flags08 & 7;
    EHNODE *nodes = (EHNODE *)a->f0c;
    EHLIST *lst;
    Tuple *end = 0;
    EHINFO *top;
    EHINFO *st = 0;
    int onTop = 1;
    unsigned sawNum = 0, sawUnnum = 0;
    Tuple *p;

    lst = analyze_dtorlist((EHLIST *)a->f04, (int)a->f00);
    if (!numbering) {
        a->f04 = lst;
    } else {
        for (p = t; p; p = p->next)
            if (p->opcode == 0x57c && p->aux->f00 == t) {
                end = p;
                break;
            }
        Remove(t);
    }
    if (lst == 0) {
        if (numbering)
            end->aux->f04 = tls_db40;
        return -1;
    }
    top = tls_db40;
    do {
        void *key;
        for (;;) {
            for (;;) {
                st = onTop ? top : st->outer;
                if ((st->kindFlags & 0xff) != 6)
                    break;
                onTop = 0;
            }
            key = st->orig ? st->orig : st;
            if (lst->data == key)
                break;
            if (kind != (st->kindFlags & 0xff)) {
                EHINFO *s0 = top;
                EHLIST *popped = 0;
                int before = s0->state;
                top = top->outer;
                do {
                    EHINFO *nx = top->outer;
                    tls_db40 = nx;
                    if (!numbering) {
                        top->f30--;
                        if (!sync) {
                            if (t->opcode == 0x510 && top->f2c < 2 && (top->kindFlags & 0x800))
                                top->kindFlags &= ~0x400u;
                            if (!(top->kindFlags & 0x400))
                                sawUnnum = 1;
                            else
                                sawNum = 1;
                        } else {
                            EhSyncCleanDtor(t, top, lst);
                        }
                    } else {
                        top->f2c--;
                    }
                    lst = lst->next;
                    popped = ehlist_add(popped, top);
                    top = tls_db40;
                } while (lst);
                if (!numbering) {
                    ehstate_push(top);
                    return sawUnnum * 2 | sawNum;
                }
                EHINFO *copy = new_copy_ehinfo(s0);
                Tuple *push = MakeExcept(0x579, g_103fa54c);
                Tuple *x;
                Tuple *prevX;
                Tuple *res;
                int n = 0;
                push->aux = (EHAUX *)getmem(0, 0x1c);
                push->aux->f04 = copy;
                InsertAfter(nodes->data->prev, push);
                ehstate_push(copy);
                popped = MscRevList(popped);
                while (popped->next) {
                    EHINFO *c2;
                    Tuple *pp;
                    popped = popped->next;
                    c2 = new_copy_ehinfo((EHINFO *)popped->data);
                    pp = MakeExcept(0x579, g_103fa54c);
                    pp->aux = (EHAUX *)getmem(0, 0x1c);
                    pp->aux->f04 = c2;
                    InsertAfter(nodes->data->prev, pp);
                    ehstate_push(c2);
                    n++;
                }
                x = nodes->data;
                prevX = x->prev;
                Remove(x);
                nodes = nodes->next;
                res = EhgUpdateEhState(before, tls_db40->state, tls_db40, prevX);
                res->aux->f00 = (void *)1;
                res->aux->f0c = tls_db40;
                top = tls_db40;
                for (; n != 0; n--) {
                    EHINFO *e2 = top;
                    x = nodes->data;
                    prevX = x->prev;
                    tls_db40 = e2->outer;
                    Remove(x);
                    nodes = nodes->next;
                    res = EhgUpdateEhState(e2->state, e2->parentState, e2, prevX);
                    res->aux->f00 = (void *)1;
                    res->aux->f0c = e2->outer;
                    top = tls_db40;
                }
                tls_db40 = top;
                end->aux->f04 = top;
                return -1;
            }
            onTop = 0;
        }
        {
            int cnt = (numbering ? st->f2c : st->f30) - 1;
            if (cnt == 0) {
                if (onTop) {
                    top = top->outer;
                    tls_db40 = top;
                } else {
                    top = st->outer;
                    onTop = 1;
                    tls_db40 = top;
                }
            } else {
                onTop = 0;
            }
            if (!numbering) {
                st->f30 = cnt;
                if (!sync) {
                    if (t->opcode == 0x510 && st->f2c < 2 && (st->kindFlags & 0x800))
                        st->kindFlags &= ~0x400u;
                    if (!(st->kindFlags & 0x400))
                        sawUnnum = 1;
                    else
                        sawNum = 1;
                } else {
                    EhSyncCleanDtor(t, st, lst);
                    top = tls_db40;
                }
            } else {
                Tuple *x = nodes->data;
                Tuple *prevX = x->prev;
                Tuple *res;
                st->f2c = cnt;
                Remove(x);
                nodes = nodes->next;
                res = EhgUpdateEhState(st->state, st->parentState, st, prevX);
                top = tls_db40;
                res->aux->f00 = (void *)1;
                res->aux->f0c = st->outer;
            }
            lst = lst->next;
        }
    } while (lst);
    if (numbering) {
        end->aux->f04 = top;
        return -1;
    }
    return sawUnnum * 2 | sawNum;
}
