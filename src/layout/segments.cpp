// Forming segments from the sorted edge list.
#include "layout.h"

void LayoutCombineSegment(tagLOGNODE *a, tagLOGNODE *b);

// How far apart two nodes would be if the second one's segment were put behind the first one's.
static __forceinline int Distance(tagLOGNODE *front, tagLOGNODE *back, int frontPos, int backPos)
{
    tagLOGNODE *last = front->field_28;
    return last->field_3c - back->field_3c + last->field_38 - frontPos + backPos;
}

// The last parameter, the least weight an edge must have, is 1 in every call: the original has the number.
// @ 0x10212e70 open 90% regalloc: the two nodes of the edge get stack slots in the original and stay in registers here; the block structure is the original's
void LayoutFormSegments(tagLOGEDGE **const edges, int n, int maxDistance, __int64)
{
    for (int i = 0; i < n; i++) {
        tagLOGEDGE *e = edges[i];
        if (!e)
            continue;
        if (e->weight < 1)
            return;
        tagLOGNODE *from = e->from;
        tagLOGNODE *to = e->to;
        tagLOGNODE *a = from->component;
        tagLOGNODE *b = to->component;
        if (a == b) {
            edges[i] = 0;
            continue;
        }
        int fromPos = from->field_3c;
        int toPos = to->field_3c;
        tagLOGNODE *front;
        tagLOGNODE *back;
        if (Distance(a, b, fromPos, toPos) < maxDistance) {
            front = from;
            back = b;
        } else if (Distance(b, a, toPos, fromPos) < maxDistance) {
            front = to;
            back = a;
        } else
            continue;
        LayoutCombineSegment(front->component, back);
        if (g_103fa228->node_count == 1) {
            g_103fa228->first_node = front->component;
            edges[i] = 0;
            return;
        }
    }
}
