#include <string.h>
enum tagMEMPOOL { Heap = 0, Pool1b = 0x1b };
class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    void *vtable;
    Tuple *next;
    char field_8[6];
    bool heap : 1;
    unsigned char field_f;
};
extern __declspec(thread) Tuple *tls_6fc[];
char *getmem(unsigned, unsigned);

// @ 0x100db760 open 60% other: the heap flag uses one sete and a shared store instead of two separate bitfield updates.
void *Tuple::operator new(unsigned size, tagMEMPOOL pool)
{
    Tuple *t = tls_6fc[size];
    if (t) {
        tls_6fc[size] = t->next;
        memset(t, 0, size);
    } else {
        t = (Tuple *)getmem(pool, size);
        if (pool == Pool1b)
            t->field_f |= 0x80;
    }
    t->heap = pool == Heap;
    return t;
}
