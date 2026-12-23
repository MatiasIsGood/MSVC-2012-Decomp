// POGO machine-description LEA fixup: numbers labels and rewrites LEA sources
// whose temporary already has a definition.
struct tagSYM;

struct TupleType {
    unsigned bits;
};

class Tuple {
public:
    char pad_00[4];
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    char pad_0d[0x17];
    unsigned short field_24; // 0x24
    char pad_26[0x0a];
    Tuple *src;              // 0x30
};

struct tagFLOWGRAPH {
    struct tagBLOCK *first;
    struct tagBLOCK *last;
};
struct tagBLOCK {
    char pad_00[0x1c];
    Tuple *marker;           // 0x1c
};
struct tagFUNC {
    char pad_00[8];
    tagFLOWGRAPH *graph;     // 0x08
    char pad_0c[0x24];
    Tuple *field_30;         // 0x30
};

struct tagSYM {
    char pad_00[0x34];
    unsigned char storage;   // 0x34
    char field_35[2];
    struct tagSYM2 *field_37; // 0x37
};
struct tagSYM2 {
    char pad_00[0x1c];
    void *field_1c;          // 0x1c
    char pad_20[4];
    unsigned short field_24; // 0x24
};

extern __declspec(thread) void *tls_dccc;
extern __declspec(thread) void *tls_123f4;

unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x10103750 open 50%
void __fastcall PogoMdLEAFixup(tagFUNC *f)
{
    void *saved = tls_dccc;
    Tuple *list = f->field_30;
    int number = 1;
    tls_dccc = f;
    for (Tuple *t = f->graph->first->marker; t != 0; t = t->next) {
        if (t->kind == 0x16) {
            if (t->opcode == 0x59f)
                number++;
        } else if (t->kind == 0x1a) {
            t->field_24 = (unsigned short)number;
        }
    }
    for (Tuple *u = list; u != 0; u = u->next) {
        int count = 1;
        for (Tuple *t = f->graph->first->marker; t != 0; t = t->next) {
            if (t->kind == 0x16) {
                if (t->opcode == 0x59f)
                    count++;
            } else if (t->opcode == 0x114) {
                Tuple *src = t->src;
                if (src->kind == 4) {
                    tagSYM *sym = (tagSYM *)(void *)src;
                    if (sym->storage == 3) {
                        tagSYM2 *owner = sym->field_37;
                        if (owner->field_1c != 0 && owner->field_24 != count)
                            src->opcode = MapOpcode(0x506);
                    }
                }
            }
        }
    }
    tls_dccc = saved;
}
