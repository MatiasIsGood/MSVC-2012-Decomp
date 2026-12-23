// @ 0x10047870 open 61% other: the register-scanning loop and cold blocks are rebuilt from the listing only; the switch arms, the second xor block and the 0x18 frame are not decoded
// gzmd: RtcMDCheckStackVars. Before the epilog: save what the check clobbers,
// set ecx = ebp and edx = &frame descriptor (or xor edx, edx), call
// _RTC_CheckStackVars@8 (or _RTC_CheckStackVars2@12 with the alloca list
// head), restore, and move the OPEPILOGSTART pragma after the sequence.
// The register-scanning part in the middle is reconstructed from the listing.

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[0x20];
    unsigned number;                // 0x20
    char field_24[0x40];
};

struct tagSYMBOL {
    char field_0[4];
    char *name;                     // 0x04
    char field_8[0x20];
    unsigned long index;            // 0x28
    char field_2c[0xa];
    unsigned char field_36;         // 0x36
};

struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    char field_4[0x70];
    tagSYM *field_74;               // 0x74: &tls register entry
    char field_78[0x40];
    int field_b8;                   // 0xb8
    char field_bc[0x28];
    unsigned field_e4;              // 0xe4
    unsigned field_e8;              // 0xe8
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char,
                           void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *,
                            unsigned, unsigned char);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static void InsertAfter(Tuple *, Tuple *);
    static void MoveAfter(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
};

struct TLSSTATE {
    char field_0[0xe0ec];
    tagSYMBOL *field_e0ec;          // 0xe0ec: alloca list head
    char field_e0f0[0x113f4 - 0xe0f0];
    tagSYM *regs;                   // 0x113f4
    char field_113f8[0x116a4 - 0x113f8];
    int field_116a4;                // 0x116a4
    char field_116a8[0x116b4 - 0x116a8];
    int field_116b4;                // 0x116b4
};
extern __declspec(thread) TLSSTATE tls_0;

extern TupleType g_103fa6dc;
extern TupleType g_103fa6e0;
extern TupleType g_103fa6e4;
extern TupleType g_103fa6e8;
extern TupleType g_103fa6ec;
extern TupleType g_103fa6f0;
extern TupleType g_103fa6f4;
extern char g_1001b3cc[];
extern char g_1003efb0[];

tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
tagSYMBOL *libentry(const char *name, int type, unsigned long flags);

Tuple *__fastcall RtcMDCheckStackVars(tagFUNC *f, Tuple *where, tagSYMBOL *s)
{
    Tuple *w = where;
    Tuple *desc = 0;
    Tuple *call;
    Tuple *p;
    int flag = 0;
    const char *name = g_1001b3cc;

    if (!s || tls_0.field_e0ec) {
        flag = 1;
        name = g_1003efb0;
    }
    if (s) {
        desc = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(s));
        desc->type = g_103fa6dc;
    }
    tagSYM *xmm = MscGetCorrespondingXMMRegister(&tls_0.regs[tls_0.field_116b4], 0);
    w = Tuple::MakeUnary(0x13b, g_103fa6dc, Tuple::MakePhysReg(8, g_103fa6dc),
                         Tuple::MakePhysReg(1, g_103fa6dc), Tuple::InsertAfter, w);
    if (xmm->number == 1) {
        if (!(f->field_e8 & 0x4000000) && f->field_b8 != 0) {
            if (f->field_74 == &tls_0.regs[5] || f->field_74 == &tls_0.regs[6])
                w = Tuple::MakeUnary(0x13b, g_103fa6dc,
                                     Tuple::MakePhysReg(2, g_103fa6dc),
                                     Tuple::MakePhysReg((unsigned long)f->field_74->number,
                                                        g_103fa6dc),
                                     Tuple::InsertAfter, w);
        }
        w = Tuple::MakeUnary(0x114, g_103fa6dc,
                             Tuple::MakePhysReg(2, g_103fa6dc),
                             Tuple::MakeEa(0x4fe, g_103fa6e8, 0, -(long)f->field_b8,
                                           Tuple::MakePhysReg((unsigned long)f->field_74->number,
                                                              g_103fa6e8), 0),
                             Tuple::InsertAfter, w);
    } else {
        for (;;) {
            unsigned long op = xmm->number;
            if (op == 0x6f) {
                w = Tuple::MakeUnary(0x32b, g_103fa6ec,
                                     Tuple::MakeIndir(0x4fe, g_103fa6ec, 0,
                                                      tls_0.field_116a4,
                                                      Tuple::MakePhysReg(5, g_103fa6e8), 0, 6, 0xff),
                                     Tuple::MakePhysReg(0x70, g_103fa6ec),
                                     Tuple::InsertAfter, w);
            } else if (op == 0x8f) {
                w = Tuple::MakeUnary(0x143, g_103fa6e4,
                                     Tuple::MakeIndir(0x4fe, g_103fa6e4, 0,
                                                      tls_0.field_116a4,
                                                      Tuple::MakePhysReg(5, g_103fa6e8), 0, 6, 0xff),
                                     Tuple::MakePhysReg(0x90, g_103fa6e4),
                                     Tuple::InsertAfter, w);
            }
            if (--xmm->number == 0)
                break;
        }
    }
    if (s) {
        w = Tuple::MakeUnary(0x114, g_103fa6dc,
                             Tuple::MakePhysReg(3, g_103fa6dc), desc,
                             Tuple::InsertAfter, w);
    } else {
        Tuple *x = Tuple::MakeBinary(0x2b5, g_103fa6e0,
                                     Tuple::MakePhysReg(0x19, g_103fa6e0),
                                     Tuple::MakePhysReg(0x19, g_103fa6e0),
                                     Tuple::MakePhysReg(0x19, g_103fa6e0),
                                     Tuple::InsertAfter, w);
        Tuple::AppendDst(x, Tuple::MakePhysReg(0x161, g_103fa6f0));
        w = x;
    }
    call = Tuple::MakeCall(0x18, g_103fa6f4, 0,
                           Tuple::MakeCodeAddr(0x505, libentry(name, 0, 0)),
                           4, Tuple::InsertAfter, w);
    Tuple::AppendDst(call, Tuple::MakePhysReg(0x161, g_103fa6f0));
    Tuple::AppendSrc(call, Tuple::MakePhysReg(2, g_103fa6dc));
    Tuple::AppendSrc(call, Tuple::MakePhysReg(3, g_103fa6dc));
    if (flag)
        Tuple::AppendSrc(call, Tuple::MakePhysReg(9, g_103fa6dc));
    w = Tuple::MakeUnary(0x13b, g_103fa6dc, Tuple::MakePhysReg(1, g_103fa6dc),
                         Tuple::MakePhysReg(8, g_103fa6dc), Tuple::InsertAfter, call);
    for (p = where; p; p = p->prev)
        if (p->kind == 0x16 && p->opcode == 0x597) {
            Tuple::MoveAfter(w, p);
            return p;
        }
    return 0;
}
