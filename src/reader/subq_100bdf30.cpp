// Reading a pragma tuple from the token stream.
#include "flowblocks.h"

struct tagTUPSTACK;
struct tagNODE;

// @ 0x100bdf30 open 0% partial: only the signature is pinned; the pragma reading is not reproduced
void __fastcall RdrPragma(tagFUNC *func, tagTUPSTACK **stack, tagNODE *node, Tuple **out)
{
    (void)func;
    (void)stack;
    (void)node;
    (void)out;
}
