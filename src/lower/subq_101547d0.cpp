// @ 0x101547d0 open 0%
struct tagFUNC;
class Tuple;

class Tuple {
public:
    void *field_0;
    Tuple *next;        // +4
    int opcode;         // +8
    unsigned char kind; // +0xc
    unsigned char flags; // +0xd
    char pad_e[2];
    unsigned field_10;  // +0x10
    int field_14;       // +0x14
    Tuple *prev;        // +0x18
    char pad_1c[8];
    int field_24;       // +0x24
    Tuple *field_28;    // +0x28
    Tuple *field_2c;    // +0x2c
    Tuple *src;         // +0x30
    Tuple *dst;         // +0x34
    int field_38;       // +0x38
    int field_3c;       // +0x3c
    int field_40;       // +0x40
    int field_44;       // +0x44
};

// The generic lowering step: turn one high-level tuple into its low-level form.
Tuple *LoConvert(Tuple *t)
{
    Tuple *result = t;

    if (t->kind == 0xe) {
        if (t->field_10)
            result = t;
    }
    return result;
}
