// Finds an instruction with a known region that can run just before a label.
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
    static Tuple *FindPrevInstr(Tuple *);
    static int HasFallThrough(Tuple *);
};
Tuple *RgnBacktrackFromInstrForRgnTup(Tuple *);
// @ 0x101e4160 exact
Tuple *RgnBacktrackFromLabelForRgnTup(Tuple *label)
{
    Tuple *prev = Tuple::FindPrevInstr(label);
    int falls = prev ? Tuple::HasFallThrough(prev) : 0;
    Tuple *found;
    if (falls) {
        found = RgnBacktrackFromInstrForRgnTup(prev);
        if (found)
            return found;
    }
    for (Tuple *ref = label->src; ref; ref = ref->next) {
        Tuple *branch = ref->branch;
        if (branch->kind == 0x1d)
            branch = branch->instr;
        found = RgnBacktrackFromInstrForRgnTup(branch);
        if (found)
            return found;
    }
    return 0;
}
