// DPCCodeEmitter declarations and expression emission.
enum BASE_TYPE_ID_TYPE { BT_INVALID };
struct tagBV;
struct tagFBVNEXTPOS { unsigned field_0, field_4, field_8, field_c; tagBV *bv; };
unsigned char FbvTestBit(tagBV *, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
struct tagBLOCK;
struct tagSYMLIST;
struct tagSYM {
    char pad[0x18];
    int field_18;                       // 0x18
    char pad_1c[0x34];
    unsigned flags;                     // 0x50
};
struct CaseLabel {
    char pad[0x28];
    tagBLOCK *block;                    // 0x28
};
struct CaseRange {
    int field_0;
    CaseRange *next;
    char pad_8[8];
    int low, high;                       // 0x10, 0x14
    CaseLabel *label;                    // 0x18
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad_d[3];
    unsigned type;
    int field_14;
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;                         // 0x24
    tagSYMLIST *effects;                 // 0x28
    int field_2c;
    Tuple *src, *dst;
    int field_38;
    CaseLabel *target;                   // 0x3c
    CaseRange *cases;                    // 0x40

    bool HasSymbol() const { return ((1u << kind) & 6) != 0; }
    __forceinline bool NeedsDecl() const { return HasSymbol() && sym->field_18; }
};
struct tagLOOP {
    char pad[8];
    tagLOOP *parent;
    char pad_c[8];
    tagBLOCK *first, *last;
};
struct Pred {
    char pad[8];
    tagBLOCK *block;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    Pred *pred;
    char pad_c[0x10];
    Tuple *first, *last;                  // 0x1c, 0x20
    char pad_24[0x88];
    tagLOOP *loop;                        // 0xac
    char pad_b0[8];
    unsigned number;                      // 0xb8
};
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC { char pad[8]; Blocks *blocks; };
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
    template<class T, class Alloc> class vector {
    public:
        void push_back(const T &);
    };
}
struct EmissionInfo {
    char pad[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines;
    int field_80;
    Tuple *current;                       // 0x84
};
extern "C" EmissionInfo *sub_102342d0();
extern char g_1003dda8[];
extern char g_1003ddc8[];
extern char g_10019430[];
extern char g_1003dddc[];
extern char g_1003dde4[];
extern char g_1003de3c[];
extern char g_1003de14[];
extern char g_1003de44[];
extern char g_1003da08[];
extern char g_1003de18[];
extern char g_1002d548[];
extern char g_1003de2c[];
extern char g_1003de50[];
extern char g_1003de00[];
extern char g_1003de08[];
extern char g_1003de10[];
extern char g_1003de20[];
extern char g_1003de34[];
extern char g_1003a644[];
extern char g_1003da20[];
extern char g_1003a648[];
extern char g_1002853c[];
extern char g_1003afdc[];
extern char g_1003de5c[];

class DPCCodeEmitter {
public:
    DPCCodeEmitter(tagFUNC*);
    void CollectControlFlowInformation();
protected:
    struct CFInfo {
        tagBLOCK *block;
        int field_4;
        tagBV *children;
        int loopHead;                    // 0xc
        int loopEnd;                     // 0x10
        int needsFlag;                   // 0x14
        int field_18;
        int predecessors;                // 0x1c
        int successors;
        int branchKind;
        unsigned target;
        tagBLOCK *closing;
    };
    class TextBuffer {
        char pad[0xc4];
    public:
        template<class T> void Append(T);
        void NewLine();
        void __cdecl Format(const char *, ...);
    };
    struct Methods {
        char pad[8];
        void (__thiscall *beginBlock)(DPCCodeEmitter *, unsigned);
    };
    Methods *methods;
    int field_4;
    tagFUNC *func;
    Tuple *current;
    int field_10;
    EmissionInfo *info;
    TextBuffer buf;                       // 0x18
    CFInfo *flow;                         // 0xdc
    char pad_e0[8];
    int field_e8;
    char pad_ec[0xc];
    int field_f8;

    static Tuple *GetLastInstrTup(tagBLOCK *);
    static int IsTuplePtr(Tuple *);
    void SetCurrentTuple(Tuple *);
    void GenSideEffects(tagSYMLIST *);
    void GenVarUse(Tuple *, int, int, int);
    void GenVarDecl(Tuple *, int);
    int GenAssignmentOperator(Tuple *);
    __forceinline void EndLine() {
        info->lines->push_back(current);
        buf.NewLine();
    }
    __forceinline void Line(char *text) {
        buf.Append(text);
        EndLine();
    }
    __forceinline void SetFlag(unsigned n, char *value) {
        buf.Format(g_1003ddc8, n);
        buf.Append(g_10019430);
        Line(value);
    }
    __forceinline void EmitChild(CFInfo *parent, unsigned n) {
        GenBlock(flow[n].block);
        SetCurrentTuple(sub_102342d0()->current);
        FbvClrBit(parent->children, n);
    }
    __forceinline void EmitCase(CFInfo *parent, unsigned n) {
        if (flow[n].predecessors == 1) {
            if (FbvTestBit(parent->children, n))
                EmitChild(parent, n);
        } else if (flow[n].needsFlag) {
            SetFlag(n, g_1003de18);
        }
        Line(g_1002d548);
        Line(g_1003de2c);
    }
    void GenTagOp(Tuple*);
    void GenOp(Tuple*, int);
    void GenOpCmp(Tuple*, int, int, int);
    void GenBlock(tagBLOCK*);
    template<int N> void GenMemoryOp(Tuple*, unsigned int, unsigned int, BASE_TYPE_ID_TYPE, unsigned int);
};

// @ 0x1022d4b0 open 89% inline: statement helpers, memory operation arguments and block traversal spills differ
void DPCCodeEmitter::GenBlock(tagBLOCK *block)
{
    unsigned number = block->number;
    CFInfo *cf = &flow[number];
    tagBV *children = cf->children;
    int loopHead = cf->loopHead;
    if (loopHead) {
        SetCurrentTuple(sub_102342d0()->current);
        current = GetLastInstrTup(block);
        methods->beginBlock(this, number);
        buf.Format(g_1003dda8, number);
        EndLine();
        SetFlag(number, g_1003dddc);
        for (tagBLOCK *b = block->loop->first; b != block->loop->last->next; b = b->next) {
            tagLOOP *loop = b->loop;
            if ((loop != block->loop || block->loop->first == b) && loop->first == b &&
                loop->parent == block->loop && flow[b->number].needsFlag) {
                buf.Format(g_1003dde4, b->number);
                buf.Append(g_10019430);
                Line(g_1003dddc);
            }
        }
    }
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        SetCurrentTuple(t);
        switch (t->kind) {
        case 0x16:
            if (field_f8 && t->opcode == 0x599) {
                SetCurrentTuple(sub_102342d0()->current);
                GenSideEffects(t->effects);
                SetCurrentTuple(t);
            }
            break;
        case 0x13: {
            CaseLabel *fallback = t->target;
            Tuple *selector = t->src;
            buf.Append(g_1003de3c);
            GenVarUse(selector, 1, 0, 0);
            Line(g_1003de14);
            SetCurrentTuple(sub_102342d0()->current);
            for (CaseRange *r = t->cases; r; r = r->next) {
                unsigned n = r->label->block->number;
                int high = r->high;
                for (int i = r->low; i <= high; ++i) {
                    buf.Format(g_1003de44, i);
                    EndLine();
                }
                Line(g_1003da08);
                EmitCase(cf, n);
            }
            if (fallback) {
                Line(g_1003de50);
                Line(g_1003da08);
                EmitCase(cf, fallback->block->number);
            }
            Line(g_1002d548);
            break;
        }
        case 0x11: {
            int conditional = 0;
            int kind = cf->branchKind;
            unsigned op = t->opcode;
            if (t->target || op == 0x54d ||
                (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af)) {
                Tuple *cmp = t->prev;
                if (cmp->opcode == 0x53d && cmp->src->type != 0x5008 && t->src->next->sym == cmp->dst->sym &&
                    !IsTuplePtr(cmp->src) && !IsTuplePtr(cmp->src->next)) {
                    buf.Append(g_1003de00);
                    if (kind == 1)
                        GenOpCmp(cmp, cmp->dst->NeedsDecl(), 1, 1);
                    else
                        GenOpCmp(cmp, cmp->dst->NeedsDecl(), 0, 1);
                } else {
                    buf.Append(g_1003de08);
                    if (kind == 1)
                        buf.Append(g_1003de10);
                    GenVarUse(t->src->next, 1, 0, 0);
                }
                Line(g_1003de14);
                conditional = 1;
            } else if (op == 0x54e) {
                kind = 1;
            }
            unsigned n = kind == 3 || kind == 2 || cf->successors == 1 ? cf->target : number + 1;
            if (flow[n].needsFlag)
                SetFlag(n, g_1003de18);
            if (kind == 3) {
                if (!cf->loopEnd)
                    Line(g_1003de20);
            } else if (kind == 2) {
                if (!cf->loopEnd)
                    Line(g_1003de2c);
            } else if (flow[n].predecessors == 1) {
                EmitChild(cf, n);
            }
            if (cf->successors == 2) {
                n = kind == 3 || kind == 2 ? number + 1 : cf->target;
                if (flow[n].needsFlag) {
                    Line(g_1002d548);
                    Line(g_1003de34);
                    SetFlag(n, g_1003de18);
                }
                if (kind == 1 && flow[n].predecessors == 1) {
                    Line(g_1002d548);
                    Line(g_1003de34);
                    EmitChild(cf, n);
                }
            }
            if (conditional)
                Line(g_1002d548);
            break;
        }
        case 0x10: {
            Tuple *dst = t->dst;
            if (dst->HasSymbol() && (dst->sym->flags & 1)) {
                if (dst->NeedsDecl())
                    GenVarDecl(dst, 1);
                GenVarUse(dst, 0, 1, 0);
                int close = GenAssignmentOperator(dst);
                GenVarUse(t->src, 1, 0, 0);
                buf.Append(g_1003a644);
                Tuple *left = t->src->next;
                Tuple *right = left->next;
                if (IsTuplePtr(left))
                    GenVarUse(left, 1, 1, 0);
                else
                    buf.Append(g_1003da20);
                buf.Append(g_1003a648);
                if (IsTuplePtr(right))
                    GenVarUse(right, 0, 1, 0);
                else
                    buf.Append(g_1003da20);
                if (close)
                    buf.Append(g_1002853c);
                Line(g_1003afdc);
            }
            if (dst->NeedsDecl())
                GenVarDecl(dst, 0);
            int mode = 0;
            if (field_e8 && t->field_2c)
                mode = 1;
            GenVarUse(dst, 0, 0, 0);
            int close = GenAssignmentOperator(dst);
            GenVarUse(t->src, 1, 0, 0);
            buf.Append(g_1003a644);
            GenVarUse(t->src->next, 1, 0, mode);
            buf.Append(g_1003a648);
            GenVarUse(t->src->next->next, 1, 0, mode);
            if (close)
                buf.Append(g_1002853c);
            Line(g_1003afdc);
            break;
        }
        case 0xc: case 0xd: case 0x12: {
            unsigned op = t->opcode;
            Tuple *dst = t->dst;
            if (op == 0x510 || op == 0x525) {
                if (dst->kind == 6) {
                    GenMemoryOp<1>(t, 0, 0, BT_INVALID, 0);
                    break;
                }
                if (t->src->kind == 6) {
                    if (dst->NeedsDecl() && (dst->sym->flags & (op == 0x510 ? 1 : 4)))
                        GenVarDecl(dst, 1);
                    if (dst->NeedsDecl())
                        GenVarDecl(dst, 0);
                    GenMemoryOp<0>(t, 0, 0, BT_INVALID, 0);
                    break;
                }
            }
            GenTagOp(t);
            if (dst && !dst->NeedsDecl())
                GenOp(t, 0);
            else
                GenOp(t, 1);
            break;
        }
        }
    }
    if (!cf->branchKind && number != func->blocks->last->number && flow[number + 1].needsFlag) {
        SetCurrentTuple(GetLastInstrTup(block));
        SetFlag(number + 1, g_1003de18);
    }
    if (cf->loopEnd)
        flow[block->loop->first->number].closing = block;
    if (loopHead && cf->closing) {
        SetCurrentTuple(GetLastInstrTup(cf->closing));
        Line(g_1002d548);
        cf->closing = 0;
    }
    tagFBVNEXTPOS pos;
    for (unsigned long n = FbvNextEx(children, &pos); n != -1UL; n = FbvNextEx(0, &pos)) {
        tagBLOCK *child = flow[n].block;
        int guard = 0;
        if (flow[n].needsFlag && !flow[n].loopHead) {
            guard = 1;
            if (flow[n].predecessors == 1)
                SetCurrentTuple(GetLastInstrTup(child->pred->block));
            else
                SetCurrentTuple(sub_102342d0()->current);
            buf.Format(g_1003de5c, child->number);
            EndLine();
        }
        GenBlock(child);
        if (guard)
            Line(g_1002d548);
        if (loopHead && cf->closing) {
            SetCurrentTuple(GetLastInstrTup(cf->closing));
            Line(g_1002d548);
            cf->closing = 0;
        }
    }
}
