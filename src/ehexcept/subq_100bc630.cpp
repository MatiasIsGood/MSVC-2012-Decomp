// @ 0x100bc630 open 79% layout: full-body 2012 reconstruction from the listing (2005 reference source ported to the 2012 helper names/structs); the profiled block order, register assignment and several helper-call shapes still differ, and the cold ICE / InsertBefore / MakeTmpReg(0x54f) paths are laid out inline here.
// build: /Oy
// canon_OPDTORACTION (ehexcept.obj): expands an OPDTORACTION tuple into OPNEWSTATE /
// OPDTORACTION groups, flag tests, the leave / catch-return that ends the scope, and the
// closing pragmas.
class Tuple;
class TupleType;
struct tagSYM;
struct tagSYMBOL;

struct EHAUX {
    int f00;             // +00
    void *f04;           // +04
    unsigned flags08;    // +08
    void *f0c;           // +0c
    void *f10;           // +10
    void *f14;           // +14
    void *f18;           // +18
};
struct EHNODE {
    EHNODE *next;        // +00
    Tuple *data;         // +04
};
struct EHLIST {
    void *data;          // +00
    EHLIST *next;        // +04
    EHLIST *tail;        // +08
    EHLIST *prev;        // +0c
};
struct EHINFO {
    EHINFO *hashNext;    // +00
    EHINFO *next;        // +04
    EHINFO *outer;       // +08
    EHINFO *original;    // +0c
    unsigned kindFlags;  // +10
    int state;           // +14
    int previousState;   // +18
    Tuple *list;         // +1c
    int f20;             // +20
    int flag;            // +24
    tagSYM *flagSym;     // +28
    int f2c;             // +2c
    int f30;             // +30
    void *handler;       // +34
    char f38[0xc];
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;            // +00
    Tuple *next;             // +04
    int opcode;              // +08
    unsigned char kind;      // +0c
    unsigned char flags;     // +0d
    unsigned char field_e;   // +0e
    unsigned char condition; // +0f
    TupleType type;          // +10
    int field_14;            // +14
    Tuple *prev;             // +18
    int field_1c;            // +1c
    unsigned short line;     // +20
    unsigned short field_22; // +22
    int field_24;            // +24
    int field_28;            // +28
    int field_2c;            // +2c
    Tuple *src;              // +30
    Tuple *dst;              // +34
    int field_38;            // +38
    int field_3c;            // +3c
    int field_40;            // +40
    int field_44;            // +44

    static Tuple *__fastcall MakeExcept(unsigned long, TupleType);
    static void __fastcall InsertListAfter(Tuple *, Tuple *);
    static void __fastcall InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall Remove(Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static Tuple *__fastcall MakePragma(unsigned long);
    static Tuple *__fastcall MakeTmpReg(TupleType);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *,
                                        Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *__fastcall MakeTmpBinary(unsigned long, TupleType, Tuple *);
    static Tuple *__fastcall MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *);
    static Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall CopyUniqueList(Tuple *, Tuple **);
    static void __fastcall SetLinenumbers(Tuple *, Tuple *);
    static Tuple *__fastcall GetListTail(Tuple *);
    static Tuple *__fastcall GetListHead(Tuple *);
    static void __fastcall Unlink(Tuple *);
};

extern __declspec(thread) char tls_0[];
extern TupleType g_103fa54c;
extern char g_1003d878[];

EHINFO *ehstate_pop();
void ehstate_push(EHINFO *);
EHLIST *ehlist_add(EHLIST *, EHINFO *);
char *getmem(unsigned, unsigned);
tagSYMBOL *newlabel();
void __fastcall assert(char *, int);

#define ICE(n) assert(g_1003d878, n)

// expand the destructor action `t`: run the destructors of the states it names, as
// OPNEWSTATE / OPDTORACTION groups with flag tests, then the leave / catch-return and
// the closing pragmas.
Tuple *__fastcall canon_OPDTORACTION(Tuple *t)
{
    EHAUX *a = (EHAUX *)t->field_3c;
    int left = a->f00;                 // states still to unwind
    unsigned flags = a->flags08;
    int unwindOnly = flags & 0x20;
    Tuple *tail = 0;
    EHINFO *catchState = 0;
    int groupCount = 0;
    EHLIST *states = 0;
    Tuple *groups = 0;
    Tuple *first = 0;
    EHNODE *nodes = 0;
    EHNODE *nodeTail = 0;
    EHINFO *st;
    EHINFO *cur;
    char *tls = tls_0;
    Tuple *result = t->next;
    unsigned tag = flags & 7;

    if (!*(EHINFO **)(tls + 0xdb40))
        ICE(0x5d0);
    st = *(EHINFO **)(tls + 0xdb40);
    cur = unwindOnly ? st->outer : st;
    for (;;) {
        unsigned fl;
        *(EHINFO **)(tls + 0xdb40) = cur;
        if (!st)
            ICE(0x5d8);
        fl = st->kindFlags;
        if ((fl & 0xff) == tag) {
            if (!(fl & 0x200)) {
                // the state belongs to this group
                Tuple *x = Tuple::MakeExcept(0x581, g_103fa54c);
                EHNODE *nd;
                states = ehlist_add(states, st);
                st->f2c++;
                groupCount++;
                x->field_3c = (int)getmem(0, 0x1c);
                ((EHAUX *)x->field_3c)->f04 = st;
                if (tail)
                    Tuple::InsertListAfter(tail, x, 0);
                if (!first)
                    first = x;
                nd = (EHNODE *)getmem(0, 8);
                if (nodes)
                    nodeTail->next = nd;
                else
                    nodes = nd;
                nodeTail = nd;
                nd->data = x;
                tail = x;
            } else if (groupCount != 0) {
                // a flagged state ends the group
                Tuple *x = Tuple::MakeExcept(0x57b, *(TupleType *)(tls + 0xdca0));
                Tuple *y;
                if (first->prev)
                    Tuple::InsertBefore(first, x);
                else {
                    x->next = first;
                    first->prev = x;
                }
                x->field_3c = (int)getmem(0, 0x1c);
                ((EHAUX *)x->field_3c)->f04 = groups;
                ((EHAUX *)x->field_3c)->flags08 = flags;
                ((EHAUX *)x->field_3c)->f00 = groupCount;
                ((EHAUX *)x->field_3c)->f10 = nodes;
                y = Tuple::MakeExcept(0x57c, g_103fa54c);
                Tuple::InsertListAfter(tail, y, 0);
                y->field_3c = (int)getmem(0, 0x1c);
                ((EHAUX *)y->field_3c)->f00 = (int)x;
                nodes = 0;
                groupCount = 0;
                first = 0;
                for (;;) {
                    Tuple *nx = (Tuple *)((EHAUX *)x->field_3c)->f04;
                    ((EHAUX *)x->field_3c)->f04 = states;
                    if (!nx)
                        break;
                    x = nx;
                }
                groups = 0;
                states = 0;
                tail = y;
            }
            if (!(st->kindFlags & 0x100)) {
                // plain state: splice in its tuple list
                Tuple *list = unwindOnly ? st->list : Tuple::CopyUniqueList(st->list, 0);
                Tuple *p;
                if (unwindOnly)
                    st->list = 0;
                for (p = list; p; p = p->next)
                    p->line = *(unsigned short *)(tls + 0xdcbc);
                if (tail)
                    Tuple::InsertListAfter(tail, list, 0);
                for (tail = list; tail->next; tail = tail->next)
                    ;
            } else {
                // flag variable: if (flag & bit) { flag &= ~bit; list }
                Tuple *prevTail = tail;
                Tuple *lt = Tuple::MakeLabel(newlabel());
                Tuple *tmp = Tuple::MakeTmpReg(g_103fa54c);
                Tuple *ins = Tuple::MakeTmpBinary(0x531, g_103fa54c,
                                Tuple::MakeSym(0x4fc, g_103fa54c, st->flagSym));
                Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103fa54c, ins->dst,
                                Tuple::MakeIntConst(g_103fa54c, 0));
                Tuple *br = Tuple::MakeBranch(0x546, 1, t, cmp->dst, cmp,
                                Tuple::InsertListAfter, cmp);
                Tuple *clr = Tuple::MakeBinary(0x531, g_103fa54c,
                                Tuple::MakeSym(0x4fc, g_103fa54c, st->flagSym),
                                Tuple::MakeSym(0x4fc, g_103fa54c, st->flagSym),
                                Tuple::MakeIntConst(g_103fa54c, ~st->flag),
                                Tuple::InsertListAfter, br);
                Tuple *list = unwindOnly ? st->list : Tuple::CopyUniqueList(st->list, 0);
                if (unwindOnly)
                    st->list = 0;
                Tuple::SetLinenumbers(list, 0);
                Tuple::InsertListAfter(clr, list, 0);
                Tuple::InsertListAfter(Tuple::GetListTail(list), lt, 0);
                tail = lt;
            }
        } else if ((fl & 0xff) == 1) {
            left++;
            catchState = st;
        } else {
            Tuple *prevTail = tail;
            int skip = 0;
            if ((fl & 0xff) == 6) {
                left++;
                if (st->list->field_40 == 0 ||
                    (*(unsigned char *)&((EHAUX *)((Tuple *)st->list->field_28)->field_3c)->f18 & 1) ||
                    (tail && tail->opcode == 0x548))
                    skip = 1;
            }
            if (!skip) {
                Tuple *x;
                if (groupCount != 0) {
                    x = Tuple::MakeExcept(0x57b, g_103fa54c);
                    Tuple::InsertBefore(first, x);
                    x->field_3c = (int)getmem(0, 0x1c);
                    ((EHAUX *)x->field_3c)->f04 = groups;
                    ((EHAUX *)x->field_3c)->flags08 = flags;
                    ((EHAUX *)x->field_3c)->f00 = groupCount;
                    ((EHAUX *)x->field_3c)->f10 = nodes;
                    groups = x;
                    nodes = 0;
                    groupCount = 0;
                    first = 0;
                }
                while (groups) {
                    Tuple *nx = (Tuple *)((EHAUX *)groups->field_3c)->f04;
                    ((EHAUX *)groups->field_3c)->f04 = states;
                    groups = nx;
                }
                states = 0;
                {
                    Tuple *tmp = Tuple::MakeTmpReg(g_103fa54c);
                    x = Tuple::MakeBranch((fl & 0xff) == 6 ? 0x54f : 0x548, 0, tmp,
                                    prevTail ? (void (__fastcall *)(Tuple *, Tuple *))Tuple::InsertListAfter : 0,
                                    prevTail);
                }
                tail = x;
            }
        }
        if (--left < 1) {
            if (catchState)
                ehstate_push(catchState);
            if (tail) {
                Tuple *head;
                Tuple *y;
                if (groupCount != 0) {
                    Tuple *g = Tuple::MakeExcept(0x57b, g_103fa54c);
                    if (first->prev)
                        Tuple::InsertBefore(first, g);
                    else {
                        g->next = first;
                        first->prev = g;
                    }
                    g->field_3c = (int)getmem(0, 0x1c);
                    ((EHAUX *)g->field_3c)->f04 = groups;
                    ((EHAUX *)g->field_3c)->flags08 = flags;
                    ((EHAUX *)g->field_3c)->f00 = groupCount;
                    ((EHAUX *)g->field_3c)->f10 = nodes;
                    y = Tuple::MakeExcept(0x57c, g_103fa54c);
                    Tuple::InsertListAfter(tail, y, 0);
                    y->field_3c = (int)getmem(0, 0x1c);
                    ((EHAUX *)y->field_3c)->f00 = (int)g;
                    groups = g;
                    tail = y;
                }
                while (groups) {
                    Tuple *nx = (Tuple *)((EHAUX *)groups->field_3c)->f04;
                    ((EHAUX *)groups->field_3c)->f04 = states;
                    groups = nx;
                }
                for (head = tail; head->prev; head = head->prev)
                    ;
                Tuple::InsertListAfter(t, head, 0);
                y = Tuple::MakePragma(0x5a7);
                Tuple::InsertAfter(t, y);
                y = Tuple::MakePragma(0x5a8);
                Tuple::InsertAfter(tail, y);
                Tuple::Remove(t);
                return result;
            }
            ((EHAUX *)t->field_3c)->f04 = states;
            return result;
        }
        if (!unwindOnly) {
            st = st->outer;
            cur = *(EHINFO **)(tls + 0xdb40);
        } else {
            cur = (*(EHINFO **)(tls + 0xdb40))->outer;
            st = *(EHINFO **)(tls + 0xdb40);
        }
    }
}
