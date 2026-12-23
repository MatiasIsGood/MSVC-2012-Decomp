// Encoder: the last pass over the instructions before the inline assembly blocks are taken apart.
struct tagSYM;
class Tuple {
public:
    char field_0[4];
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char field_e[0x28 - 0xe];
    tagSYM *reg;                // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    char field_34[8];
    Tuple *list;                // 0x3c: the instructions of an inline assembly block
    static Tuple *InlineTupList(Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct FuncInfo {
    char field_0[0x20];
    unsigned flags;             // 0x20
};
struct tagFUNC {
    FuncInfo *info;             // 0x00
    int field_4;
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0x70 - 0xc];
    tagSYM *frameRegister;      // 0x70
};
unsigned long MapOpcode(unsigned long);

// @ 0x101c1e40 forced frame align pad; reg t ebx; reg inner edi; spill last#2
void EncMainstreamAsm(tagFUNC *func)
{
    unsigned framed = func->info->flags & 0x400;
    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
        next = t->next;
        if (t->kind == 0x15 && t->opcode == 0x555) {
            for (Tuple *inner = t->list; inner; inner = inner->next) {
                if (inner->flags & 1 && framed) {
                    for (Tuple *src = inner->src; src; src = src->next) {
                        if (src->opcode == 0x509) {
                            src->opcode = MapOpcode(0x4f7);
                            src->reg = func->frameRegister;
                            src->field_2c = 0;
                        }
                    }
                }
            }
            Tuple::InlineTupList(t);
        }
    }
}
