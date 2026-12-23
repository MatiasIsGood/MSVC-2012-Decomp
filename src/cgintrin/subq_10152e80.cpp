// cgintrin.obj: CgiMemcpy - lower a memcpy-style block intrinsic to the best expansion.
#include "fleet/tuple_s032.h"

extern int FWvmSafe;
extern __declspec(thread) int tls_dcec;
extern unsigned g_103fa5e8, g_103fa5dc;
extern void *g_1001b2b8;
extern TupleType g_1001b2b8_type;

typedef void (__fastcall *TupleFn)(Tuple *, Tuple *);

int __fastcall CgiBestBlockIntrinExpansionMethod(Tuple *, Tuple **, int);
Tuple *__fastcall CgiUnrollXMMBlockIntrin(Tuple *, Tuple **);
Tuple *__fastcall CgiUnrollBlockIntrin(Tuple *, Tuple **);
Tuple *__fastcall CgiLoopForBlockIntrin(Tuple *);
Tuple *__fastcall CgiXmmLoopForBlockIntrin(Tuple *, Tuple **, int *);
Tuple *__fastcall CgiBlockIntrinToCallRemoveExtraSources(Tuple *, int *);
void __fastcall CgiGetBlockIntrinArgAlign(Tuple *, int, int);
void __fastcall CgiMakeAlignedStringInstrConstCount(unsigned, Tuple *, Tuple *, Tuple *, Tuple *, int, TupleType, int);
unsigned __fastcall MscGetSrcPasIndex(Tuple *);
unsigned __fastcall MscGetDstPasIndex(Tuple *);
Tuple *__fastcall MakeSymSet(unsigned);
Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
Tuple *__fastcall AppendDst(Tuple *, Tuple *);
Tuple *__fastcall MakeUnary(unsigned, Tuple *, TupleType, Tuple *, TupleFn, Tuple *);
Tuple *__fastcall MakeMultiSrc(unsigned, Tuple *, Tuple *, Tuple *, Tuple *, TupleFn, Tuple *);
Tuple *__fastcall LoForceOprToType(Tuple *, Tuple *, TupleType, TupleType);
Tuple *__fastcall ChangeToCall(Tuple *, int, Tuple *);
void __fastcall LoLowerCall(Tuple *);
Tuple *__fastcall MakeUserAddr(unsigned, TupleType, int);
void *__fastcall libentry(int);
void __fastcall Init(void *, int, int, int);
void __fastcall InsertAfter(Tuple *, Tuple *);

// @ 0x10152e80 open 47% frame: the original aligns the frame (and esp,-8) and keeps 0x1c bytes of locals; only the block-expansion dispatch skeleton (CgiBestBlockIntrinExpansionMethod cases, MakeUnary/MakeMultiSrc tails) is reconstructed
Tuple *__fastcall CgiMemcpy(Tuple *t, Tuple **const args, int *count, int c)
{
    Tuple *a0 = args[0];
    Tuple *a1 = args[1];
    Tuple *a2 = args[2];
    *count = 0;
    Tuple *dst = t->dst;
    if (dst && ((1 << dst->kind) & 6)) {
        Tuple *first = (Tuple *)t->next;
        if (tls_dcec && !FWvmSafe) {
            if (a2->kind == 7 && a2->field_28 == 0 && a2->field_2c == 0) {
                switch (CgiBestBlockIntrinExpansionMethod(t, args, c)) {
                case 0:
                    return CgiUnrollBlockIntrin(t, args);
                case 1:
                    return CgiUnrollXMMBlockIntrin(t, args);
                case 2:
                    return CgiLoopForBlockIntrin(t);
                case 3:
                    CgiXmmLoopForBlockIntrin(t, args, count);
                    return t;
                default: {
                    Tuple *x = CgiBlockIntrinToCallRemoveExtraSources(t, count);
                    Tuple *addr = MakeUserAddr(0x18, g_1001b2b8_type, 0);
                    addr = addr;
                    Tuple *call = ChangeToCall(t, 0x18, addr);
                    LoLowerCall(call);
                    return call;
                }
                }
            }
            CgiMakeAlignedStringInstrConstCount(0x20c, t, a0, a1, a2, c,
                *(TupleType *)&g_103fa5dc, a1->field_28);
            MscGetSrcPasIndex(t);
            MscGetDstPasIndex(t);
            return t;
        }
        Tuple *x = MakeUnary(0x13b, first, *(TupleType *)&g_103fa5e8, dst, InsertAfter, t);
        return x;
    }
    return t;
}










