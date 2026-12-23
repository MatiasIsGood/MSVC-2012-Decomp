// String comparison intrinsic: inspects the two string operands and emits the
// compare sequence.

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[8];
    int kind;               // +8
};

class Tuple {
public:
    void *vtable;           // +0
    Tuple *next;            // +4
    unsigned long opcode;   // +8
    unsigned char kind;     // +c
    unsigned char flags;    // +d
    unsigned char field_e;  // +e
    unsigned char condition;// +f
    TupleType type;         // +10
    char field_14[0x10];    // +14
    tagSYM *sym;            // +24
    tagSYM *reg;            // +28
    char field_2c[4];       // +2c
    Tuple *src, *dst;       // +30, +34
    char field_38[0x10];    // +38
    unsigned short intrinNum;   // +48
};

extern const TupleType g_103fa5c8, g_103fa5cc;
extern int FWvmSafe;
extern __declspec(thread) int tls_dcf4;

bool __fastcall GetStringConst(Tuple *t, bool isWide, const unsigned char **outBytes, unsigned int *outLen);

// @ 0x1014ff60 open 6% partial: no 2005 counterpart; only the entry (intrinNum 0xa5 test, wide flag, GetStringConst loop over the two operands) is transcribed, the instruction-emitting body is not reconstructed
Tuple *__fastcall CgiStringCompare(Tuple *t, Tuple ** const args, int *result)
{
    int wide = 0;
    const TupleType *regType = &g_103fa5cc;
    if (t->intrinNum != 0xa5) {
        regType = &g_103fa5c8;
        wide = 1;
    }
    (void)regType;
    (void)result;
    if (tls_dcf4 != 0 && !FWvmSafe) {
        const unsigned char *bytes;
        unsigned len;
        int i = 0;
        do {
            if (GetStringConst(args[i], wide != 0, &bytes, &len))
                break;
            i++;
        } while (i < 2);
    }
    return t;
}
