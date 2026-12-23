// Frees/rewrites an OPPUSHSTATE tuple: pushes its EH state, hoists a copy of the
// pushed value and links the funclet, returning whether the tuple was a funclet user.
struct tagFUNC {
    char field_0[0x64];
    int field_64;            // 0x64: FUNC_USERS
};
struct tagSYM;

struct TupleType {
    unsigned bits;
};

struct AUX {
    char field_0[4];
    void *field_4;          // 0x04: the EHINFO of this tuple
};

class Tuple {
public:
    char pad_00[4];
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    char pad_0d[3];
    TupleType type;          // 0x10
    char pad_14[4];
    Tuple *prev;             // 0x18
    char pad_1c[8];
    tagSYM *sym;             // 0x24
    char pad_28[8];
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
    AUX *aux;                // 0x3c
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
};

struct EHINFO {
    char field_0[0x10];
    unsigned char kindFlags; // 0x10
    char field_11[3];
    EHINFO *parentState;     // 0x14
    int state;               // 0x18
    char field_1c[0x10];
    int f2c;                 // 0x2c
    int f30;                 // 0x30
    tagFUNC *funclet;        // 0x34
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;            // 0x0c
    tagSYM *nextEquiv;       // 0x10
    char field_14[4];
    Tuple *def;              // 0x18
};

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

extern TupleType g_103fa54c;
extern __declspec(thread) void *tls_db40;   // EH_Stack

void __fastcall ehstate_push(EHINFO *e);
void __fastcall EhgUpdateEhState(EHINFO *parent, int state, EHINFO *e, Tuple *t);
void __fastcall SduRemoveNoEffectDef(Tuple *src);
void __fastcall SduHoistTuple(Tuple *t);
Tuple *__fastcall MakeUnary(unsigned opcode, Tuple *dst, TupleType type, Tuple *src, InsertFn fn, Tuple *where);
Tuple *__fastcall MakeMbUnary(unsigned opcode, Tuple *dst, TupleType type, Tuple *src, Tuple *value);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value, InsertFn fn, Tuple *where);
void __fastcall RemoveDst(Tuple *t, Tuple *d);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);
int __fastcall EhGenFunclet(Tuple *t);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
void __fastcall Remove(Tuple *t);

// @ 0x100981c0 open 71%
int __fastcall NumOPPUSHSTATE(Tuple *t, int mode, int unused)
{
    EHINFO *e = (EHINFO *)t->aux->field_4;
    int notFunclet = (e->kindFlags & 0xff) != 4;
    if (notFunclet)
        ehstate_push(e);
    if (mode == 0) {
        if (notFunclet) {
            e->f30 = e->f2c;
            return 0;
        }
        return !notFunclet;
    }
    if (notFunclet || tls_db40 == e)
        EhgUpdateEhState(e->parentState, e->state, e, t);
    Tuple *src = t->src;
    if (t->dst == 0) {
        if (src && ((1 << src->kind) & 6) && src->sym->def)
            SduRemoveNoEffectDef(src);
    } else {
        TupleType ty = t->type;
        Tuple *d = t->dst;
        if (((1 << src->kind) & 6) && src->sym->def)
            SduHoistTuple(t);
        Tuple *mv;
        if (((ty.bits >> 12) & 0x1f) == 6 || ((ty.bits >> 12) & 0x1f) == 7)
            mv = MakeMbUnary(0x525, d, ty, src, MakeIntConst(g_103fa54c, (unsigned short)ty.bits & 0xfff, Tuple::InsertAfter, t));
        else
            mv = MakeUnary(0x510, d, ty, src, Tuple::InsertAfter, t);
        d = t->dst;
        if (((1 << d->kind) & 6) && d->sym->def) {
            if (d->sym->base->nextEquiv == 0)
                d->sym->def = mv;
            else
                SymSetSyDef(d->sym, mv);
        }
        RemoveDst(t, d);
    }
    if (e->funclet) {
        if (EhGenFunclet(t)) {
            RemoveSrc(t, t->src);
            t->type = g_103fa54c;
            return !notFunclet;
        }
        e->funclet->field_64--;
        t->aux->field_4 = 0;
    }
    Remove(t);
    return !notFunclet;
}
