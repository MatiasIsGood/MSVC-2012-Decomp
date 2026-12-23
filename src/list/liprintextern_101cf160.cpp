#include "fleet/list_s050.h"

struct ListingModule {
    char field_0[0x394];
    unsigned char flags;
};

char *LiSizeToMasmSz(unsigned type, int size);

// Declares an external symbol in the listing: EXTRN name:PROC, or name:size for data.
// @ 0x101cf160 exact
void LiPrintExtern(tagSYMBOL *sym)
{
    if (!(sym->flags2 & 1) || (sym->flags2 & 4) ||
        !(reinterpret_cast<ListingModule *>(tls_850)->flags & 1))
        return;

    if ((sym->kind == 4 && (sym->flags & 0x1e0) == 0x80) ||
        (sym->kind == 1 && (sym->flags & 0x1e0) == 0x40)) {
        const char *size;
        tls_989c = LiPrintSegEnd(tls_989c);
        if (sym->kind == 4) {
            size = "PROC";
        } else {
            size = LiSizeToMasmSz(sym->flags & 0x1f, (int)sym->field_1c);
            if (!size)
                size = LiSizeToMasmSz(1, 1);
        }
        tls_98a0 += LiPrint("EXTRN");
        LiSetColumn(8);
        tls_98a0 += LiPrint("%s:%s", list_namestring(sym), size);
        if (sym->name[0] == '?')
            LiUndnameComment(sym, 1);
        tls_98a0 = 0;
        LiPrint(szNewline);
    }
}
