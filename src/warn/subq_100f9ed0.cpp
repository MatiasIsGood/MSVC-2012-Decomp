// @ 0x100f9ed0 open 90%
// False4700: is the use of the auto symbol `idx` a false C4700? A block that
// can reach b defines the symbol (or b loops through a question).
struct tagSYM;
class Tuple;

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char field_e[0x16];          // 0x0e
    unsigned char field_24;     // 0x24
    unsigned char field_25;     // 0x25
};

struct tagFBV {
    unsigned __int64 *bits;     // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[0x18];
    Tuple *head;                // 0x1c
    Tuple *end;                 // 0x20
    char field_24[0x78];
    tagFBV *dom;                // 0x9c
    char field_a0[8];
    tagFBV *reach;              // 0xa8
    char field_ac[4];
    tagBLOCK *lploop;           // 0xb0
    char field_b4[4];
    int number;                 // 0xb8
};

struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;          // 0x08
};

extern unsigned __int64 BIT_masks[];
extern __declspec(thread) tagSYM *tls_11558[];

int __fastcall WrnHasDefOfAutoSym(Tuple *, tagSYM *);
int __fastcall WrnQuestionIsC4701(tagBLOCK *, tagSYM *);

static __forceinline unsigned char WarnFbvTestBit(unsigned n, tagFBV *v)
{
    return (unsigned char)((v->bits[n >> 6] & BIT_masks[n & 63]) != 0);
}

int __fastcall False4700(tagFUNC *f, tagBLOCK *b, unsigned long idx)
{
    tagSYM *s = tls_11558[idx];
    tagBLOCK *o;

    for (o = *f->blocks; o != 0; o = o->next) {
        int num = o->number;
        if (num == -1 || !WarnFbvTestBit(num, b->reach))
            continue;
        if (o != b) {
            if (!WarnFbvTestBit(b->number, o->dom)) {
                Tuple *t;
                for (t = o->head->next; t != o->end; t = t->next) {
                    if ((t->flags & 1) && t->field_25 != 0 && WrnHasDefOfAutoSym(t, s) != 0)
                        return 1;
                }
            }
        } else if (o->lploop != 0 && WrnQuestionIsC4701(o, s))
            return 1;
    }
    return 0;
}
