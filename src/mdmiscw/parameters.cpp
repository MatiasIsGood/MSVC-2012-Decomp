// build: /Zc:wchar_t-
#include "tuple.h"
#include "managed.h"

int MscHasStructParam(int, TupleType, unsigned long);
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100f16b0 forced 0,2,3,4,5,6,7,9,12,1,10,8/11; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg size edi; reg attributes esi; order 0 21 < 20
void WvmAllocParams(tagFUNC *func)
{
    int slot = 0;
    Tuple *entry = Tuple::FindNext(func->graph->first->marker, 0x17);
    tagSYMBOL *sym = ((tagFUNC *)entry->field_28)->symbol;
    unsigned long size = sym->returnSize;
    unsigned typeFlags = sym->typeFlags;
    unsigned attributes = sym->attributes;
    __assume(sym != 0); // An assertion here keeps the three loads in front of the arguments below.
    if (MscHasStructParam(attributes & 0x1c, p2type(typeFlags & 31, size, 0, 0), size))
        slot = 1;
    for (Tuple *arg = entry->parameters; arg; arg = arg->next) {
        if (arg->kind != 2 || arg->sym->kind != 5)
            continue;
        tagSYMBOL *param = arg->sym->root->symbol;
        if (!param)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x86);
        param->slot = slot++;
        if (tls_e0.field_850->flags & 0x1000)
            WvmAttachTypeSigSym(param);
    }
}
