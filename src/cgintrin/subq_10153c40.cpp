// cgintrin.obj: CgiLockXchgAddConst - lowers a locked exchange-add with a constant operand
// into the machine instruction (lock xadd / lock add) and its result tuples.
#include "fleet/tuple_s032.h"

typedef void (__fastcall *CgiInsertion)(Tuple *, Tuple *);

extern "C" int FWvmSafe;
extern __declspec(thread) int tls_dcf4;

struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;
};
extern __declspec(thread) tagMOD *tls_850;

struct MemFlags {
    unsigned scale : 4;
    unsigned : 4;
    unsigned isVolatile : 1;
};
static __forceinline MemFlags &Mem(Tuple *t) { return *(MemFlags *)&t->block; }

Tuple *__fastcall sub_100ae7a0(TupleType, __int64);                              // MakeIntConst
Tuple *__fastcall sub_10046c20(TupleType);                                        // LoMakeTmpVarReg
Tuple *__fastcall sub_100da230(unsigned, Tuple *, TupleType, Tuple *, CgiInsertion, Tuple *); // MakeUnary
Tuple *__fastcall sub_100643e0(unsigned, TupleType, tagSYM *, __int64, Tuple *, unsigned, unsigned, unsigned); // MakeIndir
unsigned __fastcall sub_10153c00(Tuple *);                                       // MscGetSrcPasIndex
Tuple *__fastcall sub_100dacf0(Tuple *, int);                                     // Copy
Tuple *__fastcall sub_10093630(unsigned, TupleType, Tuple *, Tuple *, CgiInsertion, Tuple *); // MakeBinary
Tuple *__fastcall sub_10099400(Tuple *, int);                                     // Volatilize
Tuple *__fastcall sub_100bfc70(Tuple *, Tuple *);                                 // AppendDst
void __fastcall sub_10111510(Tuple *, Tuple *);                                   // InsertBefore

// @ 0x10153c40 open 71% regalloc: the original aligns the frame (and esp,-8) for an 8-byte stack argument and
// keeps the TLS thread state in edi; ours spills it to [ebp+8]. Branch layout of the dst/kind split also differs.
Tuple *__fastcall CgiLockXchgAddConst(int op, Tuple *t, Tuple **srcs)
{
    TupleType type = t->type;
    Tuple *constant = sub_100ae7a0(type, op);
    Tuple *dest = srcs[0];
    Tuple *address = sub_10046c20(dest->type);
    sub_100da230(0x13b, address, dest->type, dest, sub_10111510, t);
    if (!tls_dcf4 || FWvmSafe)
        return 0;
    Tuple *mem = sub_100643e0(0x4fe, type, 0, 0, address, 0, sub_10153c00(t), 0xff);
    Mem(mem).isVolatile = 1;
    Tuple *dst = t->dst;
    if (!dst || dst->kind == 0xb) {
        Tuple *x = sub_10093630((tls_850->field_398 & 0x20) ? 3 : 0x11f, type, mem,
            sub_100dacf0(mem, 0), sub_10111510, t);
        return sub_10099400(x, 0);
    }
    Tuple *reg = sub_10046c20(type);
    sub_100da230(0x13b, reg, type, constant, sub_10111510, t);
    Tuple *x = sub_10093630((tls_850->field_398 & 0x20) ? 0x2b2 : 0x126, type, mem,
        sub_100dacf0(mem, 0), sub_10111510, t);
    sub_10099400(x, 0);
    sub_100bfc70(x, reg);
    sub_10093630(3, type, dst, reg, sub_10111510, t);
    sub_100da230(0x13b, reg, type, dst, sub_10111510, t);
    return x;
}
