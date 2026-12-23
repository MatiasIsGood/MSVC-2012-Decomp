// build: ltcg /GS /EHs-c-
// fpmodel.obj, p2symtab.obj and dbg.obj: the floating-point model checks, the initializer list and file hashes.

struct initil;
struct tagSYMBOL;
struct tagSYMINIT;

struct tagMOD {
    char field_0[0x28];
    initil *initlist;       // 0x28: the initializers of the module
    char field_2c[0x2e8 - 0x2c];
    tagSYMBOL *field_2e8;    // 0x2e8
    char field_2ec[0x398 - 0x2ec];
    unsigned flags_398;     // 0x398
};

// What a symbol's field at 0xc points to: a symbol whose byte at 0x4c is its kind.
struct tagSYMINIT {
    char field_0[0x4c];
    unsigned char field_4c;  // 0x4c
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;        // 0x00
    char *name;             // 0x04
    tagMOD *module;         // 0x08
    tagSYMINIT *field_c;    // 0x0c
    char field_10[0x10];
    unsigned flags;         // 0x20
    char field_24[4];
    unsigned hash;          // 0x28
    char field_2c[8];
    unsigned char field_34; // 0x34
    char field_35[2];
    initil *initializer;    // 0x37
    unsigned long flags_3b; // 0x3b
};
#pragma pack(pop)

// An initializer record; only its link is read here.
struct initil {
    int kind;               // 0x00
    initil *subrecord;      // 0x04
    initil *next;           // 0x08
};

struct tagFUNC {
    tagSYMBOL *symbol;      // 0x00
    char field_4[0x1c];
    unsigned flags_20;      // 0x20
    char field_24[0xc0];
    unsigned flags_e4;      // 0xe4
};

class Tuple;

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagMOD *tls_850;
extern char g_10027b98[];
extern const unsigned short g_10018870[];
extern tagMOD *g_103f33b4;

void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);

// @ 0x101a3d80 open 83% regalloc: the build spills the six extracted bits to the stack; the original extracts each pair at its use and keeps only b20 in a slot. Profile block order and register choices remain.
unsigned char __fastcall FPMPrecisionsMatch(tagFUNC *a, tagFUNC *b, Tuple *t)
{
    unsigned fa = a->symbol->module->flags_398;
    unsigned fb = b->symbol->module->flags_398;
    unsigned a20 = a->flags_20;
    unsigned b20 = b->flags_20;
    unsigned a12 = (a20 >> 12) & 1;
    unsigned b12 = (b20 >> 12) & 1;
    unsigned a16 = (a20 >> 16) & 1;
    unsigned b16 = (b20 >> 16) & 1;
    unsigned a7 = (unsigned char)a20 >> 7;
    unsigned b7 = (unsigned char)b20 >> 7;
    if (((fa ^ fb) & 0x100) ||
        (((fa ^ fb) & 0x80) && ((a->flags_e4 & 0x800000) || (b->flags_e4 & 0x800000))) ||
        (a12 != b12) ||
        ((a16 != b16) && ((a->flags_e4 & 0x800000) || (b->flags_e4 & 0x800000))) ||
        (a7 != b7)) {
        if (tls_1073c == 2)
            PogoInlineWarn(a, t, g_10027b98);
        return 0;
    }
    return 1;
}

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

void free_init(initil *init);
void SsrAddInitializerSyms(tagSYMBOL *sym);
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);
