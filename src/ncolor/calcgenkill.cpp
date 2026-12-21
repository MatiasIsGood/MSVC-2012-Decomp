// Scan each block backwards. A write removes the leaf's later uses from live-in.
#include "tuple.h"

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0xc];
    unsigned gen, kill;
};
struct FlowGraph { tagBLOCK *blocks; };
struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;
};

// As in leaf_bits.cpp, the second parameter is unused. Its values here label writes and reads.
unsigned NColDdsGetLeafBits(Tuple *, int);

// @ 0x1017a600 forced conv ?NColDdsGetLeafBits@@YIIPAVTuple@@H@Z dead=1
void NColDdsCalcGenKill(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->blocks; block; block = block->next) {
        unsigned kill = 0;
        unsigned gen = 0;
        Tuple *t = block->last->prev;
        Tuple *first = block->first;
        for (; t != first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                unsigned bits = NColDdsGetLeafBits(dst, 1);
                kill |= bits;
                gen &= ~bits;
            }
            for (Tuple *src = t->src; src; src = src->next)
                gen |= NColDdsGetLeafBits(src, 0);
        }
        block->gen = gen;
        block->kill = kill;
    }
}
