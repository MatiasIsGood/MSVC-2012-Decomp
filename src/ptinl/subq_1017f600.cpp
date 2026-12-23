// @ 0x1017f600 open 5%
// PtInlFindOneInlineeTail from ptinl.obj: finds the tail of one inlinee in a block. The 2005
// compiler has the same function by name. This draft only has the entry so far.
struct tagFUNC;
struct tagBLOCK;
#pragma pack(push, 1)
struct Tuple {
    char field_0[4];
    Tuple *next;        // +4
    int opcode;         // +8
    unsigned char kind; // +0xc
};
#pragma pack(pop)
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x14];
    Tuple *marker;
    Tuple *last;
};

int __fastcall PtInlFindOneInlineeTail(tagFUNC *func, tagBLOCK *block, int *count)
{
    *count = 0;
    if (block->last == 0)
        return 0;
    return 1;
}
