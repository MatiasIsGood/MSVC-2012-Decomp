// build: ltcg /Ob1 /Zc:wchar_t-
#include "tuple.h"
#include "managed.h"

int MscHasStructParam(int, TupleType, unsigned long);
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;

// The compiler's per-thread state. In this file's own link it starts at +0xe0 of the thread's block.
struct ThreadState {
    char field_e0[0x850 - 0xe0];
    WvmOptions *field_850;
    char field_854[0xdca0 - 0x854];
    unsigned field_dca0, field_dca4;
};
extern __declspec(thread) ThreadState tls_e0;

// Same linked conversion as misc/formal_count.cpp: the trailing arguments are unused.
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short)
{
    TupleType type = g_103e7378;
    switch (kind) {
    case 0: break;
    case 1: type.bits = 0x1000 | (size & 0xfff); break;
    case 2: type.bits = 0x2000 | (size & 0xfff); break;
    case 3: case 11: case 12:
        type.bits = (tls_e0.field_dca0 & 0x1f000) | (size & 0xfff);
        break;
    case 4: type.bits = (tls_e0.field_dca4 & 0x1f000) | (size & 0xfff); break;
    case 5: case 10: type.bits = 0x5000 | (size & 0xfff); break;
    case 6: type.bits = 0x6000 | (size < 0x1000 ? size : 0); break;
    case 7:
        if (size)
            type.bits = 0x6000 | (size & 0xfff);
        else
            type = g_103e7394;
        break;
    case 13: type = ParsePackLength(size, 0, 0); break;
    case 14: type = g_103e7398; break;
    case 17: type = g_103e7384; break;
    case 18: type = g_103e7380; break;
    case 19: type = g_103e737c; break;
    case 20: type = g_103e7388; break;
    case 21: type = g_103e7390; break;
    case 22: type = g_103e738c; break;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
    }
    return type;
}

// @ 0x100f16b0 open 89% other: 0,2,3,4,5,6,7,9,10,12,1,8/11 forced gives the original, but the check reads the cold piece without its last byte, the int3 behind assert (pull request 519)
void WvmAllocParams(tagFUNC *func)
{
    int slot = 0;
    Tuple *entry = Tuple::FindNext(func->graph->first->marker, 0x17);
    tagSYMBOL *sym = ((tagFUNC *)entry->field_28)->symbol;
    unsigned long size = sym->returnSize;
    unsigned kind = sym->typeFlags & 31;
    unsigned attributes = sym->attributes;
    if (MscHasStructParam(attributes & 0x1c, p2type(kind, size, 0, 0), size))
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
