// Code motion over the flow graph: hoists invariant tuples out of loops
// (fgopt.obj).

struct tagBLOCK;
struct tagFUNC;

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    unsigned type;          // 0x10
    int field_14;           // 0x14
    Tuple *prev;            // 0x18
    int field_1c;           // 0x1c
    int field_20;           // 0x20
    int field_24;           // 0x24
    int field_28;           // 0x28
    int field_2c;           // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    tagBLOCK *prev;         // 0x04
    Tuple *first;
    Tuple *last;
    char field_10[0x10];
    Tuple *field_20;        // 0x20
};

struct tagFUNC {
    char field_0[8];
    struct {
        tagBLOCK *first;
        tagBLOCK *last;
    } *graph;               // 0x08
    char field_c[0xc];
};

extern __declspec(thread) char tls_0[];

// @ 0x10048d90 open 2% partial: entry flags and the first block walk only; the code-motion decision tree is not reconstructed
void __fastcall FgCodeMotion(tagFUNC *f)
{
    char *state = tls_0;
    tagBLOCK *block;
    tagBLOCK *end;

    if (*(int *)(state + 0x107fc) > 0)
        return;
    if (*(int *)(state + 0x1073c) == 1)
        return;
    block = f->graph->first->next;      // 0x20 of the first block
    end = f->graph->first;
    for (; block != end; block = block->next) {
        Tuple *t = block->first;
        for (; t; t = t->next) {
            if (t->opcode == 0x56f || t->opcode == 0x56d)
                break;
        }
    }
}

