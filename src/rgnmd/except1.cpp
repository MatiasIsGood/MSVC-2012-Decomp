// rgnmd.obj: region exception recognition.

class Tuple {
public:
    Tuple *prev;                                       // 0
    Tuple *next;                                       // 4
    unsigned opcode;                                   // 8
    unsigned char kind;                                // c
    char field_d[0x20 - 0xd];
    unsigned field_20;                                 // 20
    char field_24[4];
    union {
        Tuple *sym;                                    // 28
        __int64 value;                                 // 28
    };
    Tuple *src;                                        // 30
    Tuple *dst;                                        // 34
};

#include "accessors.h"
CHECKED_READ(sym)

struct tagREGION {
    char field_0[8];
    Tuple *first;                                      // 8
    char field_c[0x2c - 0xc];
    unsigned char flags;                               // 2c
};

// @ 0x10253890 forced shrinkwrap off; reg t237 esi
int RgnMdIsExcept1(tagREGION *r)
{
    if (r->flags & 3)
        return 0;
    Tuple *t = r->first->next;
    if (t->opcode == 0x13b && t->src->kind == 7 && t->dst->kind == 1 && Read_sym(t->dst)->field_20 == 0x11
        && t->src->value == 1)
        return t->next->opcode == 0x574 && t->next->src->sym == Read_sym(t->dst);
    return 0;
}
