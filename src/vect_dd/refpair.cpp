// build: ltcg
// Reference pairs in the vectoriser's data-dependence graph.
#include "vect.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};
struct tagDDEdge {
    tagDDEdge *next;
    tagDDEdge *prevIn, *nextIn;
    tagDDEdge *prevOut, *nextOut;
    Tuple *source, *target, *loop;
    int level, count;
    unsigned vector;
    int field_2c, kind;
};
struct EdgeLists {
    tagDDEdge *incoming, *outgoing;
};
struct tagDDReference {
    char field_0[8];
    Tuple *statement;
    tagBLOCK *block;
    EdgeLists *edges;
};
enum DD_Direction { Forward = 1, Backward = 2, Equal = 3 };
struct DVLIST {
    int count;
    unsigned *directions;
};
class DataDependence {
    static tagDDEdge *DD_AllocateEdge();
    static unsigned DD_ReverseDirectionVector(unsigned);
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
    static void DD_CreateReferencePairEdges2(tagDDReference *, tagDDReference *, int, Tuple **const, DVLIST *, Tuple *, int);
    static void DD_CreateReferencePairEdge(DD_Direction, unsigned, int, int, tagDDReference *, tagDDReference *, Tuple *);
};

// Insert into both adjacency lists. Only a carried dependence
// distinguishes the source and destination statement opcodes.
// Keep the call boundary so LTCG can drop the unused shift argument at the call sites.
// @ 0x100ed470 open 100% schedule: count store moves past the statement loads and the kind branches have different placement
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

// Expand an unconstrained level into both possible orderings, then
// continue to the next level with equality in the current one.
// @ 0x100ed350 exact
void DataDependence::DD_CreateReferencePairEdges2(tagDDReference *a, tagDDReference *b, int,
                                                  Tuple **const, DVLIST *list, Tuple *loop, int)
{
    int count = list->count;
    for (int i = 0; i < count; ++i) {
        unsigned vector = list->directions[i];
        int depth = (vector >> 28) & 7;
        for (int level = 1; ; ++level) {
            if (level > depth) {
                DD_CreateReferencePairEdge(Equal, vector, 0, 0, a, b, loop);
                break;
            }
            int shift = 2 * level;
            unsigned direction = (vector >> shift) & 3;
            if (direction == Equal)
                continue;
            switch (direction) {
            case 0: {
                unsigned mask = 3u << shift;
                unsigned less = (vector & ~mask) | (1u << shift);
                DD_CreateReferencePairEdge(Forward, less, level, shift, a, b, loop);
                DD_CreateReferencePairEdge(Forward, less, level, shift, b, a, loop);
                // Reuse the cleared vector when selecting equality.
                vector = (vector & ~mask) | mask;
                continue;
            }
            case Forward:
                DD_CreateReferencePairEdge(Forward, vector, level, shift, a, b, loop);
                break;
            default:
                vector = DD_ReverseDirectionVector(vector);
                DD_CreateReferencePairEdge(Backward, vector, level, shift, b, a, loop);
                break;
            }
            break;
        }
    }
}
