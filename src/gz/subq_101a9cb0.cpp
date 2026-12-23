// gz: /RTCs - pad every alloca by 0x20 bytes and have the helper check the pad.
// @ 0x101a9cb0 open 87% regalloc: TLS block base gets edi instead of the original's esi; zero stores and a few call-setup orders differ; profile block order (body entirely cold) 87%
struct tagSYM;
struct tagSYMBOL {
    char pad_0[4];
    char *name;                 // 4
};
struct tagBLOCK;
struct tagPROBEINFO;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;                       // 0x20
    union { tagSYM *sym; unsigned char size; };      // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirect; };       // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;       // 0x48
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static void ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *FindNext(Tuple *, unsigned char);
};

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 4
    unsigned char kind;             // 8
    int field_c;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *definition;              // 0x18
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;            // 8
    char pad_c[0xd8];
    unsigned flags;                 // 0xe4
};

extern TupleType g_103e79cc;
extern __declspec(thread) unsigned tls_dca0;
extern __declspec(thread) tagSYMBOL *tls_e0ec;
extern const unsigned long SymExtractOpcode[];
extern int tls_index;

tagSYMBOL *__fastcall newname(unsigned int il, long len, unsigned short flags, int pool, int a, unsigned long b);
tagSYMBOL *__fastcall libentry(const char *, int, unsigned long);

void __fastcall RtcInsertAllocaChecks(tagFUNC *f)
{
    if ((f->flags & 0x1000) == 0)
        return;

    Tuple *t;
    tls_e0ec = 0;
    Tuple *pad = 0;
    for (t = f->graph->first->first; t; t = t->next) {
        if (t->kind != 0x12 || t->intrinNum != 0xd8 || t->dst == 0)
            continue;

        if (tls_e0ec == 0) {
            Tuple *entry = Tuple::FindNext(f->graph->first->first, 0x17);
            tls_e0ec = newname(3, 8, 1, 0, 4, 0);
            tls_e0ec->name = "__$AllocaPad$";
            pad = Tuple::MakeUserVar(tls_e0ec);
            Tuple::MakeUnary(0x510, *(TupleType *)&tls_dca0, pad, Tuple::MakeIntConst(*(TupleType *)&tls_dca0, 0),
                             Tuple::InsertAfter, entry);
        }

        Tuple *next = t->next;
        Tuple *def = t->src->sym->definition;
        TupleType ty = def->src->type;
        Tuple *tmp = Tuple::MakeTmpVar(ty);
        Tuple *u = Tuple::MakeTmpUnary(0x510, ty, def->src, Tuple::InsertBefore, def);
        Tuple::MakeBinary(0x52c, ty, tmp, u->dst, Tuple::MakeIntConst(ty, 0x24), Tuple::InsertBefore, def);
        Tuple::ReplaceSrc(def, def->src, tmp);
        Tuple *size = t->dst;
        if (((1 << size->kind) & 6) != 0 && size->sym->definition)
            Tuple::ChangeSDSUtoSDMU(t);
        Tuple *a1 = Tuple::MakeTmpUnary(0x50d, *(TupleType *)&tls_dca0,
                                       Tuple::MakeDataAddr(SymExtractOpcode[pad->sym->kind], pad->sym),
                                       Tuple::InsertBefore, next);
        Tuple *a2 = Tuple::MakeTmpUnary(0x50d, tmp->type, tmp, Tuple::InsertBefore, next);
        Tuple *a3 = Tuple::MakeTmpUnary(0x50d, size->type, size, Tuple::InsertBefore, next);
        tagSYMBOL *helper = libentry("_RTC_AllocaHelper@12", 0, 0);
        Tuple *call = Tuple::MakeCall(0x545, g_103e79cc, 0, Tuple::MakeCodeAddr(0x505, helper), 4,
                                     Tuple::InsertBefore, next);
        Tuple::AppendSrc(call, a3->dst);
        Tuple::AppendSrc(call, a2->dst);
        Tuple::AppendSrc(call, a1->dst);
        Tuple::MakeBinary(0x52c, size->type, size, size, Tuple::MakeIntConst(size->type, 0x20),
                          Tuple::InsertBefore, next);
    }
}
