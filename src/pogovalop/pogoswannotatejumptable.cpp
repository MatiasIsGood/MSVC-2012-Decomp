// Keeps the profiled values of a switch that are in the range of its jump table.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagBLOCK *phiBlock; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagPROBEINFO { char field_0[0x10]; unsigned *count; __int64 **values; __int64 **counts; };

char *getmem(unsigned, unsigned);
// @ 0x1021c090 forced shrinkwrap off
void PogoSwAnnotateJumpTable(Tuple *t, tagPROBEINFO *result, tagPROBEINFO *profile, long low, long high)
{
    int isSigned = (t->type.bits & 0x1f000) == 0x1000;
    unsigned count = *profile->count;
    if (!count)
        return;
    *result->values = (__int64 *)getmem(0, count * sizeof(__int64));
    *result->counts = (__int64 *)getmem(0, count * sizeof(__int64));
    unsigned kept = 0;
    for (unsigned i = 0; i < count; i++) {
        long value = (long)(*profile->values)[i];
        if (isSigned) {
            if (value < low)
                continue;
            if (value > high)
                break;
        } else {
            if ((unsigned long)value < (unsigned long)low)
                continue;
            if ((unsigned long)value > (unsigned long)high)
                break;
        }
        if ((*profile->counts)[i]) {
            (*result->values)[kept] = value - low;
            (*result->counts)[kept] = (*profile->counts)[i];
            kept++;
        }
    }
    *result->count = kept;
}
