// Packs a tuple's opcode into the store-combine opcode space.
struct tagSYM;

class Tuple {
public:
    int field_0;             // 0x00
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    char field_d[3];
    struct TupleType { unsigned bits; } type;  // 0x10
    int field_14;            // 0x14
    Tuple *prev;             // 0x18
    int field_1c;            // 0x1c
    int line;                // 0x20
    tagSYM *sym;             // 0x24
    int field_28;            // 0x28
    int field_2c;            // 0x2c
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;      // 0x08
};

int __fastcall MscIsTupCopy(Tuple *t);
int __fastcall MscIsMisAligned(Tuple *t, int flag);
int __fastcall MscIsFloatOrVectorConstant(Tuple *t, int);

// @ 0x10171740 open 42%
unsigned long __fastcall PpSsaGetPackedOpcode(Tuple *t, int flag)
{
    unsigned long op = t->opcode;
    unsigned long result = 0x4f6;
    int one = 1;
    switch (op) {
    case 0x294:
    case 0x296:
        result = 0x294;
        break;
    case 0x295:
    case 0x297:
        result = 0x295;
        break;
    case 0x166:
        result = 0x164;
        break;
    case 0x167:
    case 7:
        result = 0x165;
        break;
    case 0x79:
        result = 0x77;
        break;
    case 0x2a1:
        result = 0x29f;
        break;
    case 0x2a2:
        result = 0x2a0;
        break;
    default:
        if (MscIsTupCopy(t)) {
            int base = (t->type.bits >> 12) & 0x1f;
            if ((one << base) & 0x1e)
                result = 0x13b;
        } else if (t->src->kind != 1) {
            if (MscIsMisAligned(t->src, flag)) {
                if (MscIsFloatOrVectorConstant(t->src, 0))
                    result = 0x13d;
                else
                    result = 0x15f;
            }
        }
        break;
    }
    return result;
}
