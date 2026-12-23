#include "emission.h"
int MscSortSsr(tagSYMBOL *, int);
unsigned long ModGetL2KeyFromL1Key(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *, int);
tagSYMBOL *get_assocseg(tagSYMBOL *, tagSYMBOL *, tagFUNC *);

// @ 0x10064930 forced 0,8,1,2,3,5,7,6,4,9; frame align pad
tagSYMLIST *SymbolEmission::AllocInitSymbols(tagSYMLIST *head)
{
    tagSYMLIST *entry = head;
    tagSYMLIST *prev = 0;           // declared after entry: that order decides where entry is spilled
    while (entry) {
        tagSYMLIST *next = entry->next;
        tagSYMBOL *sym = entry->symbol;
        int remove = MscSortSsr(sym, 0);
        datalloc(sym);
        if (remove) {
            if (prev)
                prev->next = entry->next;
            else
                head = head->next;
            entry->next = 0;
        } else {
            prev = entry;
        }
        entry = next;
    }
    return head;
}

// @ 0x10064700 forced 0,1,12,13,14,2,3,4,5,6,7,8,10,11,9; frame align pad; reg t258 edi; reg sym esi; speed off
tagSYMLIST *SymbolEmission::ProcessModuleLists()
{
    tagSYMLIST *head = 0;
    tagSYMLIST **tail = &head;
    tagMOD *saved = tls_850;
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->id;
        for (tagSYMLIST *p = tls_850->emitHead; p; p = p->next) {
            tagSYMBOL *sym = p->symbol;
            if (sym->kind == 1 && (sym->flags & 0x480) &&
                !(sym->initializer->flags & 1) && !MoveInitSymToBSS(sym)) {
                tagSYMLIST *entry = (tagSYMLIST *)getmem(8, sizeof(tagSYMLIST));
                entry->symbol = sym;
                entry->next = *tail;
                *tail = entry;
                tail = &entry->next;
            }
            if (!(sym->flags & 0x480))
                datalloc(sym);
        }
    }
    tls_850 = saved;
    return head;
}

// @ 0x100f4e00 forced 0,1,2,4,5,6,13,3,7,12,14,8,10,11,9; reg init edx; speed off
tagSYMBOL *SymbolEmission::FindInitializerSymbol(tagSYMBOL *sym, int remove)
{
    unsigned long key = sym->key;
    tagSYMLIST *prev = 0;
    for (tagSYMLIST *p = tls_850->initlist; p; prev = p, p = p->next) {
        tagSYMBOL *init = p->symbol;
        unsigned long candidate = init->initializer->ref->key;
        if (Ltcg.value)
            candidate = ModGetL2KeyFromL1Key(candidate, tls_850);
        if (candidate == key) {
            if (remove) {
                tagSYMLIST *next = p->next;
                if (prev)
                    prev->next = next;
                else
                    tls_850->initlist = next;
                p->next = tls_3b8;
                tls_3b8 = p;
            }
            return init;
        }
    }
    return 0;
}

// @ 0x100f4110 forced 0,8,9,10,11,1,2,6,7,3,4,5; frame align on
void SymbolEmission::MarkInitializersForEmission()
{
    tagMOD *saved = tls_850;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = sym->nextEntry) {
        if ((sym->flags_5c & 2) && (sym->flags_8d & 8)) {
            tls_850 = sym->module;
            tagSYMBOL *init = FindInitializerSymbol(sym, 1);
            to_be_emitted(init, (init->flags_36 >> 5) & 1);
            if (DeferSymbolEmission.value)
                AppendToModuleEmitList(init, tls_850);
            EmitSymbols();
        }
    }
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        tls_854 = mod->id;
        mod->initlist = 0;
    }
    tls_850 = saved;
}

// @ 0x10116c60 exact
void SymbolEmission::AssociateInitSymbol(tagSYMBOL *sym)
{
    tagFUNC *func = tls_dcd0;
    tagSYMBOL *owner = func->symbol;
    if (owner->flags & 0x20) {
        tagSYMBOL *seg = sym->segment;
        unsigned char kind = seg->field_4b;
        tagSYMBOL *base;
        if (kind != 7 || !(base = seg->segmentBase()) ||
            (base->field_4c != 0x20 && base->field_4c != 0x1b))
            sym->segment = get_assocseg(owner, sym, func);
    }
    if (DeferSymbolEmission.value) {
        sym->associated = owner;
        if (!sym->emissionId)
            sym->emissionId = ++tls_f70c;
    }
}
