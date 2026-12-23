// LoptInsertIVUpdates: inserts induction-variable update assignments for a function.
// build: ltcg
struct tagFUNC;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    void *block;                        // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;
    union { void *sym; int field_24; };                       // 0x24
    union { int field_28; void *reg; __int64 iconst; };       // 0x28
    union { int field_2c; void *indirect; };                  // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};
struct tagSYM {
    char field_0[0x1c];
    Tuple *field_1c;
    char field_20[0x3c];
    void *field_5c;
};
struct tagFUNC {
    char field_0[0x48];
    int field_48;                       // 0x48
};

extern __declspec(thread) char tls_8[];

int LoptTranslateOpcode(int);
int LoptIsInductionVariable(Tuple *);
Tuple *MakeSym(unsigned, TupleType);
Tuple *LoptGenExpression(Tuple *, TupleType, Tuple *);
Tuple *LoptForceSrcType(Tuple *, TupleType);
Tuple *LoptMakeIVorRC(unsigned, Tuple *, Tuple *);
Tuple *GoptListPush(Tuple *, Tuple *);
Tuple *MakeTmpBinary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeTmpUnary(unsigned, Tuple *, TupleType, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *MakeUnary(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *Copy(Tuple *, int);
Tuple *HshEnterAssign(Tuple *, unsigned char);
int CmpLeafs(Tuple *, Tuple *);
void ChangeLeafType(Tuple *, TupleType);
void __fastcall InsertBefore(Tuple *, Tuple *);
void __fastcall InsertAfter(Tuple *, Tuple *);
void __fastcall Init(TupleType *, unsigned, int);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x1015e410 open 28%
void __fastcall LoptInsertIVUpdates(tagFUNC *f, unsigned short ord)
{
    char *state = tls_8;
    __assume(state != 0);
    int node = *(int *)(state + 0xddd0);
    unsigned count = ord;

    *(int *)(state + 0xdcbc) = count;
    if (ord != 0)
        *(int *)(state + 0xdcb0) = f->field_48 + count;
    while (node != -1) {
        Tuple *t = *(Tuple **)(node + 0x1c);
        Tuple *op = t->next;
        int code = LoptTranslateOpcode((int)(__int64)op);
        Tuple *iv = (Tuple *)t->field_2c;

        if (LoptIsInductionVariable(iv)) {
            Tuple *n = *(Tuple **)((char *)iv + 4);
            Tuple *sym = MakeSym(0x4fc, t->type);
            Tuple *expr = LoptGenExpression(iv, t->type, sym);
            Tuple *rc;
            if (code == 0x514) {
                rc = LoptMakeIVorRC(0x52e, n, sym);
            } else {
                Tuple *e2 = LoptGenExpression(n, t->type, sym);
                Tuple *bin = MakeTmpBinary(code, t->type, expr, e2, InsertBefore, t);
                rc = LoptMakeIVorRC(code, bin, sym);
            }
            Tuple *asg = MakeUnary(0x510, t->type, rc, rc->dst, InsertBefore, t);
            if (iv->kind == 2) {
                void *ssr = (void *)((tagSYM *)iv->sym)->field_5c;
                if (ssr != 0) {
                    Tuple *def = (Tuple *)((tagSYM *)iv->sym)->field_1c;
                    Tuple *cp = Copy(def, 0);
                    cp->type.bits ^= ((unsigned)ssr & 0x1f000) ^ (cp->type.bits & 0x1f000);
                    if (def->opcode != 0x52c && def->opcode != 0x52d) {
                        *(int *)(state + 0xdcbc) = def->line;
                        if (def->line != 0)
                            *(int *)(state + 0xdcb0) = f->field_48 + def->line;
                    }
                }
            }
            (void)asg;
        }
        node = *(int *)(node + 0x34);
    }
}
