// Handles && and || while reading a statement: turns the pending compare into a
// branch and patches the short-circuit target.
class Tuple {
public:
    char pad_00[4];
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    unsigned char flags;     // 0x0d
    unsigned char field_e;
    unsigned char field_f;   // 0x0f
    unsigned type;           // 0x10
    char pad_14[4];
    Tuple *prev;             // 0x18
    unsigned field_1c;       // 0x1c
    char pad_20[4];
    struct tagSYM *sym;      // 0x24
    char pad_28[8];
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
};

struct tagNODE {
    int op;                  // 0x0
};

struct tagTUPSTACK {
    char field_0[8];
    Tuple *tail;             // 0x08
    unsigned short flags;    // 0x0c
    char field_e[2];
    Tuple *freeList;         // 0x10
    Tuple *post;             // 0x14
    Tuple *field_18;         // 0x18
    Tuple *pre;              // 0x1c
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;              // 0x18
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

extern unsigned char TupCCInverse[];
extern void *g_103ea4cc;
extern char g_1002a820[];
extern __declspec(thread) void *tls_dcc8;

unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **pstk);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *s, int question, int value);
Tuple *__fastcall funcnewlabel(void *func);
Tuple *__fastcall MakeLabel(void *label);
void __fastcall RdrInsertPrelist(tagTUPSTACK *s);
void __fastcall RdrAppendPostList(tagTUPSTACK *s);
void __fastcall InvertCBranch(Tuple *t);
void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int);
void __fastcall InsertListAfter(Tuple *where, Tuple *list);
Tuple *__fastcall GetListTail(Tuple *list);
Tuple *__fastcall MakeBranch(unsigned opcode, unsigned char cc, Tuple *src, Tuple *a, Tuple *b, InsertFn fn, Tuple *where);
__declspec(noreturn) void __cdecl assert(void *expr, int line);

// @ 0x1008bca0 open 81%
void __fastcall RdrShortCircuit(tagTUPSTACK **pstk, Tuple *t, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    if (s->flags & 1) {
        int inv = s->flags & 2;
        if ((!inv && n->op == 0x1b) || (inv && n->op == 0x1c)) {
            Tuple *bl = s->tail;
            Tuple *lbl;
            if (bl->kind == 0x11) {
                if (t == 0)
                    lbl = MakeLabel(funcnewlabel(tls_dcc8));
                else
                    lbl = t;
            } else {
                do
                    bl = bl->prev;
                while (bl->kind == 0x1a);
                lbl = bl->next;
                bl->next = 0;
                lbl->prev = 0;
                if (t != 0) {
                    InsertListAfter(t, lbl);
                    lbl = t;
                }
            }
            if (bl->opcode != 0x546 || s->post != 0)
                assert(g_1002a820, 0x273d);
            InvertCBranch(bl);
            ReplaceBranchTarget(bl, lbl, 0);
            InsertListAfter(bl, s->freeList);
            {
                Tuple *b = 0;
                for (Tuple *l = s->freeList; l != 0; l = l->next)
                    b = l;
                s->tail = b;
            }
            s->freeList = lbl;
            s->flags ^= 2;
        }
        if (s->pre != 0)
            RdrInsertPrelist(s);
    } else {
        unsigned char cc = RdrGetCondCode(pstk);
        int saved = *(int *)&g_103ea4cc;
        Tuple *cmp = RdrTopStackDst(*pstk, 1, saved);
        if (t == 0)
            (*pstk)->freeList = MakeLabel(funcnewlabel(tls_dcc8));
        else
            (*pstk)->freeList = t;
        if ((*pstk)->pre != 0)
            RdrInsertPrelist(*pstk);
        if ((*pstk)->post != 0)
            RdrAppendPostList(*pstk);
        if (n->op == 0x1b) {
            cc = TupCCInverse[cc];
            (*pstk)->flags |= 2;
        } else {
            (*pstk)->flags &= ~2;
        }
        cmp->field_1c &= 0xfffc3fff;
        Tuple *br = MakeBranch(0x546, cc, cmp->sym->def->src, cmp, cmp->sym->def, InsertListAfter,
                               (*pstk)->tail);
        (*pstk)->tail = br;
        (*pstk)->flags |= 1;
        br->field_f = (br->field_f & ~0x20) | ((cmp->field_1c & 1) << 5);
        cmp->field_1c &= ~1;
        if (n->op == 0x1b)
            br->field_f ^= 0x20;
    }
}
