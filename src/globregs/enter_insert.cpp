// build: /O2
// Locate the instruction where the global-register pass inserts an entry load.
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0xa];
    Tuple *prev;
    char pad_1c[4];
    unsigned short line;
    char pad_22[2];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    Tuple *dst;
    char pad_38[4];
    void *field_3c;

    static Tuple *MakeSymSimple(tagSYM *sym);
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0xf];
    Tuple *definition;
};
struct tagBLOCK {
    char pad_0[0x20];
    Tuple *end;
};
struct tagFUNC {
    char pad_0[0x48];
    int lineBase;
};
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

Tuple *__fastcall ItfDefInRange(Tuple *first, Tuple *last, Tuple *operand);
void __fastcall GrgSetLineNum(Tuple *t, tagFUNC *func);

// @ 0x1016bc80 open 77% layout: line search and cold opcode exclusions
Tuple *__fastcall GetEnterInsertPoint(tagBLOCK *block, tagSYM *sym, tagFUNC *func)
{
    Tuple *pos = block->end->prev;
    while (pos->kind == 0x1b)
        pos = pos->prev;
    if (pos->kind != 0xf) {
        if ((1u << (pos->kind & 31)) & 0xa0000) {
            if (sym->kind == 0xd) {
                Tuple *p = pos->prev;
                while (p->opcode == 0x518)
                    p = p->prev;
                if ((p->flags & 1) && p->dst && !p->dst->next &&
                    p->dst->kind == 1 && p->dst->sym->kind == 3 && p->dst->sym->definition)
                    pos = p;
            }
        } else {
            pos = pos->next;
        }
    }

    Tuple *line = pos;
    if (!(line->flags & 1)) {
        for (line = pos->prev; line && !(line->flags & 1); line = line->prev)
            ;
        if (!line) {
            for (line = pos->next; !(line->flags & 1); line = line->next)
                ;
        }
    }
    tls_dcbc = line->line;
    if (line->line)
        tls_dcb0 = line->line + func->lineBase;

    if (pos->kind == 0x11) {
        unsigned long op = pos->opcode;
        if (pos->field_3c || op == 0x54d ||
            (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af)) {
            bool move = sym->kind == 0xd;
            if (!move) {
                tagSYM *source = pos->src->next->sym;
                move = !ItfDefInRange(source->definition, pos, Tuple::MakeSymSimple(sym));
            }
            if (move)
                pos = pos->src->next->sym->definition;
        }
    }
    GrgSetLineNum(pos, func);
    return pos;
}
