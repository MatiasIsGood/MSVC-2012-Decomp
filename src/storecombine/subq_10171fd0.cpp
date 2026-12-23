// @ 0x10171fd0 open 4%
// Store combining: is the value a broadcast (every element the same)? (storecombine.obj)
class Tuple;

class Tuple {
public:
    void *vtable;             // +0
    Tuple *next;              // +4
    int opcode;               // +8
    unsigned char kind;       // +c
    unsigned char flags;      // +d
    unsigned char field_e;    // +e
    unsigned char condition;  // +f
    int f10, f14;             // +10 +14
    Tuple *prev;              // +18
    int f1c, f20, f24;        // +1c +20 +24
    union {
        struct { int f28, f2c; };
        __int64 value;
    };
    Tuple *src;               // +30
    Tuple *dst;               // +34
};

int __fastcall PpSsaIsBroadcast(Tuple *t, int width)
{
    Tuple *p;

    if (t->kind != 7)
        return 0;
    if (width <= 0)
        return 1;
    for (p = t->src; p != 0; p = p->next) {
        if (!(p->flags & 1))
            continue;
        if (p->kind == 7 && p->f28 != p->f2c)
            return 0;
    }
    return 1;
}
