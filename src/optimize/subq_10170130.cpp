// @ 0x10170130 open 80% regalloc: the 64-bit shift division is not shared (allrem + alldiv instead of one alldvrm), the frame is 0x10 where the original has 0x1c, and the rare blocks are not split to the cold area
// OptShiftRightByOffset from optimize.obj (also in the 2005 compiler, optimize.c 10bb2440):
// (mem >> 8*k) of a size 1 or 2 piece: read just that piece at offset k.
#include "tuple.h"

template<class T, class V> class AccessControlled { public: T value; };
struct ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) char tls_8;        // the thread block's data starts at 8
#define WVM_FLAG (*(int *)(&tls_8 + 0x123ec)) // 0x123f4: the WVM flag

// The symbol fields this reads.
struct tagSYM {
    char field_0[8];
    unsigned char kind;                     // 8
    char field_9[2];
    unsigned char fl7;                      // 0xb
};

int __fastcall OptIsDataRef(Tuple *t);
int __fastcall InDPStubProcessing(void);
int __fastcall MapOpcode(unsigned long op);
void __fastcall OptModifyAddr(Tuple *t, int size, int byteoff);

Tuple *__fastcall OptShiftRightByOffset(Tuple *t, int size)
{
    Tuple *m = t->src;
    Tuple *k = m->next;
    __int64 sh;
    int avail;
    int byteoff;

    if (WVM_FLAG != 0 && FWvmSafe.value != 0)
        return 0;
    if (InDPStubProcessing())
        return 0;
    if (OptIsDataRef(m) && k->kind == 7) {
        sh = *(__int64 *)&k->field_28;
        if (sh % 8 == 0 && (m->kind != 2 || (m->sym->fl7 & 4) == 0)) {
            avail = (t->type.bits & 0xfff) - (int)(sh / 8);
            if (size == 0 || avail < size)
                size = avail;
            byteoff = (int)sh / 8;
            if (size == 1 || (size == 2 && (byteoff & 1) == 0)) {
                OptModifyAddr(m, size, byteoff);
                t->opcode = MapOpcode(0x514);
                Tuple::RemoveSrc(t, k);
                return t;
            }
        }
    }
    return 0;
}
