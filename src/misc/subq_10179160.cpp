// build: /Zc:wchar_t-
// MscWrnAvxSseMixing from misc.obj: warn when AVX and SSE instructions are mixed.

struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    char pad_0[4];
    Tuple *next;                                   // 0x04
    unsigned opcode;                               // 0x08
    char pad_c[0x10 - 0xc];
    TupleType type;                                // 0x10
    char pad_14[0x30 - 0x14];
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                  // 0x1c
};

struct tagGRAPH {
    tagBLOCK *first;                               // 0x00
};

struct tagFUNC {
    char pad_0[8];
    tagGRAPH *graph;                               // 0x08
};

struct OpcodeDope {
    unsigned field_0;
    unsigned flags;                                // 0x04
};

extern "C" unsigned long __readfsdword(unsigned long);
extern "C" int tls_index;
extern OpcodeDope Opcode_dope[];
extern unsigned Vex_Opcodes[];
extern TupleType g_103e8184, g_103e8188, g_103e818c;
int __fastcall MscEmitWarning(int code);

// @ 0x10179160 open 65% regalloc: hot scan loop reconstructed; the AVX/SSE cold decision path (Opcode_dope bit test, EquivType chain, warnings 0x2ef/0x2f0) is approximated because the original is a jump net
int __fastcall MscWrnAvxSseMixing(tagFUNC *f)
{
    Tuple *t;
    int found = 0;
    unsigned mask = 0;

    for (t = ((tagBLOCK *)f->graph->first)->first; t; t = t->next) {
        unsigned op = t->opcode;
        unsigned dope;
        if (op == 0 || op >= 0x4f5)
            continue;
        dope = Opcode_dope[op].flags & 0x4000000;
        if (dope != 0) {
            if (op != 0x3ea && op != 0x3eb) {
                Tuple *d = t->dst;
                unsigned first = 1;
                while (d) {
                    if (!first) {
                        Tuple *s = t->src;
                        if (s == 0)
                            break;
                        if (TupleType::EquivType(*(TupleType *)&s->type, g_103e8184) ||
                            TupleType::EquivType(*(TupleType *)&s->type, g_103e8188) ||
                            TupleType::EquivType(*(TupleType *)&s->type, g_103e818c))
                            found = 1;
                        d = (Tuple *)*(unsigned *)&s->next;
                    }
                    first = 0;
                    d = (Tuple *)*(unsigned *)&d->next;
                }
            }
        }
        if (op != Vex_Opcodes[op])
            return 1;
        mask |= dope;
        if (found) {
            if (mask == 0)
                break;
            {
                char *p = (char *)((void **)__readfsdword(0x2c))[tls_index];
                unsigned char vex = *(unsigned char *)(*(void **)(p + 0x850) ? ((char *)*(void **)(p + 0x850) + 0x364) : 0);
            }
            return 1;
        }
    }
    return found;
}


