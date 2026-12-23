// Finds the instruction with a known region that can run just before another one.
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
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
    union { TupleType type; Tuple *branch; };
    union { int field_14; Tuple *lastRef; };
    Tuple *prev;
    union { tagBLOCK *block; tagREGION *region; Tuple *instr; };
    int line;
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
    static int HasFallThrough(Tuple *);
    void set_region(tagREGION *);
};
Tuple *RgnBacktrackFromLabelForRgnTup(Tuple *);
// @ 0x101e40f0 exact
Tuple *RgnBacktrackFromInstrForRgnTup(Tuple *t)
{
    if (t->region)
        return t;
    Tuple *prev;
    while ((prev = t->prev) != 0) {
        if (!(prev->flags & 1) && prev->kind != 0x1a)
            continue;
        if (prev->flags & 1 && !Tuple::HasFallThrough(prev))
            return 0;
        if (prev->region)
            return prev;
        if (prev->kind == 0x1a) {
            Tuple *found = RgnBacktrackFromLabelForRgnTup(prev);
            if (found) {
                prev->set_region(found->region);
                return found;
            }
        }
    }
    return 0;
}
