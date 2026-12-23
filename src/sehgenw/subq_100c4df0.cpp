// @ 0x100c4df0 open 91% other: rebuilt from the 2005 source (sehgenw.c) and the 17.00 listing; remaining differences are profile block placement (the early return jumps to the shared epilogue here) and register allocation of the TLS/line bookkeeping
// Turns one catch handler into its funclet markers (2005 source: sehgenw.c WvmEHTransformCatch).
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct EhLink {
    int field_0;
    int field_4;
    char field_8[0xc];
    int field_14;
    unsigned char field_18;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    short field_22;
    union { tagSYM *sym; unsigned char size; unsigned char mark; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; tagSYMBOL *label; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    EhLink *link;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *FindPrevInstr(Tuple *);
};
struct tagFUNC { char field_0[0x48]; int lineBase; };
struct EHTLS {
    char field_0[0xdcb0];
    int field_dcb0;
    char pad1[8];
    int field_dcbc;
    char pad2[0xc];
    tagFUNC *field_dccc;
    char pad3[0x1297c - 0xdcd0];
    int maxDepth;
};
extern __declspec(thread) EHTLS tls_0;
extern TupleType g_103fa150;
extern const unsigned short g_1003bda0[];
char *getmem(unsigned, unsigned);
int WvmEHIsUnmanaged(tagSYMBOL *);
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);

void __fastcall WvmEHTransformCatch(Tuple *catchT, Tuple *unused, Tuple *before, int depth)
{
    if (!WvmEHIsUnmanaged((tagSYMBOL *)catchT->link->field_4))
        return;
    tls_0.field_dcbc = catchT->line;
    if (catchT->line)
        tls_0.field_dcb0 = catchT->line + tls_0.field_dccc->lineBase;
    Tuple *n = Tuple::MakeExcept(0x57d, g_103fa150);
    n->mark = 1;
    n->link = (EhLink *)getmem(0, 0x1c);
    n->link->field_18 |= 1;
    Tuple::InsertAfter(catchT, n);
    n = Tuple::MakeExcept(0x57d, g_103fa150);
    n->mark = 1;
    n->link = (EhLink *)getmem(0, 0x1c);
    n->link->field_18 |= 1;
    Tuple::InsertAfter(catchT, n);
    Tuple *p = Tuple::FindPrevInstr(before);
    tls_0.field_dcbc = p->line;
    if (p->line)
        tls_0.field_dcb0 = p->line + tls_0.field_dccc->lineBase;
    n = Tuple::MakeExcept(0x57e, g_103fa150);
    n->mark = 1;
    n->link = (EhLink *)getmem(0, 0x1c);
    n->link->field_4 = 0;
    n->link->field_0 = -1;
    catchT->link->field_14 = depth;
    n->link->field_14 = depth;
    n->link->field_18 |= 1;
    Tuple::InsertBefore(before, n);
    n = Tuple::MakeExcept(0x57f, g_103fa150);
    n->mark = 1;
    n->link = (EhLink *)getmem(0, 0x1c);
    n->link->field_18 |= 1;
    Tuple::InsertBefore(before, n);
    n = Tuple::MakeExcept(0x586, g_103fa150);
    n->mark = 1;
    n->link = (EhLink *)getmem(0, 0x1c);
    n->link->field_18 |= 1;
    Tuple::InsertBefore(before, n);
    n = Tuple::MakeExcept(0x57f, g_103fa150);
    n->mark = 1;
    n->link = (EhLink *)getmem(0, 0x1c);
    n->link->field_18 |= 1;
    Tuple::InsertBefore(before, n);
    if (tls_0.maxDepth < depth)
        tls_0.maxDepth = depth;
    if (tls_0.maxDepth >= 0x1000)
        assert(g_1003bda0, 0x181);
}
