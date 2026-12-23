// @ 0x10079f00 open 93% regalloc: loop variable/copy and stack slots differ from the profiled original; block order is profile-split
// LmdBegin: gives the late global optimizer's SSA passes something to chew on (lglobmd.obj).
// Inserts the entry/return pseudo instructions and one OPSIDEEFFECT definition per local
// symbol the function references.
struct tagFUNC;
struct tagBV;
struct tagBLOCK;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) { }
    TupleType(const TupleType &o) : bits(o.bits) { }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall AppendDst(Tuple *a, Tuple *b);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
};

struct tagBV { char field_0[4]; unsigned char kind; };

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char fl5;
    unsigned char fl6;
    unsigned char field_b;
    tagSYM *base;
    tagSYM *equivNext;
    char field_14[0xc];
    unsigned key;
    char field_24[0x20];
    unsigned char p40;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *end;
};

struct tagGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagGraph *fg;
};

enum tagMEMPOOL { MEMPOOL_8 = 8 };

extern int NoCodeGenPass;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall LmdBeginHandleEntry(Tuple *);
void __fastcall LmdInsertExitLiveOut(Tuple *);

void __fastcall LmdBegin(tagFUNC *f, int)
{
    tagBV *seen = BvAllocPbv(MEMPOOL_8);
    seen->kind = 8;
    Tuple *entry;
    Tuple *end = f->fg->last->end;
    Tuple *t = f->fg->first->first->next;
    while (t != end) {
        Tuple *cur = t;
        t = cur->next;
        if (cur->kind == 0xf) {
            LmdBeginHandleEntry(cur);
            entry = cur;
            continue;
        }
        if (cur->kind == 0x17) {
            LmdInsertExitLiveOut(cur);
            continue;
        }
        if (!(cur->flags & 1))
            continue;
        Tuple *l = cur->src;
        int pass = 0;
        for (;;) {
            if (l == 0) {
                if (pass++)
                    break;
                l = cur->dst;
                if (l == 0)
                    break;
            }
            if (l->kind == 2) {
                tagSYM *s = l->sym;
                s->fl6 |= 0x80;
                tagSYM *base = s->base;
                int tracked;
                if (NoCodeGenPass == 0)
                    tracked = l->kind == 1
                                  ? (l->reg->kind == 3 && (l->type.bits & 0xf000) == 0x5000)
                                  : (l->kind != 2 || base->equivNext != 0
                                     || !(s->kind == 3 || s->kind == 4 || s->kind == 5 || s->kind == 6)
                                     || ((s->fl5 & 2) && !(s->fl6 & 0x80)));
                else
                    tracked = l->kind == 2 && (s->p40 & 4) != 0;
                if (tracked && l->kind != 1) {
                    if (!SbvTestBit(seen, base->key)) {
                        SbvSetBit(seen, base->key);
                        Tuple *se = Tuple::MakeExcept(0x577, base->type);
                        Tuple *d = Tuple::MakeSym(0x4fc, base->type, base);
                        Tuple::AppendDst(se, d);
                        Tuple::InsertAfter(entry, se);
                    }
                }
            }
            l = l->next;
        }
    }
    SbvFree(seen);
}
