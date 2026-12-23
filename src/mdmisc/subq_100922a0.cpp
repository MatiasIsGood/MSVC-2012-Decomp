// Insert the entry and exit tuples of a function during lowering.
#include "flowblocks.h"

void __fastcall MdmRegArgInfoClear();

// @ 0x100922a0 open 1% partial: only the entry block/register-argument probe is reproduced; the entry/exit tuple construction is not
void __fastcall MdmInsertEntryExit(tagFUNC *func)
{
    tagFUNC *f = *(tagFUNC **)func;
    (void)f;
    Tuple *block = (Tuple *)((char *)func + 0x2c);
    block = *(Tuple **)((char *)func + 0x2c);
    if (block && block->prev) {
        MdmRegArgInfoClear();
    }
}
