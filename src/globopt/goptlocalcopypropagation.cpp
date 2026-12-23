// Turns moves into plain assignments where it can and propagates copies inside the blocks.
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
    union { tagBLOCK *block; unsigned leafFlags; };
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
    static int HasVolatile(Tuple *);
};
struct tagBLOCK { tagBLOCK *next; char field_4[0x14]; unsigned flags; Tuple *first; Tuple *last; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; char field_c[0x3c]; int firstLine; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *owner;
    tagSYM *next;
    char field_14[4];
    Tuple *def;
    Tuple *use;
    unsigned number;
    int size;
    int offset;
    char field_2c[0x10];
    struct KILL *kills;
    char field_40[8];
    int field_48;
};

unsigned long MapOpcode(unsigned long);
unsigned char GoptLocalForwardCopyPropagation(Tuple *);
unsigned char GoptLocalReverseCopyPropagation(Tuple *);
static __forceinline bool AnyVolatile(Tuple *leaf)
{
    for (; leaf; leaf = leaf->next)
        if (Tuple::HasVolatile(leaf))
            return true;
    return false;
}
// @ 0x100623b0 forced 0,1,13~,12,20,24,25,21,22,23,2,5,6,3,4,8,9,10,11~,14,15,16,17,19,7,18; frame align pad
void GoptLocalCopyPropagation(tagFUNC *func)
{
    Tuple *end = func->blocks->tail->last;
    Tuple *next;
    for (Tuple *t = func->blocks->head->first->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x512) {
            if (AnyVolatile(t->src))
                t->opcode = MapOpcode(0x511);
            else
                t->opcode = 0x510;
            Tuple *src = t->src;
            unsigned char kind = src->kind;
            if (kind == 7 || 1 << kind & 0x7e && src->leafFlags & 0x100)
                continue;
        } else if (t->opcode == 0x517) {
            Tuple *dst = t->dst;
            if (1 << dst->kind & 6 && dst->sym->def) {
                Tuple *src = t->src;
                if (1 << src->kind & 6 && src->sym->use)
                    t->opcode = MapOpcode(0x510);
            }
        }
        if (t->opcode == 0x510 && !GoptLocalForwardCopyPropagation(t))
            GoptLocalReverseCopyPropagation(t);
    }
}
