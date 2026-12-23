// @ 0x101a3d80 open 61% regalloc: the original keeps b in edx and ap/bp in edi/ecx with ebx holding a->bits; this build moves b to edi and folds the per-bit compares differently 61%
// fpmodel.obj: do the two functions agree on the floating-point model bits
// (2005 reference: fpmodel.c FPMPrecisionsMatch, adapted to the 17.00 field layout).

struct tagMOD {
    char field_0[0x398];
    unsigned flags;                 // 0x398
};
struct tagSYM {
    char field_0[8];
    tagMOD *mod;                    // +8
};
struct tagFPBits {
    unsigned field_0 : 7;
    unsigned fpfFast : 1;           // bit 7
    unsigned field_8 : 4;
    unsigned fpfStrict : 1;         // bit 12
    unsigned field_13 : 3;
    unsigned fpf80 : 1;             // bit 16
    unsigned field_17 : 15;
};
struct tagFUNC {
    tagSYM *sym;                    // +0
    char field_4[0x1c];
    tagFPBits bits;                 // +0x20
    char field_24[0xc0];
    unsigned flags;                 // +0xe4
};
class Tuple;

extern __declspec(thread) int tls_1073c;
extern char g_10027b98[];
void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);

unsigned char __fastcall FPMPrecisionsMatch(tagFUNC *a, tagFUNC *b, Tuple *site)
{
    unsigned ap = a->sym->mod->flags;
    unsigned bp = b->sym->mod->flags;

    for (;;) {
        if ((ap ^ bp) & 0x100)
            break;
        if (((ap ^ bp) & 0x80)
            && ((a->flags & 0x800000) || (b->flags & 0x800000)))
            break;
        if (a->bits.fpfStrict != b->bits.fpfStrict)
            break;
        if (a->bits.fpf80 != b->bits.fpf80
            && ((a->flags & 0x800000) || (b->flags & 0x800000)))
            break;
        if (a->bits.fpfFast != b->bits.fpfFast)
            break;
        return 1;
    }
    if (tls_1073c == 2)
        PogoInlineWarn(b, site, g_10027b98);
    return 0;
}
