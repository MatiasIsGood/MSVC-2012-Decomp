// Redirects scope gotos and scope exits in the flow graph to the blocks they really reach; says whether it changed anything.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
    int field_24;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0xc];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
    char field_8[8];
    unsigned pool;
    int field_14;
    unsigned arcSize;
    int field_1c;
    tagARC *freeArc;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned firstLine;
};
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *target;
    char field_3b[4];
    int refs;
    char field_43[4];
    unsigned short flags;
};
#pragma pack(pop)
// Whether a branch tuple is a conditional jump (or one of the few opcodes that count as one).
static __forceinline bool IsCondJump(Tuple *t)
{
    if (t->field_3c)
        return false;
    unsigned op = t->opcode;
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);
tagARC *__fastcall FgGetScopeGotoArc(Tuple *t);
// @ 0x101ab930 forced 0,7,8,17,18,10,11,1,2,3,21,4,5,9,12,13,14,15,16,6,19/20; counts entry=1000 fill; speed off; reg t290 edx; reg t289 edx
int __fastcall FgFixScopeGotoFlow(tagFUNC *func)
{
    int changed = 0;
    tagBLOCK *b;
    for (b = func->graph->first; b; b = b->next) {
        Tuple *t = b->last->prev;
        if (t && (t->opcode == 0x54b || t->opcode == 0x54c)) {
            tagGRAPHEDGE *edge = GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)((LabelSym *)t->src->sym)->target->start);
            FgAddArc(func, b, FgGetScopeGotoArc(t)->destination);
            GrDeleteEdge((tagGRAPH *)func->graph, edge);
            changed = 1;
        }
    }
    for (b = func->graph->first; b; b = b->next) {
        Tuple *t = b->last->prev;
        if (t->opcode != 0x551)
            continue;
        changed = 1;
        if (t->field_3c) {
            GrDeleteEdge((tagGRAPH *)func->graph, GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)((Tuple *)t->field_3c)->start));
            FgAddArc(func, b, (tagBLOCK *)((Tuple *)t->field_3c)->start);
            tagARC *arc = b->outgoing;
            while (arc->nextOut)
                GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc->nextOut);
        } else
            while (b->outgoing)
                GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)b->outgoing);
    }
    return changed;
}
