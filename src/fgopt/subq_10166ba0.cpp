// @ 0x10166ba0 open 90% layout: profile-driven block order (loop body after the return); forced layout 0,2,3,4,5,7,1,6 plus reg p eax gives 110/109 bytes, only the entry store order and the pop esi placement are left
// Destructor grouping walk from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>

struct DtorMapSorter {
    bool operator()(Tuple *a, Tuple *b) const;
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;

Tuple *__fastcall MatchDestructor(Tuple *t, Tuple *&out);

Tuple *__fastcall AddDestructorGroup(Tuple *t, DtorMap &map)
{
    Tuple *p = t->prev;
    if (p->opcode == 0x57c)
        p = p->prev;
    Tuple *d;
    do
    {
        d = MatchDestructor(p, p);
        if (!d)
            break;
        map[t].push_back(d);
        p = p->prev;
        if (p->opcode == 0x581)
            p = p->prev;
    } while (1);
    if (p->opcode == 0x57b)
        return p->prev;
    return p;
}
