// Adds flow graph nodes for the labels of a do loop's parts.
struct tagDOLOOP;
struct tagGRAPHNODE;
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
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
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagGRAPHNODE *node; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; tagDOLOOP *parts; };
    Tuple *field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};
struct tagGRAPH;
struct tagGRAPHNODE {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
    char field_24[0x88];
    Tuple *loop;
};
struct tagDOLOOP { char field_0[0x24]; Tuple *test; Tuple *init; Tuple *body; };
struct tagFUNC { char field_0[8]; tagGRAPH *graph; };
tagGRAPHNODE *GrAddNode(tagGRAPH *graph);
// @ 0x10044b00 forced 0,12,1,3,8,11,4,5,6,7,9,10,13/2; frame align pad
void VNF_IncrementalUpdateFlowGraphForDoLoopWorker(tagFUNC *func, Tuple *loop, Tuple *list)
{
    tagGRAPHNODE *node = 0;
    for (; list; list = list->next) {
        unsigned char kind = list->kind;
        if (kind == 0x1f) {
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, list, list->parts->init);
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, list, list->parts->test);
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, list, list->parts->body);
        } else if (kind == 0x19) {
            if (list->node) {
                if (node)
                    node->last = list;
                node = GrAddNode(func->graph);
                node->first = list;
                node->loop = loop;
                list->node = node;
            }
        }
        if (list->kind == 0x19 && !list->node)
            node->last = list;
    }
}
