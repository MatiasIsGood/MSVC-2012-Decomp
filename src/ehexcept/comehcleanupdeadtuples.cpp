// Removes the instructions that end the try block and the catch blocks of a dead exception handler.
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
    static void RemoveSwitch(Tuple *t);
    static void Remove(Tuple *, int);
};
struct HANDLER {
    char field_0[0x10];
    Tuple *end;
};
struct _eh_try_info {
    _eh_try_info *next;
    char field_4[0x1c];
    Tuple *end;                 // 0x20
    char field_24[0x1c];
    HANDLER *finally;           // 0x40
    int field_44;
    Tuple *tryEnd;              // 0x48
};
Tuple *ExceptPrevInstrOrLab(Tuple *t);
// @ 0x10224f50 forced conv ?RemoveSwitch@Tuple@@SIXPAV1@@Z dead=0
void ComEHCleanupDeadTuples(_eh_try_info *info)
{
    Tuple *t = ExceptPrevInstrOrLab(info->tryEnd);
    Tuple::RemoveSwitch(t);
    Tuple::Remove(t, 0);
    if (info->finally) {
        t = ExceptPrevInstrOrLab(info->finally->end);
        Tuple::RemoveSwitch(t);
        Tuple::Remove(t, 0);
        return;
    }
    for (_eh_try_info *handler = (_eh_try_info *)info->end; handler; handler = handler->next) {
        t = ExceptPrevInstrOrLab(handler->end);
        Tuple::RemoveSwitch(t);
        Tuple::Remove(t, 0);
    }
}
