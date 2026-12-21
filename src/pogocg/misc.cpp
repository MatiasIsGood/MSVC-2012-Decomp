// Miscellaneous pogocg functions.
#include "pogocg.h"

// @ 0x10207f20 exact
void __fastcall PogoCgAddImportEntries()
{
    tagSYMBOL *sym = g_103fa218;
    if (sym) {
        for (; sym->field_80; sym = sym->field_80)
            ;
        sym->field_80 = Eentry_list.value;
        Eentry_list.value->field_84 = &sym->field_80;
        sym->field_84 = (tagSYMBOL **)&Eentry_list;
        Eentry_list.value = g_103fa218;
    }
}

// @ 0x10209900 exact
void __fastcall PogoCgPrePassNoLTCG(tagSYMBOL *sym)
{
    tls_dd24 = sym;
    if (sym->flags_ae & 0x800)
        return;
    void *p = sym->field_8;
    tls_850 = p;
    tls_854 = *(void **)((char *)p + 4);
    startproc(sym);
    PogoFunctionInit(tls_dd24);
    dop2_GetInitialTuples();
    PogoCgPrePass(1);
    if (PogoMasterFlag.value == 2)
        PogoDbCloseFunction();
    *(unsigned *)((char *)tls_850 + 0x18) = 0;
    *(unsigned *)((char *)tls_850 + 0x1c) = 0;
    endproc();
    tls_dd24 = 0;
}
