// @ 0x100cf840 open 80%
// wpabu.obj: whether an intrinsic call cannot alias its operands.

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    int type;                       // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    int field_1c;                   // 0x1c
    int field_20;                   // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[0x10];            // 0x38
    unsigned short intrinNum;       // 0x48
};

extern __declspec(thread) int tls_123f4;
int __fastcall WpaBUInstrHasNoAlivePtrResults(Tuple *);
int __fastcall WpaTupIsWvmNoAliasIntrinsicCall(Tuple *, int);

int __fastcall WpaTupIsNoAliasIntrinsicCall(Tuple *t, int pos)
{
    if (t->kind != 0x12)
        return 0;
    switch (t->intrinNum) {
    case 0xa3:
    case 0xa4:
    case 0xa6:
    case 0xac:
    case 0xad:
    case 0x34b:
    case 0x34c:
    case 0x34e:
    case 0x35b: {
        int result = 1;
        if (pos == 1) {
            if (!WpaBUInstrHasNoAlivePtrResults(t))
                result = 0;
        }
        return result;
    }
    case 0xa5:
    case 0xa7:
    case 0xaa:
    case 0x34d:
    case 0x34f:
        return 1;
    default:
        if (!tls_123f4)
            return 0;
        if (!WpaTupIsWvmNoAliasIntrinsicCall(t, pos))
            return 0;
        return 1;
    }
}

