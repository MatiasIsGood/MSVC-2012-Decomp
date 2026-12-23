// @ 0x10141c00 open 73% regalloc: 2012 split body differs from the 2005 source around SmdBestType; frame 4 bytes larger
// SzoRemoveOpImp from sizeopt.obj: the body of SzoRemoveOp (delete a no-op
// convert/assign, folding it into its source's definition when possible),
// split out with an extra flag and type out-parameter. Transcribed from the
// 2005 source (MSVC-2005-Decomp c2/sizeopt.c, SzoRemoveOp) against this listing.

class TupleType {
public:
    unsigned bits;
};
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0x16];
    union { int field_24; struct tagSYM *sym; };   // 0x24
    union { int field_28; struct tagSYM *reg; };   // 0x28
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    TupleType type;                 // 0x10 -> read through field_10
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                   // 0x0c
    char field_10[8];
    Tuple *definition;              // 0x18
    char field_1c[0xc];
    int offset;                     // 0x28
    char field_2c[0xc];
    unsigned short savedHz;          // 0x38
    unsigned char savedSx;          // 0x3a
};
#pragma pack(pop)

int __fastcall MdTmpregIsColored(Tuple *);
TupleType *__fastcall SmdBestType(TupleType *out, Tuple *src, Tuple *dst);
Tuple *__fastcall UnlinkDst(Tuple *, Tuple *);
void __fastcall Remove(Tuple *);
void __fastcall SzoReplace(Tuple *, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *));
void __fastcall SzoResetLeafHiZero(Tuple *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall SzoRetypeLeaf(Tuple *, TupleType, int);
Tuple *__fastcall FindUse(Tuple *, Tuple **);
void __fastcall RemoveSrc(Tuple *, Tuple *);
void __fastcall TupReplaceDst(Tuple *, Tuple *);

__forceinline int symLeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
int __fastcall SzoRemoveOpImp(Tuple *t, int arg, TupleType *type)
{
    Tuple *src = t->src;
    Tuple *dst;
    Tuple *def;
    Tuple *use;
    tagSYM *ssym;
    TupleType ty;
    unsigned op;
    int one = 1;

    if (symLeafMask(src)) {
        ssym = src->sym;
        def = ssym->definition;
        dst = t->dst;
        if (def != 0 && symLeafMask(dst) && dst->sym->definition != 0) {
            tagSYM *hw;
            unsigned short savedHz;
            unsigned char savedSx;
            if (MdTmpregIsColored(src) == 0 ||
                (hw = src->reg, ssym->base == hw->base))
                hw = 0;
            savedHz = dst->sym->savedHz;
            savedSx = dst->sym->savedSx;
            if (def->dst->sym->offset <= 0 && ssym->offset <= 0) {
                tagSYM *ns;
                UnlinkDst(t, dst);
                Remove(t);
                dst->sym->definition = 0;
                SzoReplace(def, def->dst, dst, TupReplaceDst);
                ns = def->dst->sym;
                ns->savedHz = savedHz;
                ns->savedSx = savedSx;
                SzoResetLeafHiZero(def->dst);
                ns = def->dst->sym;
                if (ns->base->base == 0)
                    ns->definition = def;
                else
                    SymSetSyDef(ns, def);
                if (hw == 0)
                    return 0;
                def->dst->reg = hw;
                FindUse(def, &use);
                use->reg = hw;
                return 0;
            }
        }
    }
    op = t->opcode;
    if (op != 0x510 && (op < 0x514 || op > 0x516))
        RemoveSrc(t, t->src->next);
    t->opcode = MapOpcode((op == 0 || op > 0x4f5) ? 0x510 : 0x13b);
    src = t->src;
    dst = t->dst;
    ty = *SmdBestType(&ty, src, dst);
    if (type)
        *type = ty;
    SzoRetypeLeaf(t->src, ty, 0);
    SzoRetypeLeaf(t->dst, ty, 0);
    t->type = ty;
    dst = t->dst;
    if (dst->sym->definition) {
        tagSYM *ds = dst->sym;
        if (ds->base->base == 0)
            ds->definition = t;
        else
            SymSetSyDef(ds, t);
    }
    return 0;
}



