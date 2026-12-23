// Dropping the phis that nothing uses.
struct tagBLOCK;

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[6];                           // 0x0e
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    unsigned char dead;                                 // 0x24, of a phi
    unsigned char field_25;                             // 0x25

    static void Free(Tuple *t);
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    int field_4[6];                                     // 0x04
    Tuple *first;                                       // 0x1c, the last one of the block before
    Tuple *last;                                        // 0x20
};

struct tagGRAPH {
    tagBLOCK *blocks;                                   // 0x00
};

struct tagFUNC {
    int field_0[2];                                     // 0x00
    tagGRAPH *graph;                                    // 0x08
};

static __forceinline void Unlink(Tuple *t)
{
    if (t->ud_link)
        t->ud_link->next = t->next;
    if (t->next)
        t->next->ud_link = t->ud_link;
    t->ud_link = 0;
    t->next = 0;
}

// @ 0x1008edb0 forced 0,2,10,11,12,1~,3,9,4,5,6,7,8,13; shrinkwrap off; copyprop L13#3 off
void SsaRemoveDeadPhis(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->blocks; block; block = block->next) {
        Tuple *last = block->last;
        Tuple *next;
        for (Tuple *t = block->first->next; t != last; t = next) {
            next = t->next;
            if (t->opcode == 0x529) {
                unsigned char dead = t->dead;
                if (dead) {
                    Unlink(t);
                    Tuple::Free(t);
                } else {
                    t->field_25 = dead;
                }
            }
        }
    }
}
