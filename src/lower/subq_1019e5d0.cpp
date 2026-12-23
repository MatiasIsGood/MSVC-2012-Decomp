// @ 0x1019e5d0 open 25%
// LoMdGetDstRegConstraint: the register constraint of an instruction's destination,
// as a pointer into the thread's register-symbol table (tls_113f4), by opcode and
// by which operand (flag) is asked about.

struct tagSYM;
class Tuple;
struct TupleLayout {
    char field_0[8];
    int opcode;                 // 0x08
    char field_c[4];
    unsigned short type;        // 0x10
};
struct ThreadState {
    char field_0[0x113f4];
    tagSYM *regs;               // 0x113f4
};
extern __declspec(thread) ThreadState tls_0;
extern unsigned g_1003f040[];
tagSYM *__fastcall RegGetSubReg(tagSYM *table, int index);

tagSYM *LoMdGetDstRegConstraint(Tuple *t, int flag)
{
    int opcode = ((TupleLayout *)t)->opcode;
    unsigned short type = ((TupleLayout *)t)->type;
    tagSYM *regs = tls_0.regs;
    int one = 1;

    switch (opcode) {
    case 0x20c:
        if (flag == 0)
            return (tagSYM *)((char *)regs + 0x64);
        if (flag != 1)
            break;
        return (tagSYM *)((char *)regs + 0x2bc);
    case 0x76:
        if (flag == 0)
            return (tagSYM *)((char *)regs + 0x64);
        if (flag != 1)
            break;
        return (tagSYM *)((char *)regs + 0x6a4);
    case 0x70:
        return (tagSYM *)((char *)regs + g_1003f040[flag] * 0x64);
    case 0xf2:
    case 0xf4: {
        unsigned size = type & 0xfff;
        if (size == one)
            return (tagSYM *)((char *)regs + 0xce4);
        if (flag == 0)
            return (tagSYM *)((char *)regs + 0x64);
        if (flag != 1)
            break;
        return RegGetSubReg((tagSYM *)((char *)regs + 0x12c), size * 8);
    }
    case 0x121:
        if (flag != 1)
            break;
        return (tagSYM *)((char *)regs + 0x1324);
    case 0x205:
        if (flag == 0)
            return (tagSYM *)((char *)regs + 0x64);
        if (flag != 1)
            break;
        return (tagSYM *)((char *)regs + 0x320);
    case 0x207:
        if (flag != 0)
            break;
        return (tagSYM *)((char *)regs + 0x64);
    case 0x272:
        return (tagSYM *)((char *)regs + 0x3840);
    case 0x274:
        return (tagSYM *)((char *)regs + 0x708);
    case 0x275:
        if (flag == 0)
            return (tagSYM *)((char *)regs + 0x64);
        if (flag != 1)
            break;
        return (tagSYM *)((char *)regs + 0xdac);
    default:
        break;
    }
    return 0;
}

