// @ 0x100a3260 open 50% other: the 2005 body adapted to the 2012 names covers the tuple walk, the 0x510/0x511 peephole and the leaf type fixes; the block-intrinsic, SDSU/SDMU merge and question-tuple paths are approximated
// GoptCleanUp: the global optimiser's last pass over the tuples - peepholes, block intrinsics and dead tuples.
struct tagFUNC;
struct tagSYM;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned lflags2;               // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };  // 0x24
    union { int field_28; tagSYM *reg; };        // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned short intrin;          // 0x48
    unsigned char field_4a;
    unsigned char field_4b;
};
struct tagSYM {
    unsigned type;                  // 0x00
    char field_4[4];
    unsigned char storage;          // 0x08
    unsigned char flags_9;          // 0x09
    unsigned char flags_a;          // 0x0a
    unsigned char flags_b;          // 0x0b
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    unsigned field_14;
    Tuple *definition;              // 0x18
    unsigned field_1c;
    unsigned long number;           // 0x20
    long size;                      // 0x24
    long offset;                    // 0x28
    long frameOffset;               // 0x2c
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;              // 0x08
    char field_c[0x3c];
    int field_48;                   // 0x48
    char field_4c[0x98];
    unsigned field_e4;              // 0xe4
};

extern int tls_index;
extern __declspec(thread) char tls_0[];
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

int __fastcall CmpLeafs(Tuple *a, Tuple *b);
int __fastcall QuerySideEffectHelper(Tuple *t, int flag);
void __fastcall GoptRemove(Tuple *t);
unsigned char __fastcall get_kind(Tuple *t);
int __fastcall IsShiftOp(Tuple *t);
int __fastcall IsCompatibleWith(tagSYM *a, TupleType type);
void __fastcall FixIval(TupleType type, int lo, int hi);
void __fastcall SetKind(Tuple *t, unsigned char kind);
int __fastcall MapOpcode(unsigned long opcode);
int __fastcall HasVolatile(Tuple *t);
int __fastcall MdmPutShorteningConverts();
void __fastcall MscHandleBlockIntrinsic(Tuple *t, unsigned size);
void *__fastcall LoptRemoveBlockMoveInitType(void *out, Tuple *t, unsigned char *flag);
void __fastcall ChangeSDSUtoSDMU(tagSYM *sym);
void __fastcall Remove(Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned size, int flag);
Tuple *__fastcall MakeTmpReg(TupleType type);
Tuple *__fastcall MakeUnary(int opcode, Tuple *dst, TupleType type, Tuple *src, void *insert, Tuple *where);
Tuple *__fastcall MakeTmpUnary(int opcode, TupleType type, Tuple *src, void *insert, Tuple *where);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *leaf, Tuple *by);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *leaf, Tuple *by);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

void __fastcall GoptCleanUp(tagFUNC *func)
{
    *(int *)(tls_0 + 0xde6c) = 0;
    Tuple *end = func->blocks[0]->end;
    Tuple *t;
    Tuple *next;
    unsigned char noBlockOp = 0;

    for (t = func->blocks[0]->first->next; t != end; t = next) {
        Tuple *l;

        next = t->next;
        if (t->line) {
            *(unsigned short *)(tls_0 + 0xdcbc) = t->line;
            *(unsigned *)(tls_0 + 0xdcb0) = func->field_48 + t->line;
        }
        if (t->opcode == 0x510 || t->opcode == 0x511) {
            if (!CmpLeafs(t->dst, t->src) && !QuerySideEffectHelper(t, 1)) {
                GoptRemove(t);
                continue;
            }
            unsigned cls = (t->type.bits >> 12) & 0x1f;
            if (cls == 6 || cls == 7) {
                SetKind(t, 0xd);
                t->opcode = MapOpcode((HasVolatile(t) != 0) * 2 + 0x525);
            }
        }
        if (t->flags & 1) {
            for (l = t->src; l; l = l->next) {
                l->lflags2 &= ~0x80;
                if ((1 << l->kind) & 6) {
                    tagSYM *s = l->sym;
                    TupleType ty;
                    if (t->kind == 1 && !(l->lflags2 & 0x20) && t->opcode != 0x1e6 &&
                        (!IsShiftOp(t) || l != t->src))
                        ty = l->type = t->type;
                    else
                        ty = l->type;
                    if (l->kind == 1 && s->storage == 1) {
                        Tuple *d = s->definition;
                        if (d && l->reg->storage != 1 &&
                            (int)(ty.bits & 0xfff) < l->reg->size &&
                            (MdmPutShorteningConverts() || l->reg->size == 8))
                            ReplaceSrc(t, l, MakeTmpUnary(0x514, l->type, d->dst, InsertBefore, t)->dst);
                    }
                    if (!IsCompatibleWith(s, ty))
                        l->sym = SymMakeEquiv(s, ty, ty.bits & 0xfff, 0);
                } else if (l->kind == 2) {
                    TupleType ty;
                    int shift;
                    __int64 v;
                    if (t->kind == 1 && t->opcode != 0x1e6 && (!IsShiftOp(t) || l != t->src))
                        ty = t->type;
                    else
                        ty = l->type;
                    v = l->size;
                    shift = (8 - (ty.bits & 0xfff)) * 8;
                    if ((ty.bits & 0xf000) == 0x2000)
                        v &= 0xffffffffffffffffui64 >> shift;
                    else
                        v = (v << shift) >> shift;
                    l->size = (unsigned char)v;
                    l->type = ty;
                } else if (((1 << l->kind) & 0x60) && t->kind == 1 && t->opcode != 0x1e6 &&
                           (!IsShiftOp(t) || l != t->src)) {
                    l->type = t->type;
                }
            }
            for (l = t->dst; l; l = l->next) {
                l->lflags2 &= ~0x80;
                if (l->kind == 1) {
                    tagSYM *s = l->sym;
                    if (s->field_1c && !IsCompatibleWith(s, l->type))
                        l->sym = SymMakeEquiv(s, l->type, l->type.bits & 0xfff, 0);
                }
            }
        }
        if (t->kind == 0x12) {
            Tuple *l2 = t->src;
            if (l2 && l2->kind == 1) {
                Tuple *d = l2->sym->definition;
                if (d && d->opcode == 0x510) {
                    Tuple *v = d->src;
                    TupleType ty = v->type;
                    v->type = ty;
                    Tuple *s = MakeTmpReg(ty);
                    Tuple *r = (Tuple *)MakeTmpReg(ty);
                    (void)r;
                    (void)s;
                    (void)v;
                }
            }
        }
        if (t->kind == 0x10) {
            unsigned char flag = 0;
            void *res = LoptRemoveBlockMoveInitType(&t->src, t, &flag);
            int resSize = *(int *)res;
            if (!flag) {
                t->intrin = 0x96;
                MscHandleBlockIntrinsic(t, resSize);
            }
        }
        if (t->kind == 1 && (t->intrin == 0xac || t->intrin == 0xad)) {
            unsigned short to = t->intrin == 0xac ? 0x96 : 0x97;
            unsigned size = 0x8000;
            Tuple *c = t->src;
            for (; c; c = c->next) {
                if (c->kind == 2)
                    break;
            }
            if (c) {
                size = (unsigned short)c->size;
                noBlockOp = (unsigned char)((c->lflags2 >> 3) & 1);
            }
            if (!noBlockOp) {
                t->intrin = to;
                MscHandleBlockIntrinsic(t, size);
            }
        }
    }
    if (*(unsigned char *)(tls_0 + 0xde6a) == 0)
        func->field_e4 &= ~0x1000;
}
