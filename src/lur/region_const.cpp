// Whether a leaf keeps its value throughout a loop (lur.obj), and what stands in the way.
enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_KILLED = 0x1d, LUR_MAY_CHANGE = 0x1e };

struct SymbolInfo {
    unsigned char field_0[0x10];
    int field_10;                   // 0x10
};

struct tagSYM {
    unsigned char field_0[8];
    unsigned char storage;          // 0x08
    unsigned char field_9;          // 0x09: bit 1: its address is taken
    unsigned char field_a;          // 0x0a
    unsigned char field_b;
    SymbolInfo *base;               // 0x0c
    unsigned char field_10[8];
    void *field_18;                 // 0x18
    unsigned char field_1c[0x44 - 0x1c];
    unsigned char field_44;         // 0x44
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned char field_8[4];
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[0x18 - 0xe];
    Tuple *udLink;                  // 0x18
    unsigned char field_1c[8];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[0x34 - 0x28];
    Tuple *dst;                     // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *head;                 // 0x14
    tagBLOCK *tail;                 // 0x18
};

class ValidateNoWorkerWrite;
template<class T, class Validate> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern __declspec(thread) unsigned char tls_f5ae;       // variables whose address is taken do not change

int LurStillInLoop(tagLOOP *loop, Tuple *t);
int ItfPartialInterf(Tuple *a, Tuple *b);

static __forceinline int IsRegisterSymbol(tagSYM *sym)
{
    if (sym->base->field_10)
        return 0;
    if (sym->storage == 4 || sym->storage == 5 || sym->storage == 3 || sym->storage == 6)
        return !(sym->field_9 & 2) || !(sym->field_a & 0x80);
    return 0;
}

static __forceinline int IsRegisterLeaf(Tuple *t)
{
    if (NoCodeGenPass.value)
        return t->kind == 1 || (t->kind == 2 && (t->sym->field_44 & 4));
    return t->kind == 1 || (t->kind == 2 && IsRegisterSymbol(t->sym));
}

// @ 0x1008a220 open 79%
int LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, LUR_ANALYSIS_RESULT *result, Tuple **where)
{
    *result = LUR_OK;
    *where = 0;
    if ((1 << t->kind) & 0x180)
        return 1;
    if (IsRegisterLeaf(t) && t->udLink && t->udLink->udLink && !LurStillInLoop(loop, t->udLink->udLink))
        return 1;
    unsigned char known;
    if (((1 << t->kind) & 6) && t->sym->field_18)
        known = 0;
    else
        known = ((1 << t->kind) & 6) ? 1 : 0;
    if (!tls_f5ae)
        known = known && !(t->sym->field_9 & 2);
    if (!known) {
        *result = LUR_MAY_CHANGE;
        return 0;
    }
    for (tagBLOCK *b = loop->head; b != loop->tail->next; b = b->next) {
        for (Tuple *i = b->first->next; i != b->last; i = i->next) {
            if (!(i->flags & 1))
                continue;
            for (Tuple *d = i->dst; d; d = d->next) {
                if (ItfPartialInterf(d, t)) {
                    *result = LUR_KILLED;
                    *where = i;
                    return 0;
                }
            }
        }
    }
    return 1;
}
