// @ 0x10166760 open 58% frame: the original 8-aligns its frame (and esp,-8, 0x5c) and addresses locals off esp; ours is 0x3c off ebp, and the map-walk blocks are only partly decoded
// Merges the destructor calls of equivalent C++ cleanup paths (fgopt.obj).
// build: /EHs-c-
#include "pool.h"
#include <map>
#include <vector>
#include <utility>

struct tagSYM;
struct tagSYMBOL;
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    Tuple *field_10;               // 0x10
    char field_14[4];              // 0x14
    Tuple *prev;                   // 0x18
    char field_1c[4];              // 0x1c
    Tuple *field_20;               // 0x20
    union { unsigned short field_24; tagSYM *sym; };   // 0x24
    char field_26[2];              // 0x26
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static Tuple *__fastcall FindPrevOpcode(Tuple *, unsigned long);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char);
    static Tuple *__fastcall FindPrevInstr(Tuple *);
};
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *field_37;               // 0x37
};
struct tagSYM {
    char field_0[4];
    char field_8pad[4];
    tagSYMBOL *symbol;             // 0x04
    Tuple *field_c;               // 0x0c
    int field_10;                  // 0x10
    Tuple *field_14;               // 0x14
    char field_18[4];
    Tuple *field_1c;               // 0x1c
    Tuple *field_20;               // 0x20
};
struct tagFUNCBlockLists {
    void *field_0;                 // 0x00
    Tuple *field_4;                // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagFUNCBlockLists *field_8;     // 0x08
    char field_c[0xd8];
    unsigned flags_e4;             // 0xe4
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
typedef std::map<Tuple *, TupleVector, std::less<Tuple *>,
                 UTCPoolAllocator<8, std::pair<Tuple *const, TupleVector> > > DestructorGroups;

Tuple *__fastcall AddDestructorGroup(Tuple *, DestructorGroups &);
int __fastcall CompareDestructors(Tuple *, Tuple *);
void __fastcall MergePath(Tuple *, Tuple *, int);

void __fastcall FgCppDestructorMerge(tagFUNC *func)
{
    if (func->flags_e4 & 0x4800000)
        return;
    DestructorGroups groups;
    Tuple *blockEnd = func->field_8->field_4->field_20;
    bool hadDestructor = Tuple::FindPrevOpcode(blockEnd, 0x528) != 0;
    Tuple *t = Tuple::FindPrev(blockEnd, 0x1a);
    for (; t != 0; t = t->next) {
        int index = 0;
        Tuple *i = t->src;
        if (i != 0) {
            Tuple *x = i->field_10;
            Tuple *d;
            if (x->opcode != 0x547)
                break;
            if (x->src->sym->symbol->field_37 != t)
                break;
            if (hadDestructor) {
                i = Tuple::FindPrevInstr(i);
                if (i == 0 || i->opcode != 0x528)
                    break;
                Tuple *s = i->src;
                if (!((1 << s->kind) & 6))
                    break;
                d = (Tuple *)s->sym->field_c;
                if (d == 0 || d->dst->flags != 1 || (d->dst->condition & 0xe) != 2
                    || d->next != 0)
                    break;
                i = i->prev;
                index = 0;
                if (i->opcode != 0x5a8)
                    break;
            }
            i->field_24 = (unsigned short)index;
            ++index;
            TupleVector v;
            groups.insert(std::make_pair(i, v));
            AddDestructorGroup(i, groups);
            if (i->opcode == 0x5a7)
                break;
        }
    }
}


