// @ 0x10114d30 open 84%
// UWExtendProlog(tagFUNC *f) from unwindmd.obj: drops prolog instructions whose results are
// already set up. Reconstructed from the listing only (no reference source for this one).
struct tagSYM {
    char field_0[0x20];
    unsigned long field_20;    // 0x20
};

class tagTuple {
public:
    tagTuple *next;            // 0x00
    char field_4[4];
    unsigned long opcode;      // 0x08
    char field_c[1];
    unsigned char flags;       // 0x0d
    char field_e[0x16];
    tagSYM *sym;               // 0x28
    char field_2c[4];
    tagTuple *src;             // 0x30
    static tagTuple *FindNextInstr(tagTuple *);
    static void MoveAfter(tagTuple *, tagTuple *);
};

struct tagBLOCK {
    char field_0[0x1c];
    tagTuple *first;           // 0x1c
};
struct tagFG {
    tagBLOCK *first;           // 0x00
};
struct tagFUNC {
    char field_0[8];
    tagFG *fg;                 // 0x08
    char field_c[0xa0];
    unsigned long field_ac;    // 0xac
};

extern __declspec(thread) char tls_0[];

void UWExtendProlog(tagFUNC *f)
{
    int allFlagged = 1;
    int sawProlog = 0;
    tagTuple *last = 0;
    for (tagTuple *t = f->fg->first->first; t != 0; t = t->next) {
        if (!(t->flags & 1))
            allFlagged = 0;
        if (t->opcode == 0x59f)
            sawProlog = 1;
        else if (t->opcode == 0x595)
            last = t;
    }
    if (!allFlagged || sawProlog || f->field_ac == 0)
        return;
    for (;;) {
        tagTuple *t = tagTuple::FindNextInstr(last);
        unsigned long slot = 0x10;
        if (t->opcode == 0x7e) {
            // the 0x7e case walks one more instruction
        } else if (t->opcode != 0x141)
            return;
        tagSYM *s = t->src->sym;
        unsigned long bit = slot < s->field_20 ? slot : 0;
        unsigned long *table = *(unsigned long **)(tls_0 + 8 + 0x113ec);
        unsigned long index = s->field_20 * 0x64;
        unsigned long shift = table[index / 4 + 0xb] + bit;
        f->field_ac &= ~(1ul << shift);
        tagTuple::MoveAfter(t, last);
    }
}
