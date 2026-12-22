// Adding an edge to the vectoriser's data-dependence graph. Compiled by itself, without the whole-program link: under
// `build: ltcg` the store of 1 to count is scheduled after the loads of the statements.
#include "refpair.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Insert into both adjacency lists. Only a carried dependence
// distinguishes the source and destination statement opcodes.
// The third stack argument, the shift, is not read. refpair.cpp includes this file so that its whole-program link sees that.
// @ 0x100ed470 forced 0,1,2,3,4,5,6,7,12,13,11,8,9,10
__declspec(noinline) void DataDependence::DD_CreateReferencePairEdge(DD_Direction direction, unsigned vector, int level,
                                                int, tagDDReference *a, tagDDReference *b, Tuple *loop)
{
    EdgeLists *from = a->edges;
    EdgeLists *to = b->edges;
    tagDDEdge *edge = DD_AllocateEdge();
    if (tagDDEdge *head = from->outgoing) {
        edge->nextOut = head;
        head->prevOut = edge;
    }
    from->outgoing = edge;
    if (tagDDEdge *head = to->incoming) {
        edge->nextIn = head;
        head->prevIn = edge;
    }
    to->incoming = edge;
    edge->level = level;
    edge->count = 1;
    edge->vector = vector;
    edge->source = a->statement;
    edge->target = b->statement;
    edge->loop = loop;
    if (direction <= Backward) {
        // Preserve the statement reloads after linking both references.
        _ReadWriteBarrier();
        Tuple *src = a->statement;
        Tuple *dst = b->statement;
        if (src->opcode == 0x510 && dst->opcode == 0x510)
            edge->kind = 2;
        else if (src->opcode == 0x510 && dst->opcode == 0x512)
            edge->kind = 1;
        else
            edge->kind = 3;
    } else {
        edge->kind = 5;
    }
}
