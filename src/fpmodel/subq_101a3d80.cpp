// @ 0x101a3d80 open 62%
// fpmodel.obj: do two functions agree on the floating-point model bits.

class Tuple;
struct tagMOD;
struct tagSYMBOL;

struct tagMOD {
    char field_0[0x398];
    unsigned pragstat;              // 0x398
};

struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                 // 0x08
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    char field_4[0x1c];
    TupleType type;                 // 0x20
    char field_24[0xc0];
    unsigned flags;                 // 0xe4
};

extern __declspec(thread) int tls_1073c;   // Pogo flag
void __fastcall PogoInlineWarn(tagFUNC *, Tuple *, char *);

unsigned char __fastcall FPMPrecisionsMatch(tagFUNC *a, tagFUNC *b, Tuple *site)
{
    unsigned ap = a->symbol->module->pragstat;
    unsigned bp = b->symbol->module->pragstat;
    unsigned typeA = a->type.bits;
    unsigned typeB = b->type.bits;
    do {
        if ((ap ^ bp) & 0x100)                                   // strict
            break;
        if (((ap ^ bp) & 0x80) &&                                // fast, mixed
            ((a->flags & 0x800000) || (b->flags & 0x800000)))
            break;
        if (((typeA >> 12) & 1) != ((typeB >> 12) & 1))
            break;
        if (((typeA >> 16) & 1) != ((typeB >> 16) & 1)) {
            if ((a->flags & 0x800000) || (b->flags & 0x800000))
                break;
        }
        if (((unsigned char)typeA >> 7) != ((unsigned char)typeB >> 7))
            break;
        return 1;
    } while (0);
    if (tls_1073c == 2)
        PogoInlineWarn(a, site, "Precisions don't match");
    return 0;
}
