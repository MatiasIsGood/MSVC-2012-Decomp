// build: /O2
// Linear-scan queue comparators. A position and a reference kind form one endpoint.
struct tagSYM;
struct Position {
    unsigned number : 29;
    unsigned flags : 3;
};
struct Point {
    Position pos;
    unsigned char kind : 3;
};

struct tagLSRAINTERVAL {
    tagSYM *sym;
    Point start;
    Point end;
};

static __forceinline int ComparePoints(Point a, Point b)
{
    if (a.pos.number == b.pos.number && a.kind != b.kind) {
        if (a.kind == 3 || a.kind == 2 || b.kind == 4 || b.kind == 5)
            return 1;
        if (b.kind == 3 || b.kind == 2 || a.kind == 4 || a.kind == 5)
            return -1;
        return 0;
    }
    return (int)a.pos.number - (int)b.pos.number;
}

// @ 0x1009e370 open 92% regalloc: the original keeps the two interval pointers in edx and ecx. The build saves esi and edi before testing for null
int __fastcall LsraSortEndPt(tagLSRAINTERVAL **queue, int i, int j)
{
    tagLSRAINTERVAL *a = queue[i];
    tagLSRAINTERVAL *b = queue[j];
    if (a) {
        if (b) {
            int order = ComparePoints(a->end, b->end);
            return order ? order : ComparePoints(b->start, a->start);
        }
        return -1;
    }
    return 1;
}

// @ 0x1009e2a0 open 91% layout: the original duplicates the return blocks for the start-kind tests and puts part of the end comparison in a cold block
int __fastcall LsraSortStartPt(tagLSRAINTERVAL **queue, int i, int j)
{
    tagLSRAINTERVAL *a = queue[i];
    tagLSRAINTERVAL *b = queue[j];
    if (a) {
        if (b) {
            Point x = a->start;
            Point y = b->start;
            if (x.pos.number == y.pos.number && x.kind != y.kind) {
                if (x.kind == 2 || x.kind == 3)
                    return 1;
                if (y.kind == 2 || y.kind == 3)
                    return -1;
                if (y.kind == 4 || y.kind == 5)
                    return 1;
                if (x.kind == 4 || x.kind == 5)
                    return -1;
            } else {
                int order = (int)x.pos.number - (int)y.pos.number;
                if (order)
                    return order;
            }
            return ComparePoints(a->end, b->end);
        }
        return -1;
    }
    return 1;
}
