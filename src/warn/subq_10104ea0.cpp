// build: /Oy
// @ 0x10104ea0 open 91% regalloc: frame 0x2c vs 0x1c and out kept in edi instead of a stack slot; cold body reconstructed from the listing only
// WrnLookforCrossPtrSuccessPath: follow an uninitialised argument through its uses to a
// cross-pointer success path, collecting the tuples involved in *out.
#include "tuple.h"

struct tagBLOCKLIST {
    Tuple *key;               // 0
    tagBLOCKLIST *next;       // 4
    int field_8;              // 8
};
struct tagTUPLELIST {
    char field_0[12];
};
struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;
};

int WarnIsUninitArgument(Tuple *, Tuple **);
Tuple *FindUse(Tuple *, Tuple **);
int WarnFindMultipleUse(Tuple *, tagSYM *, tagTUPLELIST **);
Tuple *WarnFindNextHresultConstraint(Tuple *, Tuple *);
int CmpLeafs(Tuple *, Tuple *);
void *getmem(int, unsigned);

int __fastcall WrnLookforCrossPtrSuccessPath(Tuple *t, tagBLOCKLIST **out)
{
    Tuple *arg;
    *out = 0;
    if (!WarnIsUninitArgument(t, &arg))
        return *out != 0;
    Tuple *cur = arg;
    if (!cur->dst)
        return 1;
    if (!((1 << cur->dst->kind) & 0x1e))
        return 0;
    Tuple *use = 0;
    if (!FindUse(cur, &use))
        return 1;
    tagBLOCKLIST *list = 0;
    cur = use;
    if (use->opcode == 0x510) {
        cur = use->dst;
        if (!((1 << cur->kind) & 0x1e))
            return 0;
        if (!WarnFindMultipleUse(use, cur->sym, (tagTUPLELIST **)&list))
            return 0;
    }
    __declspec(align(8)) tagBLOCKLIST node;
    node.key = use;
    node.next = list;
    for (tagBLOCKLIST *p = &node; p; p = p->next) {
        Tuple *w = p->key;
        if (!(w->flags & TUPLE_IS_INSTR))
            return 0;
        if (w->opcode != 0x53d)
            return 0;
        Tuple *s = w->src;
        Tuple *u = 0;
        while (s) {
            if (!((1 << s->kind) & 0x1e))
                return 0;
            if (!CmpLeafs(s, cur))
                return 0;
            if (!((1 << s->kind) & 6))
                return 0;
            if (!s->sym->field_18)
                return 0;
            u = s->sym->field_18;
            if (u->opcode != 0x510)
                return 0;
            if (!CmpLeafs(u->dst, cur))
                return 0;
            s = s->next;
        }
        Tuple *r = WarnFindNextHresultConstraint(w, u);
        if (!r)
            return 0;
        tagBLOCKLIST *n = (tagBLOCKLIST *)getmem(8, 0xc);
        n->key = r;
        n->next = *out;
        *out = n;
    }
    return *out != 0;
}






