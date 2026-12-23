// Whether anything in a loop interferes with a block move that is to replace an initialising assignment (globlopt.obj).

class Tuple;

struct tagSYM {
    unsigned char field_0[0x1c];
    Tuple *def;                     // 0x1c
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 6 an indirection
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[0x24 - 0xe];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x1c - 4];
    Tuple *first;                   // 0x1c: the label
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *first;                // 0x14
    tagBLOCK *last;                 // 0x18
};

int ItfPartialInterf(Tuple *a, Tuple *b);

extern __declspec(thread) unsigned char tls_ec7c;   // a mode of the interference test, off while the loop is walked

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10158520 open
unsigned char LoptCheckBlockMoveInitInterf(Tuple *dst, Tuple *src, Tuple *init, tagLOOP *loop, unsigned char *needsMode)
{
    unsigned char saved = tls_ec7c;
    unsigned char interferes = 0;
    tls_ec7c = 0;
    if (!src) {
        for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                for (Tuple *op = t->src; op; op = op->next) {
                    if (ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
                if (t == init)
                    continue;
                for (Tuple *op = t->dst; op; op = op->next) {
                    if (ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
            }
            if (interferes)
                break;
        }
    } else {
        for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                for (Tuple *op = t->src; op; op = op->next) {
                    if (src == op && op->kind == 6) {
                        if (ItfPartialInterf(dst, op))
                            *needsMode = 1;
                        tls_ec7c = saved;
                        if (ItfPartialInterf(dst, op)) {
                            interferes = 1;
                            break;
                        }
                        tls_ec7c = 0;
                    } else if (ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                    if (t != init && IsSymOrReg(op) && op->sym->def && op->sym->def->opcode == 0x512
                        && ItfPartialInterf(op, init->src)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
                if (t == init)
                    continue;
                for (Tuple *op = t->dst; op; op = op->next) {
                    if (ItfPartialInterf(src, op) || ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
            }
            if (interferes)
                break;
        }
    }
    tls_ec7c = saved;
    return interferes;
}
