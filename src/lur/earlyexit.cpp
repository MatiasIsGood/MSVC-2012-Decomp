// LurEarlyExit: does a loop's early-exit tuple belong to a different nest?
#include "tuple.h"

struct tagLOOP;

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

#pragma pack(push, 1)
struct ExitLabel {
    char field_0[0x18];
    Tuple *tuple;
};
struct tagSYMBOL {
    char field_0[0x37];
    ExitLabel *label;
};
#pragma pack(pop)

struct EarlyExitNest {
    char pad_0[0xac];
    tagLOOP *owner;                                 // 0xac
};

// @ 0x10173b10 open 92% layout: the loop duplicates the null test at entry instead of jumping to the latch; assert moves to the end and gains an int3
int __fastcall LurEarlyExit(tagLOOP *loop, Tuple *t)
{
    Tuple *p = ((tagSYMBOL *)t->src->sym)->label->tuple;
    unsigned char kind;
    while (p && (kind = p->kind) != 0x19)
        p = p->prev;
    if (p && kind == 0x19)
        return ((EarlyExitNest *)p->field_28)->owner != loop;
    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\lur.c", 0x2378);
}
