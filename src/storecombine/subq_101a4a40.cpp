// PpSsaStoreForwardingCheckChainTable (storecombine.obj): whether no packed store of the chain
// table forwards over a store it overlaps.
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;                  // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char field_f;          // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    Tuple *def;                     // 0x18
    unsigned field_1c;              // 0x1c
    unsigned short line;            // 0x20
    short field_22;                 // 0x22
    void *sym;                      // 0x24
    void *reg;                      // 0x28
    void *indirect;                 // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long field_38;                  // 0x38
    unsigned char field_3c;         // 0x3c
};
struct Chaintbl {
    int rows;                       // 0x00
    int cols;                       // 0x04
    char field_8[0xb4];             // 0x08
    Tuple *end[10];                 // 0xbc
    Tuple *last;                    // 0xe4
    char field_e8[0x24];            // 0xe8
    Tuple *packed[10];              // 0x10c
};

int PpSsaIsMemLeaf(Tuple *leaf, long *offset);
int PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance);
int ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x101a4a40 open 81%
int PpSsaStoreForwardingCheckChainTable(Chaintbl &table)
{
    for (int i = 1; i < table.cols; ++i) {
        Tuple *packed = table.packed[i];
        if (!packed)
            continue;
        long offset;
        PpSsaIsMemLeaf(packed, &offset);
        Tuple *end = table.end[i];
        for (Tuple *def = end->def; def; def = def->def) {
            if (!(def->flags & 1))
                continue;
            if (def->indirect != end->indirect)
                break;
            for (Tuple *s = def->dst; s; s = s->next) {
                if (!ItfPartialInterf(s, packed) || !PpSsaAreMemsCompatible(s, packed, 0))
                    continue;
                long second;
                PpSsaIsMemLeaf(s, &second);
                if (second > offset) {
                    if (offset + packed->type.size() > second)
                        return 0;
                } else if (second + s->type.size() > offset) {
                    if (second + s->type.size() < offset + packed->type.size())
                        return 0;
                } else {
                    continue;
                }
            }
        }
    }
    return 1;
}
