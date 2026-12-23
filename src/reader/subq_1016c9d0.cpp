// @ 0x1016c9d0 open 83% layout: profile-moved cold blocks plus register/spill choices; calls, offsets and the hot-path structure match
// build: ltcg
// RdrEmitPostList: finishes a read node's post list.

struct tagNODE {
    int op;                             // 0x00
};

struct tagFUNC {
    char field_0[0x18];
    void *symtab;                       // 0x18
};

// The thread's context block; only what this function reads is named.
struct ThreadState {
    char field_0[0xdcd0];
    tagFUNC *func;                      // 0xdcd0
    int field_dcd4;
    int field_dcd8;
    int field_dcdc;
    int rtcUninit;                      // 0xdce0
    char field_dce4[0x10];
    int field_dcf4;                     // 0xdcf4
    char field_dcf8[0x4c];
    int volatileOpsConverted;           // 0xdd44
    char field_dd48[0x123f4 - 0xdd48];
    int field_123f4;                    // 0x123f4
};
__declspec(thread) ThreadState tls_0;
extern int FWvmSafe;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;

struct tagSYM {
    char field_0[8];
    unsigned char kind;                 // 0x08
    char field_9[2];
    unsigned char fl7;                  // 0x0b
    char field_c[0xc];
    Tuple *def;                         // 0x18
};

class Tuple {
public:
    void *field_0;
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    char field_d[3];
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    char field_1c[8];
    tagSYM *sym;                        // 0x24
    char field_28[8];
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};

struct tagTUPSTACK {
    tagTUPSTACK *next;                  // 0x00
    void *held;                         // 0x04
    Tuple *tail;                        // 0x08
};

extern TupleType g_103ea4cc, g_103ea4bc;
void __fastcall RdrGetCondCode(tagTUPSTACK **);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void __fastcall RdrAppendPostList(tagTUPSTACK *);
void __fastcall RdrMoveCmpToBranch(Tuple *, tagTUPSTACK *);
Tuple *__fastcall MakeTmpVar(TupleType);
Tuple *__fastcall MakeTmpReg(TupleType);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
void __fastcall InsertListAfter(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall MakeUserVar(void *);
int __fastcall HasVolatile(Tuple *);
void *__fastcall newnametab(void *, int, int, int, int, int, int, int);
typedef void (__fastcall *Insert)(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);

void __fastcall RdrEmitPostList(tagTUPSTACK **pstk, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    Tuple *v;
    TupleType ty;
    int noq = 0;

    if (tls_0.rtcUninit == 0 && (n->op == 0x38 || n->op == 0x39)) {
        RdrGetCondCode(&s);
        noq = 1;
    }
    v = RdrTopStackDst(s, noq, g_103ea4cc);
    if ((tls_0.rtcUninit != 0 || n->op == 0xbd || n->op == 0x41 || n->op == 0x3b
         || n->op == 0x3e || n->op == 0x40)
        && (((1u << v->kind) & 6) == 0 || v->sym->kind != 3 || v->sym->def != 0)) {
        ty = v->type;
        Tuple *var;
        Tuple *st;
        if ((ty.bits >> 12 & 0x1f) == 6 || (ty.bits >> 12 & 0x1f) == 7) {
            var = MakeUserVar(
                newnametab(tls_0.func->symtab, 6, ty.bits & 0xfff, 1, 0, 4, 0, 0));
            int op = tls_0.volatileOpsConverted ? 0x525 : (HasVolatile(v) ? 0x527 : 0x525);
            unsigned short szv = (unsigned short)(ty.bits & 0xfff);
            Tuple *sz = MakeIntConst(g_103ea4bc, szv);
            st = MakeMbUnary(op, ty, var, v, sz, InsertListAfter, s->tail);
        } else {
            var = MakeTmpVar(ty);
            var->sym->fl7 |= 4;
            st = MakeUnary(0x510, ty, var, v, InsertListAfter, s->tail);
        }
        s->tail = st;
        v = var;
    }
    if (((1u << v->kind) & 6) == 0 || v->sym->kind != 3) {
        ty = v->type;
        if ((ty.bits >> 12 & 0x1f) == 6 || (ty.bits >> 12 & 0x1f) == 7) {
            unsigned short size = (unsigned short)(ty.bits & 0xfff);
            unsigned short maxSize = 8;
            Tuple *var;
            if (size != 0 && size <= maxSize && (size & (size - 1)) == 0 && tls_0.field_123f4 == 0)
                var = MakeTmpReg(ty);
            else
                var = MakeUserVar(newnametab(tls_0.func->symtab, 6, size, 1, 0, 4, 0, 0));
            Tuple *sz = MakeIntConst(g_103ea4bc, size);
            Tuple *st = MakeMbUnary(0x525, ty, var, v, sz, InsertListAfter, s->tail);
            v = st->dst;
            if ((ty.bits >> 12 & 0x1f) == 6 || (ty.bits >> 12 & 0x1f) == 7) {
                unsigned short sz2 = (unsigned short)(ty.bits & 0xfff);
                if (sz2 != 0 && sz2 <= 8 && (sz2 & (sz2 - 1)) == 0 && tls_0.field_123f4 == 0)
                    v->sym->def = st;
            }
            s->tail = st;
        } else {
            s->tail = MakeTmpUnary(0x510, ty, v, InsertListAfter, s->tail);
            v = s->tail->dst;
        }
    }
    RdrAppendPostList(s);
    if (((1u << v->kind) & 6) == 0 || v->sym->def == 0) {
        InsertListAfter(s->tail, v, 0);
        s->tail = v;
    } else {
        Tuple *def = v->sym->def;
        if (def->opcode == 0x53d && tls_0.field_dcf4)
            if (FWvmSafe)
                RdrMoveCmpToBranch(def, s);
    }
}
