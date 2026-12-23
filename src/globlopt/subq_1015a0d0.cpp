// @ 0x1015a0d0 open 7%
// LoptScalarReplace: finds the scalars of a loop that can be replaced by a
// temporary: collects the candidates in bit vectors, then rewrites the uses.

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[0xb];
    int field_14;               // 0x14
    void *field_18;
    int field_1c;               // 0x1c
    unsigned field_20;          // 0x20
    char field_24[0xc];
    void *field_30;
    unsigned char field_34[6];
    unsigned short field_3a;    // 0x3a
    char field_3c[4];
    void *field_40;
    void *field_44;
    void *field_48;
    void *field_4c;
    void *field_50;
    void *field_54;
    int field_58;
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
    char field_e[6];
    unsigned long type;         // 0x10
    char field_14[4];
    Tuple *prev;                // 0x18
    unsigned leafFlags;         // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;
    char field_24[0x10];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    char field_38[4];
    void *field_3c;             // 0x3c
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0xc];
    int field_30;
};
struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *field_10;         // 0x10
    tagBLOCK *field_14;         // 0x14
    tagBLOCK *field_18;         // 0x18
    tagBLOCK *field_1c;         // 0x1c
};
struct tagBV { void *head; signed char pool; void *next; };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};
struct tagFUNC {
    char field_0[0x10];
    tagBLOCK *field_10;
    tagBLOCK *field_14;
    tagBLOCK *field_18;
    tagBLOCK *field_1c;
};

struct ThreadState {
    char field_0[0x123ec];
    int field_123ec;            // 0x123ec
};
extern __declspec(thread) ThreadState tls_0;
extern int g_103e7908;

tagBV *__fastcall BvAllocPbv(int pool);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNextEx(tagBV *bv, void *pos);
int __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall GoptListFree(void *list);
void *__fastcall GoptListPush(void *list, Tuple *t);
tagSYM *__fastcall SymKeyToSym(unsigned key);
tagSYM *__fastcall SymMakeTmpVar(TupleType type);
void __fastcall LoptAddToScalarReplaceHash(tagSYM *sym, int);
void __fastcall LoptOptimizeSinkPad(tagBLOCK *, tagBLOCK *);
int __fastcall LoptIsRegionConstant(Tuple *t);
int __fastcall CanEnreg(tagSYM *sym);
int __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
void __fastcall HshEnterAssign(Tuple *t, unsigned char);
Tuple *__fastcall MakeUnary(unsigned op, TupleType type, Tuple *a, Tuple *b,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeSym(unsigned op, TupleType type, tagSYM *sym);
Tuple *__fastcall MakeHshUnary(unsigned op, TupleType type, Tuple *a, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeMbUnary(unsigned op, TupleType type, Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
void __fastcall ChangeToAddress(Tuple *t);
void __fastcall ChangeToExtract(Tuple *t);

unsigned char __fastcall LoptScalarReplace(tagLOOP *loop, tagFUNC *f)
{
    unsigned char changed = 0;
    unsigned char changed2 = 0;
    if (loop->field_10 == 0 || loop->field_1c == 0)
        return 0;
    Tuple *first = loop->field_14->first;
    Tuple *end = loop->field_18->last;
    tagBV *bv = BvAllocPbv(9);
    bv->pool = 9;
    for (Tuple *t = first; t != end->next; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x510 || t->opcode == 0x512) {
            Tuple *leaf = t->dst;
            if (leaf->kind == 6) {
                tagSYM *sym = (tagSYM *)leaf->field_24;
                if (sym && sym->field_1c && LoptIsRegionConstant((Tuple *)sym->field_1c)) {
                    if (CanEnreg(sym)) {
                        SbvSetBit(bv, sym->field_20);
                        SbvSetBit(bv, *(unsigned *)((char *)sym + 0x20));
                    }
                }
            }
        }
    }
    if (bv->head == 0) {
        SbvFree(bv);
        return changed;
    }
    return changed;
}


