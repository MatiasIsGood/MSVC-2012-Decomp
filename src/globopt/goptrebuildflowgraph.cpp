// Builds the flow graph and loops again and enters the assignments in the hash table when asked to.
enum tagMEMPOOL { POOL_NONE };
struct tagSYM;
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
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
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
struct tagBLOCK { tagBLOCK *next; char field_4[0x14]; unsigned flags; Tuple *first; Tuple *last; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; char field_c[0x3c]; int firstLine; };

void freemem(tagMEMPOOL);
void FgBuildFlowGraph(tagFUNC *, int);
void FgLoopRecog(tagFUNC *, int);
int PogoFgAnnotateFlowGraph(tagFUNC *);
tagSYM *HshEnterAssign(Tuple *, unsigned char);
void HshCompareAssertion(Tuple *);
struct TLSBLOCK { char field_0[0xde50]; unsigned char changed; char field_de51[0x1073c - 0xde51]; int pogo; char field_10740[0xc]; int rebuilding; };
extern __declspec(thread) TLSBLOCK tls_0;
// @ 0x10164e90 forced 0,2,4,12,5,11,6,8,10,7,9/1,3; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void GoptRebuildFlowGraph(tagFUNC *func, unsigned char rehash)
{
    freemem((tagMEMPOOL)9);
    if (tls_0.pogo == 2)
        tls_0.rebuilding = 1;
    FgBuildFlowGraph(func, 0);
    FgLoopRecog(func, 0);
    if (tls_0.pogo == 2) {
        tls_0.rebuilding = 0;
        PogoFgAnnotateFlowGraph(func);
    }
    if (rehash)
        for (Tuple *t = func->blocks->head->first; t; t = t->next) {
            if (t->opcode == 0x510)
                HshEnterAssign(t, 0);
            else if (t->opcode == 0x53d)
                HshCompareAssertion(t);
        }
    tls_0.changed = 0;
}
