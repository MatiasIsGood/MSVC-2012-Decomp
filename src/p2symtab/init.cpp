// p2symtab.obj: initializer symbols and the symbol map.
#include "symtab.h"

extern tagIMPORT *g_103ea490;
extern const unsigned short g_10018870[];
extern tagSYMBOL *g_103ea220[0x80];
extern char g_100163b1[];
extern char g_1002a768[];

// @ 0x101e07d0 forced frame align pad
void SsrRemoveInitializerSyms(tagSYMBOL *sym)
{
    SsrRemoveFromGAllocSymList(sym, (tagSYMLIST **)((char *)sym->initinfo + 0x24));
}

// @ 0x101e08a0 exact
tagSYMBOL *get_import_helper(tagSYMBOL *sym, int)
{
    tagIMPORT *p = g_103ea490;
    do {
        if (p->sym == sym)
            return p->importsym;
        p = p->next;
    } while (p);
    return 0;
}

// @ 0x101e0910 exact
tagSYMBOL *get_nonimport_helper(tagSYMBOL *sym, int)
{
    tagIMPORT *p = g_103ea490;
    if (!p)
        return 0;
    do {
        if (p->importsym == sym)
            return p->sym;
        p = p->next;
    } while (p);
    return 0;
}

// @ 0x101e0780 exact
int FESYMMAP::RemoveEntry(tagSYMBOL *sym)
{
    MapEntry *entry = GetEntry(sym, false, true);
    return entry != 0;
}

// @ 0x101e07a0 exact
void FESYMMAP::SetIsLocalWpaNoConst(tagSYMBOL *sym, int set)
{
    MapEntry *entry = GetEntry(sym, true, false);
    entry->isLocalWpaNoConst = set;
}

// @ 0x101e07e0 forced reg t174 ecx
int FESYMMAP::TransferEntry(tagSYMBOL *sym, unsigned long hash)
{
    unsigned from = sym->hash & 0x3ff;
    unsigned to = hash & 0x3ff;
    bool moves = from != to;
    int found = 0;
    // GetEntry unlinks the entry from its bucket when the last argument is true.
    MapEntry *entry = GetEntry(sym, false, moves);
    if (entry) {
        if (moves) {
            entry->next = buckets[to];
            buckets[to] = entry;
        }
        found = 1;
    }
    return found;
}

// @ 0x101e0830 exact
unsigned short *cxx_undnamew(char *name, int)
{
    char *und = cxx_undname_aux(name, 0, 1);
    MultiByteToWideChar(0xfde9, 0, und, -1, tls_3898, 0x1020);
    return (unsigned short *)(tls_0 + 0x3898);
}

// @ 0x101e05f0 exact
void BinHeaderGetIl(tagILMAP *map, char *buf)
{
    struct EndSlot { unsigned int pad; unsigned int end; } slot;
    tagGLOBALSTATE *gs = tls_850;
    tagILPDB *pdb = gs->pdb;
    char *p = GetMoreIL(pdb, buf, &slot.end);
    map->start = p;
    map->cur = p;
    map->end = slot.end;
}

// @ 0x101e0630 open other: 326-byte name-shortener; the build's loop and register allocation differ from the original
char *GetShortFunctionName(tagSYMBOL *sym, tagFUNC *func)
{
    char *buf = 0;
    int depth = 0;
    if (!sym)
        return g_100163b1;
    if (!func || !func->name_short) {
        buf = cxx_undname_aux(sym->name, 0, 1);
        if (!buf)
            buf = pstrdup(g_1002a768, MEMPOOL_ZERO);
        char *p = buf;
        while (*p) {
            if (*p == '>') depth++;
            else if (*p == '<') depth--;
            if (depth <= 0 && p > buf) break;
            p++;
        }
        if (p > buf && p[-1] == '<') *p = 0;
        char *colon = strrchr(buf, ':');
        if (colon) {
            buf = colon + 1;
            char *q = strchr(buf, '?');
            if (q) *q = 0;
        }
        while (*buf == '`' || *buf == ' ' || *buf == '_' || *buf == '.') buf++;
        if (*buf == '~') buf++;
        char *q = buf;
        while (*q && (isalnum(*q) || *q == '_' || *q == '$')) q++;
        *q = 0;
    }
    if (func)
        func->name_short = buf;
    return buf;
}

// @ 0x101e0930 open regalloc: the original uses ebx=0, esi=TLS block, edi=size; the build allocates other registers
char *list_namestring(tagSYMBOL *sym)
{
    namestring2(sym, 1);
    char *name = (char *)tls_0 + 0x2878;
    if (tls_850 && !(tls_850->charflags & 0x40) && UncStrIsUTF8(name)) {
        MultiByteToWideChar(0xfde9, 0, name, -1, (unsigned short *)((char *)tls_0 + 0x3898), 0x1020);
        WideCharToMultiByte(0, 0, (unsigned short *)((char *)tls_0 + 0x3898), -1, name, 0x1020, 0, 0);
    }
    return name;
}

// @ 0x101e09c0 open regalloc: the original keeps the TLS block in esi, zero in ebx and the size in edi; the build differs
char *list_segnamestring(tagSYMBOL *sym)
{
    char *name = sym->name;
    char *tls = (char *)tls_0;
    tagGLOBALSTATE *gs = *(tagGLOBALSTATE **)(tls + 0x850);
    if (gs && !(gs->charflags & 0x40) && UncStrIsUTF8(name)) {
        MultiByteToWideChar(0xfde9, 0, name, -1, (unsigned short *)(tls + 0x3898), 0x1020);
        WideCharToMultiByte(0, 0, (unsigned short *)(tls + 0x3898), -1, tls + 0x2878, 0x1020, 0, 0);
        return tls + 0x2878;
    }
    return name;
}

// @ 0x101e0ac0 exact
void symmove(tagSYMBOL *sym, tagSYMTAB *from, tagSYMTAB *to)
{
    unsigned h = sym->hash & 0x3ff;
    tagSYMBOL *prev = 0;
    tagSYMBOL *p = from->buckets[h];
    while (p && p != sym) {
        prev = p;
        p = p->next;
    }
    if (prev)
        prev->next = sym->next;
    else
        from->buckets[h] = sym->next;
    sym->next = to->buckets[h];
    to->buckets[h] = sym;
}

// @ 0x101e0a40 forced reg sym esi; reg tls eax; reg t171 edx; reg t172 ecx
void remove_libentry(tagSYMBOL *sym)
{
    TagSymbolPacked *p = (TagSymbolPacked *)sym;
    if (p->flags_3b & 0x400)
        sym = get_nonimport(sym);
    tagTLS8 *tls = (tagTLS8 *)((char *)tls_0 + 8);
    if (!tls || tls->field_6e4 == 0) {
        for (unsigned i = 0; i < 0x80; i++) {
            if (g_103ea220[i] == sym) {
                g_103ea220[i] = 0;
                return;
            }
        }
    }
}

// @ 0x101e0aa0 exact
void symcopy(tagSYMBOL *sym, tagSYMTAB *tab)
{
    unsigned h = sym->hash & 0x3ff;
    tagSYMBOL *copy = dupsym(sym, MEMPOOL_ZERO);
    copy->next = tab->buckets[h];
    tab->buckets[h] = copy;
}

// @ 0x101e0870 exact
initil *find_initil(unsigned long key, tagMOD *mod)
{
    for (initil *i = mod->initlist; i; i = i->next) {
        if (i->value == key)
            return i;
    }
    assert(g_10018870, 0x1a7d);
}
