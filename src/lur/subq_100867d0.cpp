// LurLoopIsOneIfIteration: do { if (cond) body } while (once) - the loop body runs at most one iteration.
// @ 0x100867d0 open 91% regalloc: the original keeps loop/lur/br/s0 in edi/esi/ebx/esi and re-reads head->end; ours spills lur and br (frame 0x14 vs 0xc) and hoists n=0 into ebx

enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_KILLED = 0x1d, LUR_MAY_CHANGE = 0x1e };

struct tagBLOCK;
struct tagLUR;
struct tagLOOP;
struct tagSYM;
struct SsrLabel;
struct GREDGE;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char iflags;                               // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    union { Tuple *prev; Tuple *udLink; };               // 0x18
    void *block;                                        // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;                            // 0x22
    union { int field_24; tagSYM *sym; SsrLabel *ssr; }; // 0x24
    union {                                             // 0x28
        int field_28;
        tagSYM *reg;
        tagBLOCK *bb;
        __int64 ival;
        struct { int low; int high; } icon;
    };
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};

struct tagSYM {
    char field_0[8];                                    // 0x00
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    unsigned char field_b;                              // 0x0b
    void *base;                                         // 0x0c
    char field_10[8];                                   // 0x10
    Tuple *def;                                         // 0x18
    char field_1c[4];                                   // 0x1c
    unsigned number;                                    // 0x20
    tagSYM *field_24;                                   // 0x24
};

#pragma pack(push, 1)
struct SsrLabel {
    char field_0[0x37];                                 // 0x00
    Tuple *tuple;                                       // 0x37
};
#pragma pack(pop)

struct GREDGE {
    GREDGE *next_succ;                                  // 0x00
    char field_4[8];                                    // 0x04
    void *dst;                                          // 0x0c
};

struct tagBLOCK {
    char field_0[0xc];                                  // 0x00
    GREDGE *succs;                                      // 0x0c
    char field_10[0xc];                                 // 0x10
    Tuple *first;                                       // 0x1c
    Tuple *end;                                         // 0x20
};

struct tagLUR {
    char field_0[0x44];                                 // 0x00
    Tuple *step;                                        // 0x44
    Tuple *iv;                                          // 0x48
};

struct tagLOOP {
    tagLOOP *next;                                      // 0x00
    tagLOOP *child;                                     // 0x04
    char field_8[8];                                    // 0x08
    void *field_10;                                     // 0x10
    tagBLOCK *head;                                     // 0x14
    tagBLOCK *tail;                                     // 0x18
    char field_1c[0x24];                                // 0x1c
    tagLUR *lur;                                        // 0x40
    char field_44[4];                                   // 0x44
    Tuple *limit;                                       // 0x48
};

extern const unsigned long RegAttrib[];

int __fastcall LurLoopTailIsTrivial(tagLOOP *loop);
int __fastcall LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, LUR_ANALYSIS_RESULT *result,
                                               Tuple **where);

// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int KindIn(unsigned char kind, int mask)
{
    __assume(kind <= 0x1f);
    int found = 1 << kind;
    found &= mask;
    __assume(found >= 0);
    return found;
}

int __fastcall LurLoopIsOneIfIteration(tagLOOP *loop)
{
    tagLUR *lur;
    Tuple *br;
    Tuple *cmp;
    Tuple *s0;
    tagSYM *ivsym;
    GREDGE *e;
    int n, seen;
    Tuple *step;
    LUR_ANALYSIS_RESULT result;
    Tuple *where;

    if (loop->child)
        return 0;
    lur = loop->lur;
    if (!lur)
        return 0;
    step = lur->step;
    if (step->ival != 1 && (step->icon.low & step->icon.high) != -1)
        return 0;
    br = Tuple::FindPrevInstrBB(loop->head->end);
    if (!br)
        return 0;
    if (br->kind != 0x11)
        return 0;
    for (cmp = loop->head->first; cmp != loop->head->end; cmp = cmp->next)
        if ((cmp->iflags & 1) && cmp->opcode != 0x529)
            break;
    if (!(cmp->iflags & 1))
        return 0;
    if (cmp->opcode != 0x53d)
        return 0;
    if (!KindIn((unsigned char)(cmp->type.bits >> 12), 0x1e))
        return 0;
    if ((br->condition & 0x1f) != 2)
        return 0;
    if (br->src->next->sym->field_24->def != cmp)
        return 0;
    ivsym = lur->iv ? lur->iv->sym : 0;
    s0 = cmp->src;
    if (KindIn(s0->kind, 6) && ivsym == s0->sym &&
        LurTupIsRegionConstWithAnalysis(loop, s0->next, &result, &where))
        loop->limit = s0->next;
    else {
        if (!KindIn(s0->next->kind, 6))
            return 0;
        if (ivsym != s0->next->sym)
            return 0;
        if (!KindIn(s0->kind, 6)) {
            if (!KindIn(s0->kind, 0x60))
                return 0;
        }
        if (s0->kind == 1 && s0->reg && s0->reg->kind == 1 && (RegAttrib[s0->reg->number] & 4))
            return 0;
        if (!LurTupIsRegionConstWithAnalysis(loop, s0, &result, &where))
            return 0;
        loop->limit = s0;
    }
    if (loop->tail == ((SsrLabel *)br->src->sym)->tuple->bb) {
        n = 0;
        seen = 0;
        for (e = loop->head->succs; e; e = e->next_succ) {
            if (seen || e->dst == loop->tail)
                seen = 1;
            n++;
        }
        if (n == 2 && seen)
            return LurLoopTailIsTrivial(loop);
    }
    return 0;
}
