// mdmisc.obj and lur.obj: shortening a load-immediate, and the linear-address test.
#include "lur.h"
#include "tuple.h"

// ---- shared declarations ------------------------------------------------------------------------------------

struct tagSYM {
    char gap[0x24];
    int bitSize;                                    // 0x24: size of the register in bits
};

// The thread block, from its base.
struct B72Tls {
    char pad_0[0xefc8];
    int field_efc8;                                 // 0xefc8
    char pad_efcc[0xf5ad - 0xefcc];
    unsigned char field_f5ad;                       // 0xf5ad
};
extern __declspec(thread) B72Tls tls_0;

enum LUR_ANALYSIS_RESULT { LAR_None = 0 };

unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int bits, int zero);
unsigned __fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int zero);

extern TupleType g_103fa808;                        // the type of the instruction stream
extern TupleType g_103fa80c;                        // the type a shortened operand gets

int __fastcall LurOpcodeForLinearAddress(Tuple *t);
int __fastcall LurAddressExpressionOfOperandIsLinear(tagLOOP *loop, Tuple *t, __int64 *q);
int __fastcall LurIsLinearIv(tagLOOP *loop, tagSYM *sym, __int64 *out);

static __inline __int64 ConstValue(Tuple *t) { return *(__int64 *)&t->field_28; }

inline unsigned short Tuple::get_tupleTypeSize()
{
    return (unsigned short)type.bits & 0xfff;
}

// ---- mdmisc.obj -----------------------------------------------------------------------------------------------
