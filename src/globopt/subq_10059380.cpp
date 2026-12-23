// @ 0x10059380 open 5%
// GoptUpdateAvail: updates the available-expression sets of the global optimiser
// for one tuple: works out what the tuple defines and kills, and maintains the
// thread's bit vectors (0xde08 available, 0xde0c / 0xde10 anti-available).

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    unsigned char field_9;      // 0x09
    char field_a[2];
    tagSYM *root;               // 0x0c
    int field_10;
    int field_14;
    void *field_18;
    int field_1c;               // 0x1c
    unsigned field_20;          // 0x20
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    unsigned char field_3a;     // 0x3a
    char field_3b[0x11];
    int field_4c;
    int field_50;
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
    char field_1c[4];
    unsigned short line;        // 0x20
    unsigned short field_22;
    char field_24[4];
    unsigned char field_25;     // 0x25
    char field_26[0xa];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};
struct tagBV;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};
struct ThreadState {
    char field_0[0xde08];
    tagBV *avail;               // 0xde08
    tagBV *antiAvail;           // 0xde0c
    tagBV *antiAvail2;          // 0xde10
    char field_de14[0x38];
    int counter;                // 0xde4c
    char field_de50[8];
    unsigned char field_de58;   // 0xde58
    unsigned char field_de59;
    unsigned char field_de5a;   // 0xde5a
};
extern __declspec(thread) ThreadState tls_0;
extern const __int64 BIT_masks[];
extern const __int64 BIT_clear_masks[];
extern const __int64 g_100013b4[];
extern const __int64 g_100011b4[];

unsigned char __fastcall GoptIsCompromisedExpression(Tuple *t);
void __fastcall GoptKillExpr(tagSYM *sym, Tuple *t);
void __fastcall GoptKillExprSym(Tuple *t);
void __fastcall GoptKillAssigns(tagSYM *sym, Tuple *t);
void __fastcall GoptGenSym(tagSYM *sym);
int __fastcall GoptIsSymAvail(tagSYM *sym);
void __fastcall SbvMinus(void *a, void *b);
void __fastcall SbvOr(void *a, void *b);
void __fastcall SbvCopy(void *a, void *b);
void __fastcall SbvFreeNode(void *bv, void *node);
void __fastcall SbvFreeList(void *bv);
void __fastcall SbvClrBit(void *bv, unsigned bit);
void *__fastcall SbvAlloc(void *bv);
void *__fastcall SbvGetOrAddNode(void *bv, unsigned value);
int __fastcall SbvTestBit(void *bv, unsigned bit);
Tuple *__fastcall MakeHshBinary(unsigned op, TupleType type, Tuple *a, Tuple *b,
                                  void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);

void __fastcall GoptUpdateAvail(Tuple *t, int flag)
{
    tls_0.counter++;
    if (t->field_25 == 0x12)
        return;
    if (t->opcode == 0x510)
        return;
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (leaf->kind != 2)
            continue;
        tagSYM *sym = *(tagSYM **)leaf->field_24;
        if (sym->field_1c == 0)
            continue;
        if (sym->field_3a & 1)
            continue;
        if (t->field_25 == 0xe)
            continue;
        if (GoptIsCompromisedExpression(t))
            continue;
        GoptKillExpr(sym, t);
    }
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (leaf->kind == 2) {
            tagSYM *sym = *(tagSYM **)leaf->field_24;
            if (GoptIsSymAvail(sym))
                GoptGenSym(sym);
        }
    }
}

