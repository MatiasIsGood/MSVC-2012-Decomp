// @ 0x100c3d80 open 74%
// get_local_base_reg: the base register symbol and displacement of a local-variable operand.
struct tagSYM;
class Tuple;
struct tagFUNC;

class Tuple {
public:
    void *vtable;              // 0
    Tuple *next;               // 4
    int opcode;                // 8
    char pad_c[0x18];
    tagSYM *sym;               // 24
    char pad_28[4];
    tagSYM *indirectSym;       // 2c
    char pad_30[8];
    int field_38;              // 38
    char pad_3c[6];
    unsigned char field_42;    // 42
};

struct tagSYM {
    char field_0[8];
    int field_8;               // 8
    Tuple *field_c;            // c
    char field_10[0x18];
    int offset;                // 28
};

struct tagFUNC {
    char field_0[0x50];
    int field_50;              // 50
    char field_54[4];
    int field_58;              // 58
    unsigned char field_5c;    // 5c
    char field_5d[0x17];
    tagSYM *field_74;          // 74
    tagSYM *field_78;          // 78
    char field_7c[0x44];
    int field_c0;              // c0
    char field_c4[0x20];
    unsigned field_e4;         // e4
    unsigned field_e8;         // e8
};

struct TlsState {
    char pad_0[0xdccc];
    tagFUNC *func;             // dccc
    char pad_dcd0[0x113f4 - 0xdcd0];
    unsigned char *regs;       // 113f4
};
extern __declspec(thread) TlsState tls_0;

static __forceinline int bit7(Tuple *t) { return t->field_42 >> 7; }

tagSYM *__fastcall get_local_base_reg(Tuple *t, long *out)
{
    tagSYM *base;
    tagSYM *reg;
    int disp = 0;
    int d;

    if (t->opcode == 0x4fc) {
        base = t->sym;
        disp += base->offset;
        if (base->field_8 == 5 || bit7(base->field_c->next))
            reg = tls_0.func->field_78;
        else
            reg = tls_0.func->field_74;
    } else {
        base = t->indirectSym;
        disp = t->field_38 + base->offset;
        reg = tls_0.func->field_74;
    }

    if (tls_0.func->field_58 == 0) {
        if (!(tls_0.func->field_e4 & 0x80000) && (tls_0.func->field_e8 & 0x4000000)) {
            if (!(tls_0.func->field_5c & 1)) {
                tagSYM *sp = (tagSYM *)((char *)tls_0.regs + 6 * 0x64);
                if (reg != sp) {
                    d = disp - tls_0.func->field_c0;
                    if ((unsigned)(disp + 0x80) > 0xff && (unsigned)(d + 0x80) <= 0xff) {
                        disp = d;
                        reg = sp;
                    }
                }
            }
        }
    } else {
        d = disp - tls_0.func->field_50;
        if ((unsigned)(disp + 0x80) <= 0xff) {
            if ((unsigned)(d + 0x80) <= 0xff) {
                reg = (tagSYM *)((char *)tls_0.regs + tls_0.func->field_58 * 0x64);
                disp = d;
            }
        }
    }
    if (out)
        *out = disp;
    return reg;
}
