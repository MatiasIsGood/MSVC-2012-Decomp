// Additional bgi.obj helpers.
#include "fleet/bgi_s028.h"

// @ 0x101c8740 exact
int IsInstructionList(tagFUNC *func, Tuple *t)
{
    (void)func;
    int r = 0;
    if (t->opcode == 0x579 && *(int *)((char *)((tagSYM *)t->field_3c)->field_4 + 0x34) != 0)
        r = 1;
    else if (t->kind == 0x15 && t->opcode == 0x555)
        r = 1;
    else if (t->opcode == 0x58d)
        r = 1;
    return r;
}
