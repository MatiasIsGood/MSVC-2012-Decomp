// @ 0x1017e860 open 68% frame: the original has `and esp,-8` (8-byte aligned frame, a 64-bit temporary) plus profile-moved cold blocks; opcode switch, flag sets and operand rewrite are in place
// build: ltcg
// PtInlProcessInstr: scans one instruction of a kept block, sets the FUNC
// flags its opcode implies and rewrites local variable operands.

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;
class Tuple;

struct ThreadState {
    char field_0[0xdd28];
    int fromInlining;                   // 0xdd28
};
__declspec(thread) ThreadState tls_0;

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    union { unsigned field_24; tagSYM *sym; };
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned field_38;
    unsigned field_3c;              // 0x3c
    unsigned field_40;
    unsigned field_44;
    unsigned short intrinNum;       // 0x48
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                            Tuple *a, Tuple *b, unsigned n, unsigned char cc);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                Insert insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *a, Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[2];
    unsigned char fl7;              // 0x0b
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned key;                   // 0x20
    char field_24[4];
    int offset;                     // 0x28
    unsigned field_2c;              // 0x2c
    unsigned char alignCode;        // 0x30
    char field_31[3];
    tagSYM *field_34;               // 0x34
};

struct tagCGCALLEE {
    tagCGCALLEE *next;              // 0x00
    char field_4[8];
    void *node;                     // 0x0c
    char field_10[4];
    unsigned flags;                 // 0x14
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;                 // 0xe4
    unsigned flags2;                // 0xe8
};

struct tagBV;

extern unsigned char Opcode_dope[];
extern int SymExtractOpcode[];

int __fastcall SbvTestBit(tagBV *, unsigned);
int __fastcall InlIsNormalCall(Tuple *);
void *__fastcall GetCandidateEntry(Tuple *);
void __fastcall RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
void __fastcall WpaBUProcessUses(tagFUNC *, Tuple *, int, int);
int __fastcall SSGetIsWpaNoRestrict(tagSYM *);
void __fastcall Remove(Tuple *);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);

void __fastcall PtInlProcessInstr(tagFUNC *f, Tuple *t, tagBV *a, tagBV *b, int nested)
{
    switch (t->opcode) {
    case 0x550: {                                   // OPINTRINSIC
        unsigned n = t->intrinNum;
        if (n < 0x11f) {
            if (n != 0x11e) {
                if (n == 0xd8) {
                    f->flags |= 0x200;
                    break;
                }
                if (n != 0xdb)
                    break;
            }
        } else if (n != 0x14c) {
            if (n - 0x6c2 < 2)
                f->flags2 |= 0x40;
            break;
        }
        f->flags |= 0x100;
        break;
    }
    case 0x553: {                                   // OPASM: scan the nested stream
        f->flags |= 0x10;
        for (Tuple *s = (Tuple *)t->field_3c; s;) {
            Tuple *next = s->next;
            if (s->field_d[0] & 1)
                PtInlProcessInstr(f, s, a, b, 1);
            s = next;
        }
        break;
    }
    case 0x555:
        Remove(t);
        return;
    }

    if (t->kind == 0xe && tls_0.fromInlining != 0 && InlIsNormalCall(t) != 0) {
        char *entry = (char *)GetCandidateEntry(t);
        void *node = *(void **)(entry + 0x58);
        for (tagCGCALLEE *e = *(tagCGCALLEE **)(*(char **)f + 0x58); e; e = e->next) {
            if (e->node == node) {
                e->flags |= 2;
                break;
            }
        }
    }

    Tuple *l = t->src;
    int inDst = 0;
    for (;;) {
        if (l == 0) {
            if (inDst)
                return;
            l = t->dst;
            inDst = 1;
            if (l == 0)
                return;
        }
        if (((1u << l->kind) & 0x7e) != 0) {
            unsigned cls = (l->type.bits >> 12) & 0x1f;
            if (cls == 5)
                f->flags |= 0x20;
            RdrSetXmmFlagsFromTuple(f, l);
            if (l->kind == 2 || l->kind == 3) {
                tagSYM *s = l->sym;
                if (s->kind >= 5 && s->kind <= 0x10) {
                    if (a != 0 && SbvTestBit(a, s->base->key)) {
                        tagSYM *rs = s->base;
                        Tuple *nl = Tuple::MakeSym(SymExtractOpcode[rs->kind], l->type, rs);
                        int off = s->offset - s->base->offset;
                        if (off != 0) {
                            Tuple *c = Tuple::MakeIntConst(l->type, off);
                            Tuple::MakeTmpBinary(0x52c, l->type, nl, c, Tuple::InsertBefore, t);
                            nl = t->prev->dst;
                        }
                        if (l->kind == 2) {
                            unsigned v = (l->type.bits >> 1) & 0x7ff;
                            unsigned bits = 0, w = v;
                            while (w) { bits++; w >>= 1; }
                            unsigned char align = s->alignCode;
                            if ((unsigned char)(bits + 1) <= align)
                                align = (unsigned char)(bits + 1);
                            nl = Tuple::MakeIndir(0x4fe, l->type, 0, 0, nl, 0, 0, align);
                            if ((l->field_1c & 0x20) != 0) {
                                Tuple::MakeTmpUnary(0x510, l->type, nl, Tuple::InsertBefore, t);
                                nl = t->prev->dst;
                            }
                        }
                        if (inDst) {
                            l = ReplaceDst(t, l, nl);
                        } else {
                            tagSYM *rssr = rs;
                            l = ReplaceSrc(t, l, nl);
                            if (((1u << l->kind) & 0x1e) != 0 && (rssr->field_2c & 0x2000) != 0) {
                                WpaBUProcessUses(f, t, 2, 0);
                                if ((rssr->field_2c & 0x800000) != 0)
                                    rssr->field_2c &= ~0x2000u;
                            }
                        }
                    } else if (b != 0 && SbvTestBit(b, s->key)) {
                        l->sym = s->field_34;
                    }
                }
            }
            if ((l->kind == 2 || l->kind == 3) && (l->sym->fl7 & 0x10) != 0
                && l->sym->kind >= 5 && l->sym->kind <= 0x10
                && (1 << (l->sym->alignCode - 1)) > 4)
                f->flags2 |= 8;
        }
        l = l->next;
    }
}
