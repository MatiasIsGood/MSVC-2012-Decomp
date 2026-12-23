// @ 0x101b3260 open 61% regalloc: hot-path call sequence reconstructed from the listing (MakeTmpVar, MakeUnary 0x13b, MakeIndir 0x4fe, LoForceOprToType, MakeBinary, Volatilize, MakeTmpReg + MakeUnary 0x278 tail, MakeSymSet/AppendSrc/AppendDst/MakePhysReg 0x161 epilogue); prologue frame still differs (original `and esp,-8; sub esp,0x34`, ours `sub esp,0x1c`), registers differ throughout, and the 64-bit signed-division block (original cold piece at 102d4446) is only approximated
// CgiBitTest: lowers a bit-test intrinsic into a memory bit test (cgintrin.obj).
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    tagBLOCK *block;               // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    tagSYM *sym;                   // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    unsigned char field_4a;
};

struct tagSYM {
    char pad_00[0x18];
    Tuple *value;                  // 0x18
};

typedef void (__fastcall *CgiInsertion)(Tuple *, Tuple *);

void __fastcall sub_10111510(Tuple *, Tuple *);                                                    // Tuple::InsertBefore
Tuple *__fastcall sub_100cec10(TupleType);                                                         // Tuple::MakeTmpVar
Tuple *__fastcall sub_100da230(unsigned long, TupleType, Tuple *, Tuple *, CgiInsertion, Tuple *);  // Tuple::MakeUnary
Tuple *__fastcall sub_100643e0(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char); // Tuple::MakeIndir
Tuple *__fastcall sub_10153fe0(Tuple *, TupleType, Tuple *);                                       // LoForceOprToType
Tuple *__fastcall sub_10093630(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, CgiInsertion, Tuple *); // Tuple::MakeBinary
Tuple *__fastcall sub_10099400(Tuple *, int);                                                       // Tuple::Volatilize
Tuple *__fastcall sub_100a7260(TupleType);                                                          // Tuple::MakeTmpReg
Tuple *__fastcall sub_10047d60(unsigned);                                                           // Tuple::MakeSymSet
Tuple *__fastcall sub_100bebc0(Tuple *, Tuple *);                                                   // Tuple::AppendSrc
Tuple *__fastcall sub_100bfc70(Tuple *, Tuple *);                                                   // Tuple::AppendDst
Tuple *__fastcall sub_100ae7a0(TupleType, __int64);                                                 // Tuple::MakeIntConst
Tuple *__fastcall sub_100b0030(unsigned long, TupleType);                                          // Tuple::MakePhysReg
unsigned __fastcall sub_10153c00(Tuple *);                                                          // MscGetSrcPasIndex

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) char *tls_113f4;
extern int FWvmSafe;
extern TupleType g_103fa608;
extern TupleType g_103fa5cc;

Tuple *__fastcall CgiBitTest(Tuple *t, unsigned long op, Tuple **const args, TupleType type)
{
    Tuple *bit = args[1];
    Tuple *base = args[0];
    unsigned size = type.bits & 0xfff;
    __int64 bitpos = *(__int64 *)&base->field_28;
    unsigned pas = 0;

    if (tls_dcf4 && !FWvmSafe)
        pas = sub_10153c00(t);

    Tuple *load = sub_100da230(0x13b, type, sub_100cec10(base->type), base, sub_10111510, t);
    Tuple *leaf;
    if (bit->kind == 7) {
        __int64 elemBits = (__int64)size * 8;
        __int64 elem = bitpos / elemBits;
        __int64 off = bitpos - elem * elemBits;
        Tuple *ind = sub_100643e0(0x4fe, type, 0, 0, (Tuple *)(unsigned long)(elem * size), 0, pas, 0xff);
        leaf = sub_10093630(op, ind->type, ind, ind, sub_100ae7a0(g_103fa5cc, off), sub_10111510, t);
    } else {
        Tuple *ind = sub_100643e0(0x4fe, type, 0, 0, load->dst, 0, pas, 0xff);
        Tuple *bitop = sub_100da230(0x13b, type, sub_100cec10(type), bit, sub_10111510, t);
        Tuple *mask = sub_10153fe0(bitop->dst, type, t);
        if (op == 0x17) {
            *(unsigned *)&ind->block |= 0x100;
            leaf = sub_10093630(op, ind->type, ind, ind, mask, sub_10111510, t);
            if (*(unsigned *)&ind->block & 0x100)
                leaf = sub_10099400(leaf, 0);
        } else {
            leaf = mask;
        }
        if (op == 0x16 && !FWvmSafe) {
            sub_100bebc0(leaf, sub_10047d60(pas));
            if (op != 0x12)
                sub_100bfc70(leaf, sub_10047d60(pas));
        }
        sub_100bfc70(leaf, sub_100b0030(0x161, g_103fa608));
    }
    if (!tls_dcf4 && t->dst && t->dst->kind != 0xb) {
        Tuple *cc = sub_100a7260(g_103fa608);
        cc->sym->value = leaf;
        cc->field_28 = (int)(tls_113f4 + 0x89e4);
        Tuple *r = sub_100da230(0x278, t->dst->type, t->dst, cc, sub_10111510, t);
        sub_100bfc70(leaf, cc);
        return r;
    }
    return leaf;
}
