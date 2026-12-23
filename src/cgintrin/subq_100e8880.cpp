// @ 0x100e8880 open 56% regalloc: helper call shapes (RegGetSubReg/MakeUnary/SymMakeTmpVar/MakeUserAddr) not yet matching; profiled block order
// CgiSetjmp from cgintrin.obj: expands the setjmp intrinsic - builds the
// address of the jmp_buf, the register save and the call record.

struct tagSYM;
struct tagBLOCK;
struct tagSYMBOL;
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
};
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    tagSYM *field_24;               // 0x24
    union { int field_28; tagSYM *reg; };   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char field_38[9];
    unsigned char field_41;         // 0x41
    static Tuple *__fastcall MakeUserAddr(tagSYMBOL *);
};
typedef void (__fastcall *TupleFn)(Tuple *, Tuple *);

extern "C" TupleType g_103fa5bc;
extern "C" int g_103f99a4;          // FWvmSafe
extern __declspec(thread) char tls_0[];

extern "C" Tuple *__cdecl sub_10046c20(TupleType);                                 // LoMakeTmpVarReg
extern "C" tagSYM *__fastcall sub_10066c50(void *, unsigned, int);                  // RegGetSubReg
extern "C" Tuple *__fastcall sub_100da230(unsigned, Tuple *, TupleType, Tuple *, TupleFn, Tuple *); // MakeUnary
extern "C" tagSYM *__cdecl sub_100a7370(TupleType, void *);                         // SymMakeTmpVar
extern "C" Tuple *__fastcall sub_10099320(unsigned, tagSYM *, TupleType);          // MakeReg
extern "C" unsigned __fastcall sub_10146e50(Tuple *);                               // LoMOVorLEA
extern "C" Tuple *__fastcall sub_100b0030(unsigned, TupleType);                    // MakePhysReg
extern "C" void __fastcall sub_10111510(Tuple *, Tuple *);                          // InsertBefore
extern "C" void __fastcall sub_100db600(Tuple *, Tuple *);                          // InsertAfter
extern "C" Tuple *__fastcall sub_100bebc0(Tuple *, Tuple *);                        // AppendSrc
extern "C" Tuple *__fastcall sub_100bfc70(Tuple *, Tuple *);                        // AppendDst
extern "C" Tuple *__fastcall sub_10047d60(unsigned);                                // MakeSymSet
void __fastcall LoAddCallSrcDst(Tuple *);
Tuple *__fastcall LoMakeCall(unsigned, Tuple *, TupleType, Tuple *, Tuple *, Tuple *);

struct CgiOptions {
    char field_0[0xe4];
    unsigned field_e4;             // 0xe4
    unsigned field_e8;             // 0xe8
};

Tuple *__fastcall CgiSetjmp(tagSYMBOL *sym, Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    if (!dst || !((1 << dst->kind) & 6))
        return 0;
    Tuple *tmp = sub_10046c20(dst->type);
    void *stuff = *(void **)(tls_0 + 0x113f4);
    tmp->reg = sub_10066c50((char *)stuff + 0x64, (dst->type.bits & 0xfff) << 3, 0);
    sub_100da230(0x13b, dst, dst->type, tmp, sub_100db600, t);
    tagSYM *s1 = sub_100a7370(g_103fa5bc, (char *)stuff + 0xc8);
    Tuple *reg1 = sub_10099320(0x4fb, s1, g_103fa5bc);
    Tuple *x = *out;
    sub_100da230(sub_10146e50(x), x, g_103fa5bc, reg1, sub_10111510, t);
    tagSYM *s2 = sub_100a7370(g_103fa5bc, (char *)stuff + 0x12c);
    Tuple *reg2 = sub_10099320(0x4fb, s2, g_103fa5bc);
    Tuple *call;
    CgiOptions *opt = *(CgiOptions **)(tls_0 + 0xdccc);
    if (opt->field_e4 & 0x1000)
        return 0;
    if (opt->field_e8 & 0x100)
        return 0;
    sub_100da230(0x13b, reg2, g_103fa5bc, sub_100b0030(5, g_103fa5bc), sub_10111510, t);
    call = LoMakeCall(t->type.bits, dst, t->type, Tuple::MakeUserAddr(sym), reg2, reg2);
    call->field_41 |= 0x10;
    sub_100bebc0(call, reg1);
    sub_100bebc0(call, reg2);
    LoAddCallSrcDst(call);
    if (*(int *)(tls_0 + 0xdcf4) != 0 && g_103f99a4 == 0) {
        Tuple *d = t->dst;
        if (d != 0) {
            if (d->kind == 0xb)
                sub_100bfc70(call, sub_10047d60((unsigned)d->field_24));
            else
                sub_100bfc70(call, sub_10047d60((unsigned)d->next->field_24));
        }
    }
    return call;
}
