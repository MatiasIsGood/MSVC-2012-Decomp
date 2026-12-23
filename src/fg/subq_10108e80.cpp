// Cutting the tuple stream of a function into basic blocks.

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;           // +0
    Tuple *next;            // +4
    unsigned long opcode;   // +8
    unsigned char kind;     // +c
    unsigned char flags;    // +d
    unsigned char field_e;  // +e
    unsigned char condition;// +f
    TupleType type;         // +10
    unsigned field_14;      // +14
    Tuple *prev;            // +18
    unsigned operandFlags;  // +1c
    unsigned short line, field_22;  // +20
};

struct tagARC;

struct tagBLOCK {
    tagBLOCK *next;         // +0
    void *field_4;          // +4
    tagARC *incoming;       // +8
    tagARC *outgoing;       // +c
    char field_10[4];
    tagBLOCK *dfoNext;      // +14
    char field_18[4];
    Tuple *marker;          // +1c
    Tuple *last;            // +20
    char field_24[0x4c];
    int ehState;            // +70
};

struct tagFLOWGRAPH {
    tagBLOCK *first;        // +0
    tagBLOCK *last;         // +4
};

struct tagFUNC {
    void *symbol;           // +0
    int field_4;
    tagFLOWGRAPH *graph;    // +8
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dc4c;

int __fastcall FgHandlePragmas(Tuple *t);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *f, tagBLOCK *b, Tuple *t);

// @ 0x10108e80 open 19% partial: main loop skeleton from the 2005 source (fg.c:466); opcode switches and EH depth tracking not reconstructed, profile-ordered blocks differ
void __fastcall FgBuildBasicBlocks(tagFUNC *f)
{
    tagBLOCK *b = f->graph->first;
    Tuple *end = f->graph->last->last;
    Tuple *t = b->marker->next;
    int startNew = 0;
    short depth = 0;

    for (;;) {
        if (t == end)
            return;
        Tuple *next = t->next;
        if (t->kind == 0x16 && FgHandlePragmas(t)) {
            t = next;
            continue;
        }
        int leader = 0;
        if (t->kind == 0x1a || t->kind == 0x18 || t->opcode == 0x59f) {
            leader = 1;
        } else if (tls_1073c == 2) {
            if (tls_dc4c != 0 && t->kind == 0x14 && t->opcode == 0x54e)
                leader = t->operandFlags == 0x10;
        } else if (tls_1073c == 1 && t->kind == 0x14 && t->opcode == 0x54e && t->prev->kind != 0x19) {
            leader = t->operandFlags == 5;
        }
        if (startNew || leader) {
            b = FgSplitBlock(f, b, t);
            b->ehState = depth;
        }
        startNew = 0;
        if (t->kind == 0x1a)
            t->field_14 = (unsigned)b;
        t = next;
    }
}
