// @ 0x10184a00 open 84% frame: the original has the 8-aligned frame (`and esp,-8`, esp-relative slots) that a one-file build does not produce (force frame:align=on), and the rest is register allocation plus the profile's cold-block split; the 2012 body follows the 2005 source adapted to the disassembly (early Remove for a non-tree t with no dst, ChangeToExtract/ChangeLeafType before SymMakeEquiv, SymSetSyDef on def->dst->sym)
// SduRemoveTuple (sdsu.obj): delete a plain copy t (dst = src), forwarding src to the uses of dst.
// Adapted from the 2005 compiler's SduRemoveTuple (MSVC-2005-Decomp/c2/sdsu.c) to the 2012 disassembly.
// build: /Oy

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int BaseType() const { return (bits >> 12) & 0x1f; }
};
struct tagBLOCK;
struct tagSYM;
struct tagSYMBOL;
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
    union { tagBLOCK *block; unsigned operandFlags; void *region; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };
    Tuple *src;
    Tuple *dst;
    int field_38;

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void Remove(Tuple *t, int how);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static void ChangeToExtract(Tuple *t);
};

// Symbol fields read here, at the offsets the original code shows.
struct tagSYM {
    TupleType ty;           // 0
    char field_4[0x14];
    Tuple *definition;      // 0x18
    char field_1c[4];
    unsigned field_20;      // 0x20
    int field_24;           // 0x24
};

extern TupleType g_103f336c;
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, tagSYM *, TupleType, long);

static __forceinline int KindMask(Tuple *t)
{
    int mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTree(Tuple *t)
{
    return KindMask(t) && t->sym->definition != 0;
}

void __fastcall SduRemoveTuple(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *d = t->dst;
    // 8-byte union from the 2005 source (the original's frame is 8-byte aligned).
    union { Tuple *p; __int64 align8; } useLeaf;

    if (!IsTree(src)) {
        if (d == 0) {
            Tuple::Remove(t, 0);
            return;
        }
        Tuple::UnlinkDst(t, d);
        Tuple::UnlinkSrc(t, src);
        if (!IsTree(d)) {
            TupleType ty = t->type;
            int cls = ty.BaseType();
            if (cls == 6 || cls == 7) {
                Tuple *sz = Tuple::MakeIntConst(g_103f336c, ty.bits & 0xfff);
                Tuple::MakeMbUnary(0x525, ty, d, src, sz, Tuple::InsertBefore, t);
            } else {
                Tuple::MakeUnary(0x510, ty, d, src, Tuple::InsertBefore, t);
            }
        } else {
            useLeaf.p = 0;
            Tuple *user = Tuple::FindUseSym(t, d->sym, &useLeaf.p);
            Tuple *m = useLeaf.p;
            if (useLeaf.p->operandFlags & 0x80) {
                if (src->kind == 3) {
                    m = Tuple::FindMemRef(user, useLeaf.p, &useLeaf.p);
                    Tuple::ChangeToExtract(src);
                    Tuple::ChangeLeafType(src, useLeaf.p->type);
                    if (m->field_38 != 0) {
                        tagSYM *b = src->sym;
                        src->sym = SymMakeEquiv(b, (tagSYM *)b->field_24, b->ty, m->field_38);
                        if (useLeaf.p != user->src)
                            Tuple::ReplaceDst(user, m, src);
                        else
                            Tuple::ReplaceSrc(user, m, src);
                    }
                }
            } else {
                Tuple::ReplaceSrc(user, useLeaf.p, src);
            }
        }
    } else {
        if (d == 0) {
            SduRemoveNoEffectDef(src);
        } else {
            Tuple::UnlinkDst(t, d);
            Tuple *def = (Tuple *)src->sym->definition;
            Tuple::ReplaceDst(def, def->dst, d);
            if (IsTree(d))
                SymSetSyDef(def->dst->sym, def);
        }
    }
    Tuple::Remove(t, 0);
}
