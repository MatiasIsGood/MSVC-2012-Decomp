// Builds the EH region tree from a function's try/except/finally/filter/catch tuples and stamps each tuple's region.

struct tagMOD;
struct ThreadState {
    char pad_0[0xdcf4];
    int wvm;                                        // 0xdcf4
    char pad_dcf8[0x113f8 - 0xdcf8];
    void *rgnGraph;                                 // 0x113f8
    void *rgnCurrentParent;                         // 0x113fc
};
extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
static __forceinline ThreadState *State()
{
    ThreadState *state = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    __assume(state != 0);
    return state;
}

struct REGION {
    int num;                                        // 0
    int field_4;
    void *end;                                      // 8: the opening tuple
    char pad_c[0x14];
    void *info;                                     // 0x20
    char pad_24[0x14];
    REGION *parent;                                 // 0x38
    void *children;                                 // 0x3c
    unsigned flags44;                               // 0x44
    unsigned flags;                                 // 0x48
    unsigned char kind;                             // 0x4c
};

struct tagFUNC {
    char pad_0[8];
    void *fg;                                       // 8
    char pad_c[0x28 - 0xc];
    void *regions;                                  // 0x28
    void *regionTree;                               // 0x2c
};

struct TUPLE {
    void *vtable;                                   // 0
    TUPLE *next;                                    // 4
    int opcode;                                     // 8
    unsigned char kind;                             // 0xc
    unsigned char iflags;                           // 0xd
    char pad_e[2];
    int field_10;                                   // 0x10
    char pad_14[4];
    TUPLE *prev;                                    // 0x18
    char pad_1c[4];
    void *region;                                   // 0x20?
    char pad_24[4];
    void *eh_aux;                                   // 0x28?
};
enum { TK_LABEL = 0x1a, TK_EHINSTR = 0x12, TK_INTRINSIC = 0xe };

extern int Wvm_flag;
void *__fastcall getmem(int pool, unsigned size);
REGION *__fastcall RgnMakeRegion(int kind, TUPLE *t, int num, REGION *parent);
void __fastcall RgnCreateAndPushTry(int num, TUPLE *t);
void __fastcall RgnCreateAndPushRoot(tagFUNC *f);
void __fastcall RgnPopTry(int unused, TUPLE *t);
void __fastcall RgnPopExcept(TUPLE *t);
void __fastcall RgnPopFinally(TUPLE *t);
TUPLE *__fastcall TupFindPrevLabelOrInstr(TUPLE *t);

static __forceinline void *RgnOrZero(REGION *r)
{
    return State()->wvm != 0 ? 0 : r;
}

// @ 0x10096cf0 open 57%
void __fastcall RgnCreateRegionTree(tagFUNC *f)
{
    int tryNum = 0, exceptNum = 0, filterNum = 0, finallyNum = 0, catchNum = 0;
    ThreadState *tls = State();
    tls->rgnGraph = 0;
    tls->rgnCurrentParent = 0;
    f->regions = 0;
    RgnCreateAndPushRoot(f);
    TUPLE *t = *(TUPLE **)(*(void **)f->fg);        // fg->g.first->first
    if (t == 0) {
        f->regionTree = tls->rgnGraph;
        return;
    }
    REGION *cur = (REGION *)tls->rgnCurrentParent;
    for (;;) {
        switch (t->opcode) {
        case 0x2cf:
        case 0x2df:
            tryNum++;
            RgnCreateAndPushTry(tryNum, t);
            cur = (REGION *)tls->rgnCurrentParent;
            break;
        case 0x2d0:
            t->region = RgnOrZero(cur);
            RgnPopTry(0, t);
            tryNum--;
            cur = (REGION *)tls->rgnCurrentParent;
            break;
        case 0x2e0: {
            if (cur->kind == 8) {
                cur = cur->parent;
                tls->rgnCurrentParent = cur;
                catchNum--;
            }
            catchNum++;
            cur = RgnMakeRegion(8, t, catchNum, cur);
            tls->rgnCurrentParent = cur;
            TUPLE *p = TupFindPrevLabelOrInstr(t);
            if (p->kind == TK_LABEL) {
                for (;;) {
                    p->region = RgnOrZero(cur);
                    TUPLE *q = p->prev;
                    while (q && !(q->iflags & 1) && q->kind != TK_LABEL)
                        q = q->prev;
                    if (!q || (q->iflags & 1))
                        break;
                    p = q;
                }
            }
            break;
        }
        case 0x2e1: {
            REGION *outer = cur->parent->parent;
            TUPLE *p = TupFindPrevLabelOrInstr(t);
            for (;;) {
                if (p->kind != TK_LABEL && !(p->kind == TK_EHINSTR && p->opcode == 0x2f1))
                    break;
                p->region = RgnOrZero(outer);
                TUPLE *q = p->prev;
                while (q && !(q->iflags & 1) && q->kind != TK_LABEL)
                    q = q->prev;
                p = q;
            }
            t->region = RgnOrZero(cur);
            catchNum--;
            tls->rgnCurrentParent = cur->parent;
            tryNum--;
            RgnPopTry(0, t);
            cur = (REGION *)tls->rgnCurrentParent;
            break;
        }
        case 0x2d5:
            cur->flags44 |= 2;
            filterNum++;
            cur = RgnMakeRegion(6, t, filterNum, cur);
            tls->rgnCurrentParent = cur;
            cur->info = t->eh_aux;
            break;
        case 0x2d7:
            filterNum--;
            t->region = RgnOrZero(cur);
            cur = cur->parent;
            tls->rgnCurrentParent = cur;
            if (cur->flags44 & 1) {
                cur = cur->parent;
                tls->rgnCurrentParent = cur;
            }
            break;
        case 0x2d3:
            cur->flags44 |= 1;
            exceptNum++;
            cur = RgnMakeRegion(4, t, exceptNum, cur);
            tls->rgnCurrentParent = cur;
            cur->info = t->eh_aux;
            break;
        case 0x2d4:
            exceptNum--;
            t->region = RgnOrZero(cur);
            RgnPopExcept(t);
            cur = (REGION *)tls->rgnCurrentParent;
            break;
        case 0x2d1:
            finallyNum++;
            cur = RgnMakeRegion(5, t, finallyNum, cur);
            tls->rgnCurrentParent = cur;
            cur->info = t->eh_aux;
            break;
        case 0x2d2:
            finallyNum--;
            t->region = RgnOrZero(cur);
            RgnPopFinally(t);
            cur = (REGION *)tls->rgnCurrentParent;
            break;
        default:
            break;
        }
        if (t->kind == TK_INTRINSIC &&
            (*(int *)((char *)t + 0x14) == 0x6d9 || *(int *)((char *)t + 0x14) == 0x6dc ||
             *(int *)((char *)t + 0x14) == 0x6da))
            cur->flags |= 1;
        if (t->iflags & 1) {
            switch (t->opcode) {
            case 0x2c3:
            case 0x2ca:
            case 0x2d0:
            case 0x2d2:
            case 0x2d4:
            case 0x2d7:
            case 0x2e1:
                break;
            default:
                t->region = RgnOrZero(cur);
            }
        } else if (t->kind == TK_LABEL) {
            t->region = RgnOrZero(cur);
        }
        t = t->next;
        if (t == 0) {
            f->regionTree = tls->rgnGraph;
            return;
        }
    }
}
