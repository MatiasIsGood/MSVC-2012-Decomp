// reader.obj: rewrite cmp(sub(x, y), 0) pairs into a subtract.
// Ported from the 2005 compiler's reader.c (reader.obj), with the 2012 names
// and offsets read off this function's disassembly.

struct tagSYM;
struct tagTUPSTACK;
enum TyBaseType { TyBaseType_0 };
enum TyFEAlign { TyFEAlign_0 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;                                           // 0
    Tuple *next;                                            // 4
    int opcode;                                             // 8
    unsigned char kind;                                     // 0xc
    unsigned char flags;                                    // 0xd
    unsigned char field_e;                                  // 0xe
    unsigned char condition;                                // 0xf
    TupleType type;                                         // 0x10
    int field_14;                                           // 0x14
    Tuple *prev;                                            // 0x18
    unsigned operandFlags;                                  // 0x1c
    unsigned short line;                                    // 0x20
    unsigned short field_22;                                // 0x22
    tagSYM *sym;                                            // 0x24
    int field_28;                                           // 0x28
    int field_2c;                                           // 0x2c
    Tuple *src;                                             // 0x30
    Tuple *dst;                                             // 0x34
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void Free(Tuple *);
    static Tuple *Copy(Tuple *, int);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeIntConst(TupleType, __int64);
};

struct tagTUPSTACK {
    tagTUPSTACK *next;              // +0
    Tuple *head;                    // +4
    Tuple *tail;                    // +8
};

extern __declspec(thread) unsigned char tls_0[0x13000];
#define tls_dcf4  (*(int *)(tls_0 + 0xdcf4))
#define tls_dd08  (*(int *)(tls_0 + 0xdd08))

extern int FWvmSafe;

Tuple *__fastcall RdrTupStackPop(tagTUPSTACK **);
void __fastcall RdrTupStackPush(tagTUPSTACK **, Tuple *);
int __fastcall MscCmpToSubIsLegal(Tuple *, unsigned char, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// Exchange the two stacks on top.
static __forceinline void RdrSwapTop2Inl(tagTUPSTACK **pstk)
{
    tagTUPSTACK *a = *pstk;
    tagTUPSTACK *b = a->next;
    *pstk = b;
    a->next = b->next;
    b->next = a;
}

// @ 0x10198e60 open 83% layout: the original keeps only the check chain hot (214 bytes) and the whole cmp-to-sub rewrite in the cold area; registers and some check shapes differ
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
            if (Tuple::CmpLeafs(c->src, cmp->src) == 0
                && Tuple::CmpLeafs(c->src->next, cmp->src->next) == 0
                && MscCmpToSubIsLegal(c, (unsigned char)((c->dst->operandFlags >> 0xe) & 0xf), t)) {
                TupleType ty = c->type;
                Tuple *nv = Tuple::MakeTmpVar(ty);
                Tuple *d = Tuple::MakeBinary(0x52d, ty, nv, c->src, c->src->next, 0, 0);
                RdrSwapTop2Inl(pstk);
                RdrTupStackPop(pstk);
                Tuple::Free(cmp);
                RdrTupStackPush(pstk, Tuple::Copy(d->dst, 0));
                RdrSwapTop2Inl(pstk);
                if ((c->type.bits & 0x1f000) == 0x2000) {
                    TupleType st((TyBaseType)1, (unsigned short)(ty.bits & 0xfff), (TyFEAlign)0);
                    tagSYM *eq = SymMakeEquiv((tagSYM *)d->dst->sym, st, ty.bits & 0xfff, 0);
                    Tuple *sy = Tuple::MakeSym(0x4fc, st, eq);
                    Tuple::ReplaceSrc(c, c->src, sy);
                    c->type = st;
                    ty = st;
                } else {
                    Tuple::ReplaceSrc(c, c->src, d->dst);
                }
                Tuple::ReplaceSrc(c, c->src->next, Tuple::MakeIntConst(ty, 0));
                return d;
            }
        }
    }
    return 0;
}
