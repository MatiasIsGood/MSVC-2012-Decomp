// Weak entry instantiation: look a symbol's weak entry up again, mark it as
// used and, when it still needs instantiating, tell the code generator.
// build: ltcg
#include <intrin.h>

struct tagMOD;

// Offsets read off the disassembly; the fields live at byte offsets that do
// not follow natural alignment, so pack the struct.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                        // 0x08
    char field_c[0x28];
    unsigned char kind;                    // 0x34: 4 = function
    char field_35;
    long usageFlags;                       // 0x36: bit 0 = was used
    char field_3a;
    union {
        long field_3b;                     // 0x3b: bit 0x8000 = needs instantiating
        struct {
            unsigned short field_3b_low;   // 0x3b
            unsigned short field_3d;       // 0x3d: bit 0 = weak entry
        };
    };
    char field_3f[0x1d];
    unsigned long weakName;                // 0x5c
};
#pragma pack(pop)

tagSYMBOL *symlook(unsigned long name, tagMOD *mod);
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int);

// Body of the p2symtab-accessors accessor. noinline keeps it a call here (the
// real body is 15 bytes; with only this one caller in the link the prepass
// would inline it, which the original build did not do). The whole-program
// link learns from the body that the call keeps ecx.
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->usageFlags, 0);
}

class SymbolEmission {
public:
    static void InstantiateWeakEntry(tagSYMBOL *sym);
};

// @ 0x100f1760 forced 0,4,1,2,3
void SymbolEmission::InstantiateWeakEntry(tagSYMBOL *sym)
{
    if (sym->kind != 4)
        return;
    unsigned weak = sym->field_3d & 1;
    __assume(weak <= 1); // Preserve the word load and mask.
    if (weak) {
        tagSYMBOL *found = symlook(sym->weakName, sym->module);
        SSMarkWasUsed(found);
        if (found->field_3b & 0x8000)
            CgMarkInstantiateAndPropagate(found, 0);
    }
}
