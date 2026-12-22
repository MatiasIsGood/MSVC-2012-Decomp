#include "tuple.h"
#include "pool.h"
#include <map>

struct HLSLCodeSegLoc {
    unsigned firstLine;
    short firstColumn;
    unsigned lastLine;
    short lastColumn;
    HLSLCodeSegLoc *next;
    static bool AreCodeSegsAdjacent(HLSLCodeSegLoc &, const HLSLCodeSegLoc &);
};
template<int Pool, class T, class U> T *Allocate(U);
typedef std::map<Tuple *, HLSLCodeSegLoc *, std::less<Tuple *>,
    UTCPoolAllocator<0, std::pair<Tuple *, HLSLCodeSegLoc *> > > SegmentMap;

class TupleToHLSLCodeSegLocMap {
    Tuple *current, *other;
    unsigned startLine;
    short startColumn;
    SegmentMap *segments;
public:
    void EndTuple(Tuple *, unsigned, short);
};

// @ 0x1022d1b0 open 87% frame: with iterator equality out of line, shrinkwrap off and registers restored only sub esp,0x24 differs from 0x28. Padding shifts all three local slots by four.
void TupleToHLSLCodeSegLocMap::EndTuple(Tuple *t, unsigned line, short column)
{
    if (!t || !(t->flags & TUPLE_IS_INSTR) || t != current)
        return;
    if (startLine <= line && (startLine != line || startColumn <= column)) {
        HLSLCodeSegLoc loc;
        loc.firstLine = startLine;
        unsigned col = (unsigned short)startColumn;
        __assume(col <= 0xffff);
        loc.firstColumn = (short)col;
        loc.lastLine = line;
        loc.lastColumn = column;
        loc.next = 0;
        SegmentMap *map = segments;
        SegmentMap::iterator it = map->find(t);
        if (it == map->end()) {
            std::pair<Tuple *, HLSLCodeSegLoc *> entry;
            entry.first = t;
            entry.second = Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(loc);
            segments->insert(std::move(entry));
        } else {
            HLSLCodeSegLoc *p = it->second;
            do {
                if (HLSLCodeSegLoc::AreCodeSegsAdjacent(*p, loc)) {
                    current = 0;
                    return;
                }
                p = p->next;
            } while (p);
            HLSLCodeSegLoc *tail = it->second;
            while (tail->next)
                tail = tail->next;
            tail->next = Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(loc);
        }
    }
    current = 0;
}
