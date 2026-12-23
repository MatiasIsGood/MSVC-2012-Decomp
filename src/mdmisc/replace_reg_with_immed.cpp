// Whether a register operand of an instruction can become an immediate (mdmisc.obj).
class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size in bytes
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char field_c[4];
    TupleType type;                 // 0x10
    unsigned char field_14[8];
    unsigned field_1c;              // 0x1c
    unsigned char field_20[8];
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
};

struct FuncOptions {
    unsigned char field_0[0x398];
    unsigned char field_398;        // 0x398
};
extern __declspec(thread) FuncOptions *tls_850;

// The size in bytes, read as 16 bits as the original does.
#define SIZE_OF(t) (*(unsigned short *)&(t)->type.bits & 0xfff)

// @ 0x101a5250 open 76%
int MdmCanReplaceRegWithImmed(Tuple *t, Tuple *leaf, Tuple *immed)
{
    __int64 value = immed->ival;
    if (value < -0x80000000LL || value > 0x7fffffffLL)
        return 0;
    if (leaf->field_1c & 0x80)
        return 0;
    switch (t->opcode) {
    case 3:
    case 0xa:
    case 0x16d:
    case 0x4b8:
    case 0x4cf:
        if (t->src->next != leaf)
            return 0;
        // A 16-bit immediate changes the length of the instruction unless it fits in a byte.
        if (!(tls_850->field_398 & 0x40) && SIZE_OF(immed) != 2 && SIZE_OF(leaf) == 2 &&
            (signed char)immed->ival != (int)immed->ival)
            return 0;
        return 1;
    case 0x21a:
    case 0x4a2:
    case 0x4a4:
        // A shift count has to be less than the width.
        if (t->src->next != leaf)
            return 0;
        if (value <= 0 || value >= (int)(SIZE_OF(leaf) * 8))
            return 0;
        return 1;
    case 0x13b:
        if (!(tls_850->field_398 & 0x40) && SIZE_OF(immed) != 2 && SIZE_OF(leaf) == 2)
            return 0;
        return 1;
    }
    return 0;
}
