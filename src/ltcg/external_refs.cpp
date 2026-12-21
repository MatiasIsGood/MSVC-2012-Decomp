// build: /Ob1
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x18];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned typeInfo;
    char field_3f[5];
    unsigned char flags44;
    char field_45[4];
    tagSYMBOL *next;
};
#pragma pack(pop)
void ECGAddEntryPoint(tagSYMBOL *);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);
tagSYMBOL *ModFindL2GlobDefSymByName(char *);

// @ 0x101361b0 forced 0,1,2,3,4,6,9,5~,7,8; frame align on
void LtcgMarkExtRef_OneSym(tagSYMBOL *sym)
{
    for (;;) {
        switch (sym->kind) {
        case 1:
            break;
        default:
            if (!(sym->typeInfo & 0x8000))
                return;
            ECGAddEntryPoint(sym);
        }
        sym->typeInfo |= 0x1000;
        if (sym->kind == 1 && (sym->typeInfo & 0x1e0) == 0x40)
            return;
        sym->flags |= 0x2000;
        if (sym->kind != 1 || !(sym->flags44 & 1))
            break;
        sym = sym->next;
        if (!sym)
            break;
    }
}

// @ 0x10136150 open 94% regalloc: forcing count to esi and sym to edi leaves the repeated kind check in al; a full-width second comparison folds the branch away
void LtcgMarkExtRefSyms(unsigned __int64 *refs, int count)
{
    while (count) {
        tagSYMBOL *sym = (tagSYMBOL *)refs[--count];
        unsigned kind = sym->kind;
        __assume(kind <= 255); // Keep the widened kind across both comparisons.
        if (kind == 4 || kind == 1) {
            unsigned unrestricted = (unsigned char)kind == 4 ? (sym->typeInfo >> 22) & 1 : SSGetIsWpaNoRestrict(sym);
            if (unrestricted)
                sym = ModFindL2GlobDefSymByName(sym->name);
        }
        LtcgMarkExtRef_OneSym(sym);
    }
}
