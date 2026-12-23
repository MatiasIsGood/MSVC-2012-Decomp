// The unwind operations for the epilogues of a wrapped region, from their distances to its end.
#include "unwind.h"

struct EpilogRegion;
struct UnwindRange {
    Tuple *last;
    int offset;
    char field_8[8];
    unsigned char field_10_0 : 4;
};
struct EpilogRegion {
    char field_0[8];
    EpilogRegion *parent;
    char field_c[0x10];
    Tuple **first;                                   // +0x1c
    UnwindRange *range;                              // +0x20
};
struct ParentRange {
    char field_0[8];
    UnwindRange *range;
};

int UWIsInitialPopRCXTuple(Tuple *start, Tuple *t);
Tuple *UWGetNextEpilogStart(Tuple *t, Tuple *end);
tagUWLIST *UWMakeEpilogUnwindOp(tagUWLIST *list, unsigned char low, unsigned char high);

extern __declspec(thread) tagFUNCLOC *tls_119f0;

enum { KIND_BRANCH = 0xf, KIND_RETURN = 0x11, OP_80 = 0x80, OP_POP = 0x1d4, MAX_EPILOG_OFFSET = 0xfff };

static __forceinline int IsExit(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind == KIND_RETURN || kind == KIND_BRANCH;
}

static __forceinline unsigned char LengthOf(Tuple *t)
{
    unsigned char length = (unsigned char)t->field_24;
    __assume(t != 0);
    return length;
}
static __forceinline tagFUNCLOC *LocationOf(Tuple *t)
{
    int index = t->field_2c;
    tagFUNCLOC **locations = &tls_119f0;
    __assume(locations != 0);
    tagFUNCLOC *location = &(*locations)[index];
    __assume(location != 0);
    return location;
}
static __forceinline int StartOf(Tuple *t) // UWGetTupleOffset
{
    tagFUNCLOC *location = LocationOf(t);
    return location->field_4 - LengthOf(t);
}

// @ 0x10254240 open 93% other: the original finds the thread block anew in both arms of the distance (only fs:[0x2c] is shared), here the two arms share the whole address; the backward loop is entered at the top there
tagUWLIST *UWBuildEpilogUnwindOpList(tagFUNC *, tagWRAPRGN *wrap, unsigned &nearest, int &atEnd, int &fits)
{
    EpilogRegion *region = (EpilogRegion *)wrap;
    tagUWLIST *list = 0;
    fits = 1;
    nearest = 0x7fffffff;
    atEnd = 0;
    UnwindRange *range = region->range;
    if (!range)
        range = ((ParentRange *)region->parent)->range;
    int end = range->field_10_0 + range->offset;
    Tuple *last = range->last;
    Tuple *t = *region->first;
    for (;;) {
        Tuple *prev = t->prev;
        if (!prev || (prev->flags & TUPLE_IS_INSTR))
            break;
        t = prev;
    }
    unsigned count = 0;
    for (Tuple *start = UWGetNextEpilogStart(t, last); start; start = UWGetNextEpilogStart(t, last)) {
        Tuple *before = start;
        t = start;
        while (t && !((t->flags & TUPLE_IS_INSTR) &&
                      (IsExit(t) || t->opcode == OP_80 || t->opcode == OP_POP))) {
            before = t;
            t = t->next;
        }
        if (!t)
            continue;
        if (UWIsInitialPopRCXTuple(start, t)) {
            before = t;
            do
                t = t->next;
            while (!(t->flags & TUPLE_IS_INSTR));
        }
        int distance;
        if (!(before->flags & TUPLE_IS_INSTR))
            distance = end - StartOf(t);
        else
            distance = end - LocationOf(before)->field_4;
        Tuple *exit = t;
        while (!IsExit(exit))
            exit = exit->next;
        unsigned size = tls_119f0[exit->field_2c].field_4 - end + distance;
        nearest = size < nearest ? size : nearest;
        if (distance > MAX_EPILOG_OFFSET || count++ > 10) {
            fits = 0;
            return 0;
        }
        if (nearest == distance)
            atEnd = 1;
        else
            list = UWMakeEpilogUnwindOp(list, (unsigned char)distance, (distance >> 8) & 0xf);
    }
    return list;
}
