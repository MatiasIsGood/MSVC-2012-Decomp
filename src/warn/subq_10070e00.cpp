// @ 0x10070e00 open 23%
// Marking the basic blocks that end in a return or a call the whole-program analysis cares about (warn.obj).

struct tagBV;
struct tagFUNC;
struct tagSYMBOL;
struct tagSYM { unsigned type; unsigned char pad_4[0x30]; };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    unsigned char field_14[4];
    Tuple *prev;                    // 0x18
    unsigned char field_1c[4];
    unsigned field_20;              // 0x20
    unsigned char field_24[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char field_38[4];
    Tuple *condSetterList;          // 0x3c
};

struct tagBLOCK {
    unsigned char field_0[0x18];
    unsigned flags;                 // 0x18
    unsigned char field_1c[4];
    Tuple *end;                     // 0x20
};

struct tagFUNC {
    unsigned char field_0[8];
    tagBLOCK **blocks;              // 0x08: the block list head
};

extern tagSYM *EntryHasReturnUDT(Tuple *);
Tuple *__fastcall TupFindPrevInstrBB(Tuple *);
tagSYM *__fastcall TupGetFeSym(Tuple *);
Tuple *__fastcall TupFindSrcSym(Tuple *, tagSYM *);
int __fastcall IMetaTokenIsDefOfMethodSpec(char *, unsigned, unsigned);
extern int FWvmManagedNative;
extern char *Module;

// A tuple in the list is an instruction when its low flag is set.
#define W_ISINS(t) ((t)->flags & 1)

int __fastcall WrnMarkReturnBlocks(tagFUNC *f, tagBV *bv)
{
    int ret = 0;
    Tuple *p;
    tagSYM *udt;
    tagBLOCK *b;

    for (p = (*f->blocks)->end; p != 0 && p->kind != 0x1a; p = p->next)
        ;
    udt = EntryHasReturnUDT(p);
    for (b = *f->blocks; b != 0; b = (tagBLOCK *)b->field_0) {
        unsigned flags;
        unsigned bits = 0;
        Tuple *last;
        Tuple *q;

        b->flags &= ~2u;
        flags = b->flags;
        last = 0;
        for (q = b->end->prev; q != 0; q = q->prev) {
            if (W_ISINS(q)) {
                last = q;
                break;
            }
            if (q->kind == 0x19)
                break;
        }
        if (last == 0) {
            b->flags = flags | 2;
            continue;
        }
        {
            Tuple *a = last;
            unsigned char cc;
            if (last->kind == 0x11 && last->condSetterList == 0 && last->opcode != 0x2c6 && !(last->field_e & 8))
                a = TupFindPrevInstrBB(last);
            if (a == 0) {
                b->flags = flags | 2;
                continue;
            }
            {
                int bail = 0;
                unsigned o;
                while (a->kind == 0x1b || (o = a->opcode) == 0x2c6 || o == 0x2da || o == 0x2c4 || o == 0x2ca) {
                    a = a->prev;
                    for (;;) {
                        if (a == 0 || (a->kind == 0x19 && !W_ISINS(a))) {
                            bail = 1;
                            break;
                        }
                        if (W_ISINS(a))
                            break;
                        a = a->prev;
                    }
                    if (bail)
                        break;
                }
                if (bail) {
                    b->flags = flags | 2;
                    continue;
                }
                cc = a->kind;
                while (cc != 0x19) {
                    if (cc == 0x10) {
                        tagSYM *s = TupGetFeSym(a);
                        if (s != 0 && (s->type & 0x80)) {
                            bits |= 0x1020;
                            ret = 1;
                        }
                        if (s == (tagSYM *)f->blocks) {
                            bits |= 0x10;
                        } else if ((FWvmManagedNative != 0) && s != 0 && (s->type & 0x200000)) {
                            bits |= 0x10;
                        }
                    } else if (cc == 0x12 || (cc == 0xf && a->opcode == 0x4f6) ||
                               (udt != 0 && W_ISINS(a) && TupFindSrcSym(a, udt) != 0) || a->opcode == 0x2c7) {
                        bits |= 0x1000;
                        ret = 1;
                    }
                    a = a->prev;
                    if (a == 0)
                        break;
                    cc = a->kind;
                }
            }
        }
        b->flags = flags | bits;
    }
    return ret;
}
