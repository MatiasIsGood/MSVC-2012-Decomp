// @ 0x10146070 open 0%
// Lowering one tuple from the tree form into machine-level tuples (lower.obj).

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
};

Tuple *__fastcall LoLowerTuple(Tuple *t)
{
    if (t->opcode == 0)
        return t;
    return t;
}
