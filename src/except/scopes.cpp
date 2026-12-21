#include "flowblocks.h"
#include "try_info.h"

struct ScopeEntry {
    tagSEHINFO *info;
    ScopeEntry *next;
};
extern __declspec(thread) ScopeEntry *tls_dbec;
extern __declspec(thread) ScopeEntry *tls_dbf0;
extern __declspec(thread) int tls_123f4;
char *getmem(unsigned, unsigned);

// @ 0x101a2080 exact
tagSEHINFO *current_try()
{
    if (tls_dbec)
        return tls_dbec->info;
    return 0;
}

// @ 0x101a22e0 exact
tagSEHINFO *enclosing_try_or_handler()
{
    ScopeEntry *entry = tls_dbec;
    if (!entry)
        return 0;
    return entry->info;
}

// @ 0x101a2300 forced 0,5/1,2,3,4
tagSEHINFO *nearest_enclosing_try()
{
    tagSEHINFO *result = 0;
    ScopeEntry *entry = tls_dbec;
    while (entry && entry->info->handler)
        entry = entry->next;
    if (entry)
        result = entry->info;
    return result;
}

// @ 0x101a2100 forced 0,1,3,2
void except_push(tagSEHINFO *info)
{
    ScopeEntry *entry = tls_dbf0;
    if (entry)
        tls_dbf0 = entry->next;
    else
        entry = (ScopeEntry *)getmem(0, sizeof(ScopeEntry));
    ScopeEntry *top = tls_dbec;
    entry->info = info;
    entry->next = top;
    tls_dbec = entry;
}

// @ 0x101085a0 forced 0,2,4,5,3,1
int FuncHasScopeExitFlow(tagFUNC *func)
{
    if (func->flags & 0x4000000)
        return 1;
    if (tls_123f4 && (func->flags & 0xa00000))
        return 1;
    return 0;
}

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x35];
    unsigned char flags_35;
    char field_36;
    Tuple *label;
    int level;
};
#pragma pack(pop)
Tuple *SehGetScopeGotoLabel(Tuple *, Tuple *, int, void (*)(Tuple *));

// @ 0x101b4420 forced 0,9,10,1,12,13/2,3,4,5,6,7,11,8
int SehShouldMaterializeTuple(Tuple *t)
{
    for (t = t->prev; t && !(t->flags & TUPLE_IS_INSTR); t = t->prev) {
        tagSYM *sym;
        if (t->kind == KIND_LABEL)
            sym = t->indirectSym;
        else if (t->kind == 0x16 && t->opcode == 0x59e)
            sym = t->reg;
        else
            continue;
        if (!sym->flags_35)
            return 1;
    }
    return 0;
}
