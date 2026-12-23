// vect_dd.obj: attaches one reference to a loop nest's dependence graph.

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; void *sym; };                  // 0x24
    union { int field_28; void *reg; };                  // 0x28
    union { int field_2c; void *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    char field_38[4];
    Tuple *inlineList;                                  // 0x3c
};

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;                                        // 0xac
};

struct tagDDEdge {
    tagDDEdge *next;
    tagDDEdge *prevIn, *nextIn;
    tagDDEdge *prevOut, *nextOut;
    Tuple *source, *target, *loop;
    int level, count;
    unsigned vector;
    int field_2c, kind;
};

struct EdgeLists {
    tagDDEdge *incoming, *outgoing;
};

struct tagDDReference {
    char field_0[8];
    Tuple *statement;                                   // 0x08
    tagBLOCK *block;                                    // 0x0c
    EdgeLists *edges;                                   // 0x10
};

struct LoopInfo {
    char field_0[0xb3];
    unsigned char field_b3;                             // 0xb3
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagDDReference *__fastcall DD_AllocateReference();
int __fastcall DD_SubscriptNotCanonical(Tuple *t);
void __fastcall DD_MarkNestWithBadDD(Tuple *loop);
void __fastcall DD_RecordInnerLoopUse(void *edge, Tuple *t);
Tuple *__fastcall UseLeaf(Tuple *t);

class DataDependence {
private:
    static void __fastcall DD_AddReferenceToLoopNest(Tuple *def, Tuple *use, tagBLOCK *block);
};

// @ 0x10160880 open 25% partial: the early-exit checks and the reference setup are reconstructed; the loop-level bookkeeping (levels array at loopInfo+0x44, 0x80 entries, UseLeaf/DD_RecordInnerLoopUse) is not
void __fastcall DataDependence::DD_AddReferenceToLoopNest(Tuple *def, Tuple *use, tagBLOCK *block)
{
    tagDDReference *ref = DD_AllocateReference();
    void *levels = getmem(0x21, 8);
    Tuple *loop = block->loop;
    if (!loop)
        return;
    LoopInfo *li = (LoopInfo *)loop->inlineList;
    if (li->field_b3) {
        use->field_14 = 0;
        return;
    }
    if (def == 0 || DD_SubscriptNotCanonical((Tuple *)use->field_14)) {
        DD_MarkNestWithBadDD(loop);
        use->field_14 = 0;
        return;
    }
    ref->statement = use;
    ref->block = block;
    ref->edges = (EdgeLists *)levels;
    *(Tuple **)&ref->field_0[4] = def;
    *(Tuple **)&ref->field_0[0] = 0;
    if (use->opcode == 0x512)
        *(tagDDReference **)&use->src->field_14 = ref;
    levels = 0;
    Tuple *nest = block->loop;
    (void)nest;
}
