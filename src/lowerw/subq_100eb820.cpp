// @ 0x100eb820 open 65% regalloc: the original 8-aligns its frame and keeps t/f in edi/esi with the base def in ebx; ours uses a push frame and other registers, and the indir case's block order differs
// Lowers one operand leaf: single-def temps via their defining expression, other leaves by
// kind (lowerw.obj).
struct tagFUNC;
struct tagSSR;
struct tagSYM;
struct tagSYMBOL;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char field_e[2];
    TupleType type;                // 0x10
    char field_14[4];
    Tuple *prev;                   // 0x18
    unsigned field_1c;             // 0x1c
    char field_20[4];
    tagSYM *sym;                   // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    char field_38[0x10];
    unsigned short intrin;         // 0x48
};
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;             // 0x04
    char field_8[0x10];
    Tuple *def;                    // 0x18
};
struct tagSYMBOL {
    char field_0[0x37];
    void *str;                     // 0x37
};
struct tagMOD {
    char field_0[0x398];
    unsigned field_398;            // 0x398
    char field_39c[0x60];
    unsigned field_454;            // 0x454
};
extern __declspec(thread) char tls_8[0x13000];
extern int ClrCallIL;
extern TupleType g_103fa120, g_103fa124, g_103fa108, g_103f99c4;
extern unsigned long WvmLoLoadArrElemOpcode[];
extern Tuple *WvmStreamTail;
void WvmLoExpr(tagFUNC *, Tuple *);
void WvmLoLoadSym(Tuple *);
void WvmLoSymbolAddr(Tuple *);
void WvmLoIntConst(Tuple *);
unsigned char WvmLoIndirAddr(tagFUNC *, Tuple *, int);
void WvmMakeIndirLoadStore(TupleType, unsigned char, int, int);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
Tuple *WvmMakeInstr(unsigned long, TupleType);
Tuple *AppendSrc(Tuple *, Tuple *);
tagSYM *SymMakeUserVar(tagSSR *);
Tuple *MakeUserVar(tagMOD *);
void WvmLoGetFuncDescrSym(tagSSR *, int);
int GetIndex(TupleType);
int EquivType(TupleType *, TupleType);
void __fastcall InsertBefore(Tuple *, Tuple *);

void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t)
{
    if (((1 << t->kind) & 6) && t->sym->def != 0) {
        WvmLoExpr(func, t->sym->def);
        return;
    }
    switch (t->kind) {
    case 2:                        // TK_SYM
        WvmLoLoadSym(t);
        return;
    case 3:                        // TK_DATAADDR
        WvmLoSymbolAddr(t);
        return;
    case 4: {                      // TK_CODEADDR
        tagSYM *fs = SymMakeUserVar((tagSSR *)t->sym);
        if (t->opcode != 0x505)
            return;
        if (ClrCallIL == 0) {
            tagMOD *mod = *(tagMOD **)&tls_8[0x848];
            if ((mod->field_398 & 1) == 0) {
                tagSYM *s = (tagSYM *)t->sym->symbol;
                unsigned char *mi = (unsigned char *)s->def;
                if (mi == 0 || (signed char)mi[0x14] < 0 || (signed char)mi[0x14] > 5) {
                    if (*(Tuple **)(mi + 4) == 0) {
                        WvmLoGetFuncDescrSym((tagSSR *)t->sym, 0);
                        mi = (unsigned char *)s->def;
                    }
                    WvmMakeUnary(0x693, t->type, MakeUserVar((tagMOD *)*(Tuple **)(mi + 4)));
                    return;
                }
            }
        }
        return;
    }
    case 6: {                      // TK_INDIR
        unsigned char align = WvmLoIndirAddr(func, t, 0);
        Tuple *base = t->src;
        TupleType ty = t->type;
        Tuple *def = 0;
        if (((1 << base->kind) & 6) && base->sym->def != 0)
            def = base->sym->def;
        if (def && def->kind == 0x12 && def->intrin == 0xba5) {
            if (t->field_1c & 0x100)
                WvmMakeInstr(0x6aa, g_103f99c4);   // volatile
            WvmMakeUnary(0x691, ty, ((tagSYM *)def->src->next->sym)->def->src);
            return;
        }
        if (def && def->kind == 0x12 && def->intrin == 0xba7) {
            unsigned long op;
            Tuple *r;
            if ((ty.bits & 0x1f000) == 0x7000)
                op = 0x683;
            else
                op = WvmLoLoadArrElemOpcode[GetIndex(ty)];
            r = WvmMakeInstr(op, ty);
            if (op == 0x683)
                AppendSrc(r, ((tagSYM *)def->src->next->next->sym)->def->src);
            return;
        }
        WvmMakeIndirLoadStore(ty, align, (t->field_1c >> 8) & 1, 1);
        return;
    }
    case 7:                        // TK_ICONST
        WvmLoIntConst(t);
        return;
    default:
        __assume(0);
    }
}


