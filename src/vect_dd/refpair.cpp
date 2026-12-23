// build: ltcg
// Reference pairs in the vectoriser's data-dependence graph.
#include "refpair.h"
// DD_CreateReferencePairEdge itself: the whole-program link leaves out the shift argument, which it does not read.
#include "refpairedge.cpp"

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
