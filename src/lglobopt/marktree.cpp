// Marking the use count of the source of a tree of tuples.
#include "tuple.h"

extern const unsigned long RegAttrib[];            // ?RegAttrib@@3QBKB
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct SrcInfo {
    char pad_0[8];
    unsigned char byte8;                           // +8
    char pad_9[0x20 - 9];
    int reg;                                       // +0x20, an index into RegAttrib
};

struct DUEntry {
    int field_0;
    int count;                                     // +4
    char pad_8[4];
};

struct DUHead {
    char pad_0[0xed04];
    DUEntry *entries;
};
extern __declspec(thread) DUHead tls_8;

struct tagTUPLIST;

// @ 0x101a7fd0 open 84% schedule: layout 0,2,3,4,5,6,7,8,1 shares shl esi,cl across the masks and reverses the dec address; copyprop L8#2 off splits the shifts but adds a save of ebx
void __fastcall LgoMarkTreeRecurseSrc(Tuple *a, Tuple *b, tagTUPLIST **list)
{
    unsigned char kind = b->kind;
    unsigned one = 1;
    unsigned mask = (one << kind) & 6;
    __assume(mask <= 6); // Keep the and instructions rather than byte tests.
    if (!mask) {
        _ReadWriteBarrier(); // Keep the two kind tests separate.
        mask = (one << kind) & 0x60;
        __assume(mask <= 0x60);
        if (!mask)
            return;
    }
    if (kind == 1) {
        SrcInfo *info = (SrcInfo *)b->reg;
        if (info && info->byte8 == kind && (RegAttrib[info->reg] & 4))
            return;
    }
    unsigned idx = (unsigned)b->field_14 >> 2;
    if (idx) {
        DUHead *state = &tls_8;
        __assume(state != 0);
        --state->entries[idx].count;
    }
}
