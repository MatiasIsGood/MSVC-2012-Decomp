// @ 0x10199530 open 14% partial: the source-sibling walk and only one switch arm are written; the rest of the opcode dispatch (type-size math, LgoGetDstHighDead calls, TLS table) and the profile block order are not read yet
// LmdComputeSrcHighDead: how many high bits of a tuple's source are dead
// (lglobmd.obj). Body: count the source's siblings up to a given tuple, then a
// switch on the tuple's opcode that reads type sizes and calls LgoGetDstHighDead.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    unsigned short bits;            // 0x10
    char field_12[2];
    int field_14;
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    char field_20[0x10];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

int __fastcall LgoGetDstHighDead(Tuple *);

unsigned __fastcall LmdComputeSrcHighDead(Tuple *t, Tuple *q)
{
    Tuple *src = t->src;
    int count = 0;
    Tuple *p = src;

    while (p != 0 && p != q) {
        count++;
        p = p->next;
    }
    if (p == 0)
        return 0;                   // the walk ran off the list
    switch (t->opcode) {
    case 0x13b:                     // first arm read from the listing
        if (t->dst->kind != 1 || src->kind != 1 || count != 1)
            return 0;
        return LgoGetDstHighDead(t->dst);
    }
    return 0;
}


