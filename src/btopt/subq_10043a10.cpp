// Makes the compare and jump blocks for one region of a split.
#include "tuple.h"

// @ 0x10043a10 open 28% regalloc: only the first half of the region-split branch construction reproduced; block order and register allocation differ
struct SPLIT_REGION {
    __int64 low;
    __int64 high;
    __int64 count;
    unsigned short isLeaf;
    int field_1c;
};
struct BlockLink {
    char field_0[0x1c];
    Tuple *tuple;
};
class btopt {
    int field_0[2];              // +0
    __int64 high;                // +8
    __int64 low;                 // +0x10
    char field_18[0x10];         // +0x18
    TupleType type_28;           // +0x28
    char field_2c[4];            // +0x2c
    Tuple *tuple_30;             // +0x30
    TupleType type_34;           // +0x34
    char field_38[0x18];         // +0x38
    unsigned long op_50;         // +0x50
    char field_54[0x2d1c];       // +0x54
    BlockLink *current;         // 0x2d70
    int target;                 // 0x2d74
    int fallthrough;            // 0x2d78
    char field_2d7c[0x1c];       // 0x2d7c
    __int64 total;              // 0x2d98
    char field_2da0[8];         // 0x2da0
    int hasProfile;             // 0x2da8
    void BtCreateCmpJccBlk(SPLIT_REGION *, unsigned long, unsigned char, __int64, __int64);
};
int __fastcall BtGetBlkLabel(int);
void __fastcall FgInsertBlock(tagFUNC *, Tuple *, Tuple *);
void __fastcall setPogoInfo(Tuple *, __int64, __int64, int);
void __fastcall alldiv();
unsigned __fastcall PosOfHighBit(unsigned __int64);

void btopt::BtCreateCmpJccBlk(SPLIT_REGION *region, unsigned long op, unsigned char cc, __int64 low, __int64 high)
{
    int saved = 0;
    if (current != (BlockLink *)target) {
        Tuple *block = Tuple::MakeBlock();
        Tuple::InsertBefore(current->tuple, block);
        FgInsertBlock((tagFUNC *)field_0, block, current->tuple);
        Tuple *sym = Tuple::MakeSym(op_50, type_28, (tagSYM *)tuple_30);
        if (op == 0x52d) {
            Tuple *c1 = Tuple::MakeIntConst(type_34, low);
            Tuple *bin = Tuple::MakeTmpBinary(0x52d, type_34, sym, c1, Tuple::InsertAfter, block);
            // 64-bit high - low
            unsigned __int64 hi = (unsigned __int64)high;
            unsigned __int64 lo = (unsigned __int64)low;
            hi = hi - lo;
            Tuple *c2 = Tuple::MakeIntConst(type_34, hi);
            Tuple *cmp = Tuple::MakeTmpCompare(type_34, bin, c2, Tuple::InsertAfter, block);
            int label = BtGetBlkLabel(fallthrough);
            Tuple::MakeBranch(0x546, cc, cmp, cmp->dst, cmp, Tuple::InsertAfter, (Tuple *)label);
        } else if (op == 0x53d) {
            // ...
        } else {
            if (high != 0) {
                // ...
            } else {
                unsigned pos = (unsigned)PosOfHighBit((unsigned __int64)low);
                Tuple *c1 = Tuple::MakeIntConst(type_34, pos);
                Tuple *cmp = Tuple::MakeTmpCompare(type_34, sym, c1, Tuple::InsertAfter, block);
                int label = BtGetBlkLabel(fallthrough);
                Tuple::MakeBranch(0x546, cc, cmp, cmp->dst, cmp, Tuple::InsertAfter, (Tuple *)label);
            }
        }
    }
    if (hasProfile)
        total += region->count;
}
