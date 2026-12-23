// cgintrin.obj: CgiMemset - lowers a memset block intrinsic.
// build: /Oy
#include "tuple.h"

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

// The thread's state from offset 8 on (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char pad_0[0xdcec];
    int field_dcec;                                 // 0xdcf4 of the thread's block
};
extern __declspec(thread) unsigned char tls_0[0xdcf4];

// The TupleType of c2: sixteen bytes, and copying it only copies the bits.
class BigTupleType {
public:
    unsigned bits;
    unsigned pad;
    __int64 rest;
    BigTupleType() {}
    BigTupleType(const BigTupleType &o) : bits(o.bits) {}
};

extern int FWvmSafe;
extern BigTupleType g_103fa5e8, g_103fa5dc;
extern tagSYMBOL *g_1001b2b0;

void __fastcall sub_101540d0(Tuple *, Tuple *, int);                    // MscMemCpyWarning
Tuple *__fastcall sub_10153fe0(Tuple *, BigTupleType, Tuple *);          // LoForceOprToType
int __fastcall sub_101533f0(Tuple *, Tuple **const, int);               // CgiBestBlockIntrinExpansionMethod
Tuple *__fastcall sub_10151a10(Tuple *, Tuple **const);                 // CgiUnrollBlockIntrin
Tuple *__fastcall sub_10153030(Tuple *, Tuple **const);                 // CgiUnrollXMMBlockIntrin
Tuple *__fastcall sub_101aacb0(Tuple *, Tuple **const);                 // CgiLoopForBlockIntrin
void __fastcall sub_10155890(Tuple *);                                  // CgiBlockIntrinToCallRemoveExtraSources
int __fastcall sub_101536c0(Tuple *, Tuple *, int, int);                // CgiGetBlockIntrinArgAlign
Tuple *__fastcall sub_1024c630(unsigned long, BigTupleType, Tuple *, Tuple *, __int64, Tuple *, unsigned, unsigned); // CgiMakeAlignedStringInstrConstCount
unsigned __fastcall sub_10153c20(Tuple *);                              // MscGetDstPasIndex
Tuple *__fastcall sub_10048030(tagSYMBOL *);                            // MakeUserAddr
tagSYMBOL *__fastcall sub_10118780(const char *, int, unsigned long);   // libentry
Tuple *__fastcall sub_101517c0(Tuple *, unsigned long, Tuple *);        // ChangeToCall
Tuple *__fastcall sub_100bdc80(Tuple *);                                // LoLowerCall
Tuple *__fastcall sub_10044d70(unsigned long, BigTupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                               void (__fastcall *)(Tuple *, Tuple *), Tuple *); // MakeMultiSrc
void __fastcall sub_100db600(Tuple *, Tuple *);                         // InsertAfter
Tuple *__fastcall sub_100da230(unsigned long, BigTupleType, Tuple *, Tuple *,
                               void (__fastcall *)(Tuple *, Tuple *), Tuple *); // MakeUnary
Tuple *__fastcall sub_10047d60(unsigned);                               // MakeSymSet
Tuple *__fastcall sub_100bfc70(Tuple *, Tuple *);                       // AppendDst
void __fastcall sub_1007da70(BigTupleType *, int, int, int);            // TupleType::Init

static __forceinline int KindMask(int kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10153e30 open 72% regalloc: the esp-aligned frame and block order are profile-decided; TupleType by-value slots, saved registers and the prologue order differ
Tuple *__fastcall CgiMemset(Tuple *instr, Tuple **const args, int *flag, int c)
{
    Tuple *a0 = args[0];
    Tuple *a1 = args[1];
    Tuple *a2 = args[2];
    Tuple *a3 = args[3];
    sub_101540d0(a0, a2, 1);
    *flag = 0;
    Tuple *dst = instr->dst;
    if (!dst) {
        ThreadState *state = (ThreadState *)&tls_0[8];
        __assume(state != 0);
        if (state->field_dcec) {
            Tuple *x = sub_10044d70(0x20f, g_103fa5dc, a0,
                                   sub_10153fe0(a2, g_103fa5e8, instr),
                                   sub_10153fe0(a3, g_103fa5e8, instr), 0, 0, 0, instr);
            sub_100bfc70(x, sub_10047d60(sub_10153c20(instr)));
            return x;
        }
        return sub_10044d70(0x20f, g_103fa5dc, a0,
                            sub_10153fe0(a2, g_103fa5e8, instr),
                            sub_10153fe0(a3, g_103fa5e8, instr), 0, 0, 0, instr);
    }
    if (!KindMask(dst->kind))
        return sub_100da230(0x13b, g_103fa5e8, a0, dst, sub_100db600, instr);
    if (!FWvmSafe && a2->kind == 7 && !(a2->field_28 | a2->field_2c)) {
        switch (sub_101533f0(instr, args, 1)) {
        case 0:
            return sub_10151a10(instr, args);
        case 1:
            return sub_10153030(instr, args);
        case 2: {
            Tuple *x = sub_10044d70(0x20f, g_103fa5dc, a0,
                                   sub_10153fe0(a2, g_103fa5e8, instr),
                                   sub_10153fe0(a3, g_103fa5e8, instr), 0, 0, 0, instr);
            sub_100bfc70(x, sub_10047d60(sub_10153c20(instr)));
            return x;
        }
        case 3: {
            int align = sub_101536c0(a0, a3, 8, a1->kind == 7);
            BigTupleType type;
            sub_1007da70(&type, 2, align, 0);
            sub_10153c20(instr);
            return sub_1024c630(0x20f, type, instr, a1, 0, 0, 0, 0);
        }
        case 4: {
            *flag = 1;
            sub_10155890(instr);
            tagSYMBOL *sym = sub_10118780((const char *)g_1001b2b0, 0, 0);
            Tuple *addr = sub_10048030(sym);
            Tuple *call = sub_101517c0(instr, 0x18, addr);
            return sub_100bdc80(call);
        }
        default:
            return sub_101aacb0(instr, args);
        }
    }
    return instr;
}
