// @ 0x10170130 open 80% regalloc: the 64-bit division is not shared (allrem + alldiv instead of one alldvrm), /8 is done with shifts instead of idiv, and the frame is 0x14 instead of 0x1c
// OptShiftRightByOffset: (mem >> 8*k) of a size 1 or 2 piece: read just that piece at offset k.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char flags;
    unsigned char flags_a;
    unsigned char field_b;
};

struct IntegerLeaf {
    char field_0[0x28];
    __int64 value;                  // 0x28
};

extern __declspec(thread) char tls_8;
#define TS ((char *)&tls_8)
extern int FWvmSafe;

int __fastcall InDPStubProcessing();
int __fastcall OptIsDataRef(Tuple *l);
void __fastcall OptModifyAddr(Tuple *m, int size, int byteoff);
unsigned __fastcall MapOpcode(unsigned opcode);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);

Tuple *__fastcall OptShiftRightByOffset(Tuple *t, int size)
{
    __int64 sh;
    int avail;
    int byteoff;

    if (*(int *)(TS + 0x123ec) && FWvmSafe)
        return 0;
    if (InDPStubProcessing())
        return 0;
    Tuple *m = t->src;
    Tuple *k = m->next;
    if (OptIsDataRef(m) && k->kind == 7) {
        sh = ((IntegerLeaf *)k)->value;
        __int64 q = sh / 8;
        if (sh % 8 == 0 && (m->kind != 2 || (m->sym->field_b & 4) == 0)) {
            avail = (t->type.bits & 0xfff) - (int)q;
            if (size == 0 || avail < size)
                size = avail;
            byteoff = (int)sh / 8;
            if (size == 1 || (size == 2 && (byteoff & 1) == 0)) {
                OptModifyAddr(m, size, byteoff);
                t->opcode = MapOpcode(0x514);
                RemoveSrc(t, k);
                return t;
            }
        }
    }
    return 0;
}
