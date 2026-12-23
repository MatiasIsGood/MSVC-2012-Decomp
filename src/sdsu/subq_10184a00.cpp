// @ 0x10184a00 open 65% frame: the original has an 8-aligned frame (`and esp,-8`, 0xc locals) that this source does not produce, so the prologue and every esp-relative slot differ; registers are assigned differently too and the profile's cold-block split is not reproduced
// SduRemoveTuple (sdsu.obj): delete a plain copy t (dst = src), forwarding src to the uses of dst.
// The Tuple layout is the shared one; the members below are declared here in the form their
// public names give (the shared header carries only a subset).

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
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
    static Tuple *MakeTmpMbUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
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
tagSYM *__fastcall SymMakeEquiv(tagSYM *, tagSYM *, TupleType, unsigned long, long);

static __forceinline bool IsTree(Tuple *t)
{
    return ((1u << t->kind) & 6) && t->sym->definition != 0;
}

void __fastcall SduRemoveTuple(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *d = t->dst;

    if (IsTree(src)) {
        if (d != 0) {
            Tuple::UnlinkDst(t, d);
            Tuple *def = (Tuple *)src->sym->definition;
            Tuple::ReplaceDst(def, def->dst, d);
            if (IsTree(d))
                SymSetSyDef((tagSYM *)d->sym, def);
        }
    } else if (d != 0) {
        Tuple::UnlinkDst(t, d);
        Tuple::UnlinkSrc(t, src);
        if (!IsTree(d)) {
            TupleType ty = t->type;
            int cls = ty.BaseType();
            if (cls == 6 || cls == 7) {
                Tuple *sz = Tuple::MakeIntConst(g_103f336c, ty.bits & 0xfff);
                Tuple::MakeTmpMbUnary(0x525, ty, d, sz, Tuple::InsertBefore, t);
            } else {
                Tuple::MakeUnary(0x510, ty, d, src, Tuple::InsertBefore, t);
            }
        } else {
            Tuple *useLeaf = 0;
            Tuple *user = Tuple::FindUseSym(t, d->sym, &useLeaf);
            Tuple *m = useLeaf;
            if ((useLeaf->operandFlags & 0x80) && src->kind == 3) {
                m = Tuple::FindMemRef(user, useLeaf, &useLeaf);
                src->kind = 2;
                Tuple::ChangeLeafType(src, src->type);
                if (m->field_38 != 0) {
                    tagSYM *b = src->sym;
                    src->sym = SymMakeEquiv(b, (tagSYM *)b->field_24, b->ty, (unsigned long)b, m->field_38);
                }
                if (useLeaf != user->src)
                    Tuple::ReplaceDst(user, m, src);
                else
                    Tuple::ReplaceSrc(user, m, src);
            } else {
                Tuple::ReplaceSrc(user, m, src);
            }
        }
    }
    Tuple::Remove(t, 0);
}
