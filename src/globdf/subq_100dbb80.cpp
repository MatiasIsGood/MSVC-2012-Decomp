// @ 0x100dbb80 open 7%
// GdfInstrSdsu: rewrites the destination of an instruction as an SDSU (symbolic
// data/use) operand: finds or makes the register leaf, links it in and maintains
// the bit vectors of the global data-flow pass.

struct tagBV { void *head; signed char pool; void *next; };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;      // 0x0b
    tagSYM *root;               // 0x0c
    int field_10;
    int field_14;
    void *field_18;             // 0x18
    int field_1c;
    unsigned field_20;          // 0x20
    int field_24;
    int field_28;
    char field_2c[0xc];
    unsigned char field_38;     // 0x38
    char field_39;
    unsigned short field_3a;    // 0x3a
    char field_3c[4];
    void *field_40;
    void *field_44;
    void *field_48;
    void *field_4c;
    void *field_50;
    void *field_54;
    void *field_58;
    void *field_5c;             // 0x5c
    void *field_60;             // 0x60
};
class Tuple {
public:
    char field_0[4];
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    unsigned long type;         // 0x10
    char field_14[4];
    Tuple *prev;                // 0x18
    unsigned leafFlags;         // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;
    char field_24[4];
    unsigned char field_25;     // 0x25
    char field_26[0xa];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    char field_38[4];
    char field_3c[4];
    static Tuple *UseLink(Tuple *t);
    static Tuple *UseLeaf(Tuple *t);
    static void Free(Tuple *t);
};
extern void *RegTuple_vftable;
extern const __int64 BIT_masks[];
extern const __int64 BIT_clear_masks[];
extern const __int64 g_100013b4[];
extern const __int64 g_100011b4[];

tagSYM *__fastcall SymMakeTmpReg(TupleType type);
void __fastcall GCSetPtrRefTuple(Tuple *t);
void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *leaf);
void __fastcall UnlinkMemRefRegs(Tuple *t, Tuple *leaf);
void __fastcall set_isGcPtrRef(Tuple *t, int);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void __fastcall GdfSetAliasSymsLive(tagSYM *sym, void *list);
Tuple *__fastcall FindMemRef(Tuple *t, Tuple *leaf, Tuple **out);
void __fastcall ItfMovableInRange(Tuple *a, Tuple *b);
int __fastcall SduTypesCompatible(TupleType a, TupleType b);
int __fastcall WvmIsMBSpecialOverlap(Tuple *a, Tuple *b);
void *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFreeNode(tagBV *bv, void *node);
void *__fastcall getmem(int pool, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned size);

void __fastcall GdfInstrSdsu(Tuple *t, tagBV *bv, tagBV *a, tagBV *b, Tuple **c)
{
    Tuple *dst = t->dst;
    if (!dst || !((1 << dst->kind) & 6))
        return;
    tagSYM *sym = (tagSYM *)dst->field_24;
    if (sym->kind != 3 || sym->field_18 != 0 || (sym->field_b & 4))
        return;
    tagSYM *root = sym->root;
    if (!root)
        return;

    // The register leaf of the destination, made or taken from the free list.
    tagSYM *tmp = SymMakeTmpReg(*(TupleType *)&root->field_10);
    Tuple *reg = (Tuple *)getmem(0, 0x2c);
    memset(reg, 0, 0x2c);
    reg->kind = 1;
    reg->opcode = 0x4fb;
    reg->type = root->field_10;
    *(tagSYM **)reg->field_24 = tmp;
    *(tagSYM **)((char *)reg + 0x28) = tmp;
    Tuple *leaf = Tuple::UseLeaf(reg);
    leaf->next = dst->next;
    dst->next = leaf;

    dst->next = 0;
    if (((1 << dst->kind) & 0xffe) != 0) {
        dst->leafFlags &= ~0x40;
        if (((1 << dst->kind) & 0x60) != 0) {
            UnlinkMemRefRegs(t, dst);
        }
    }
    if (((1 << reg->kind) & 0x60) != 0)
        AppendSrcMemRefRegs(t, reg);
    GCSetPtrRefTuple(t);
    Tuple::Free(dst);
    tagSYM *regSym = (tagSYM *)reg->field_24;
    regSym->field_18 = t;
    regSym->field_38 = 1;
    regSym->field_3a |= 0x200;
}




