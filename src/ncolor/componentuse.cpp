// The first instruction of a value's component that uses a symbol.
struct tagSYM;

class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    static Tuple *FindSrcSym(Tuple *, tagSYM *);
};

struct TlsTableState {
    char pad[0xf654];
    Tuple **tuples;
};
extern __declspec(thread) TlsTableState tls_0;

// @ 0x100c64d0 forced 0,4,5,1,2,6,8,3,7
Tuple *NColFindFirstComponentUse(tagSYM *sym, unsigned component)
{
    Tuple **table = tls_0.tuples;
    Tuple *end = table[component];
    Tuple *t = table[component - 1]->next;
    for (;;) {
        if (t == end->next)
            return end;
        if ((t->flags & 1) && Tuple::FindSrcSym(t, sym))
            return t;
        t = t->next;
    }
}
