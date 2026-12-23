// @ 0x10080b40 open 1%
// Late peephole: eliminate redundant moves (peeps.obj).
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
    int f1c, f20, f24, f28, f2c;
    Tuple *src;               // +30
    Tuple *dst;               // +34
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcf4;
extern int FWvmSafe;

void __fastcall PpEliminateMoves(Tuple *t)
{
    Tuple *p;

    if (t->flags & 1) {
        for (p = t->src; p != 0; p = p->next) {
            if ((p->kind & 0x66) == 0)
                continue;
        }
    }
}
