// build: ltcg
// Marking the data symbols that a live symbol's initializer refers to.
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)

struct tagMOD;

// One item of a data symbol's initializer.
struct InitItem {
    int kind;                       // +0; 2: the address of another symbol
    InitItem *next;                 // +4
    unsigned long key;              // +8
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                 // +0x08
    char field_c[0x34 - 0xc];
    unsigned char storage;          // +0x34
    char field_35[2];
    InitItem *initializer;          // +0x37
    char field_3b[7];
    long pogoLive;                  // +0x42, bit 0: marked live by PGO
};
#pragma pack(pop)

tagSYMBOL *symlook(unsigned long key, tagMOD *module);

// In this file so that the link knows it leaves ecx alone (src/p2symtab-accessors/symtab.cpp).
__declspec(noinline) bool SSMarkIsPogoLive(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->pogoLive, 0);
}

// @ 0x10213110 forced frame align on
void LayoutSetLiveInitData(tagSYMBOL *sym)
{
    for (InitItem *item = sym->initializer; item; item = item->next) {
        if (item->kind == 2) {
            tagSYMBOL *target = symlook(item->key, sym->module);
            if (target && target->storage == 1 && SSMarkIsPogoLive(target) && target->initializer)
                LayoutSetLiveInitData(target);
        }
    }
}
