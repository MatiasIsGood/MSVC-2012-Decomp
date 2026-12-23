// @ 0x10198e60 open 78% layout: profiled cold blocks (299 bytes) not split in ours; frame 4 bytes larger
// RdrCmpToSub from reader.obj: rewrites cmp(sub(x, y), 0) pairs into a
// subtract. 2005 reference: MSVC-2005-Decomp/c2/reader.c, RdrCmpToSub
// (0x10bd9e40); the 2012 version is larger and profiled.

struct TupleType {
    unsigned bits;
};
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[2];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    union { void *block; unsigned field_1c; };   // 0x1c
    int line;                       // 0x20
    short field_22;
    union { int field_24; struct tagSYM *sym; };   // 0x24
    union { int field_28; struct tagSYM *reg; };   // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct tagTUPSTACK {
    tagTUPSTACK *next;              // 0x00
    Tuple *head;                    // 0x04
};
struct tagSYM;

extern __declspec(thread) char tls_0[];
#define tls_dcf4 (*(int *)(tls_0 + 0xdcf4))
#define tls_dd08 (*(int *)(tls_0 + 0xdd08))
extern int FWvmSafe;

int __fastcall CmpLeafs(Tuple *, Tuple *);
int __fastcall MscCmpToSubIsLegal(Tuple *, unsigned char, Tuple *);
Tuple *__fastcall MakeTmpVar(TupleType);
Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, int, Tuple *);
Tuple *__fastcall Copy(Tuple *, int);
void __fastcall RdrTupStackPop(tagTUPSTACK **);
void __fastcall RdrTupStackPush(tagTUPSTACK **, Tuple *);
void __fastcall Free(Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned, int);
Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall MakeIntConst(TupleType, int);
TupleType __fastcall Init(TupleType *, int, unsigned);

Tuple *__fastcall RdrCmpToSub(tagTUPSTACK **pstk, Tuple *t)
{
    tagTUPSTACK *s = *pstk;
    Tuple *sub;
    Tuple *cmp;

    if (tls_dcf4 != 0 && FWvmSafe == 0 && tls_dd08 != 0 && s != 0 && s->head != 0
        && (sub = s->head->next, 1) && sub->next == 0 && sub != 0 && sub->kind == 7
        && (s = s->next) != 0 && s->head != 0 && (cmp = s->head->next, cmp->next == 0) && cmp != 0
        && cmp->opcode == 0x52d && s->next != 0
        && (s = s->next->head ? (tagTUPSTACK *)s->next->head->next : 0) != 0) {
        Tuple *c = (Tuple *)s;
        if (c->next == 0 && c->opcode == 0x53d) {
            if (CmpLeafs(c->src, cmp->src) == 0 && CmpLeafs(c->src->next, cmp->src->next) == 0
                && MscCmpToSubIsLegal(c, (unsigned char)((c->dst->field_1c >> 0xe) & 0xf), t)) {
                TupleType ty = c->type;
                Tuple *nv = MakeTmpVar(ty);
                Tuple *d = MakeBinary(0x52d, ty, nv, c->src, c->src->next, 0, 0);
                // swap the top two stack entries
                tagTUPSTACK *top = *pstk;
                tagTUPSTACK *second = top->next;
                *pstk = second;
                top->next = second->next;
                second->next = top;
                RdrTupStackPop(pstk);
                Free(cmp);
                RdrTupStackPush(pstk, Copy(d->dst, 0));
                top = *pstk;
                second = top->next;
                *pstk = second;
                top->next = second->next;
                second->next = top;
                if ((c->type.bits & 0x1f000) == 0x2000) {
                    TupleType st = Init(&ty, 1, ty.bits & 0xfff);
                    tagSYM *eq = SymMakeEquiv(d->dst->sym, st, ty.bits & 0xfff, 0);
                    Tuple *sy = MakeSym(0x4fc, st, eq);
                    ReplaceSrc(c, c->src, sy);
                    c->type = st;
                    ty = st;
                } else {
                    ReplaceSrc(c, c->src, d->dst);
                }
                ReplaceSrc(c, c->src->next, MakeIntConst(ty, 0));
                return d;
            }
        }
    }
    return 0;
}

