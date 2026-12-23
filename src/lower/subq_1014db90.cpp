// Lowers a division: rewrites the instruction into machine-op sequences and registers.

class Tuple;

class Tuple {
public:
    Tuple *prev;              // 0x00
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    unsigned char iflags;     // 0x0d
    char field_0e[2];
    unsigned field_10;        // 0x10 type/opcode bits
    char field_14[8];
    unsigned char field_1c;   // 0x1c
    char field_1d[3];
    unsigned short field_20;  // 0x20
    char field_22[4];
    unsigned char field_26;   // 0x26
    char field_27[1];
    __int64 field_28;         // 0x28
    Tuple *src;               // 0x30
    Tuple *field_34;          // 0x34
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) char tls_0[];
extern int Flzero;
extern void *g_103fa7ac, *g_103fa7b0, *g_103fa7bc, *g_103fa7d0;

int __fastcall MapOpcode(int op);
void __fastcall Remove(Tuple *t);
Tuple *__fastcall LoDivOrRemByPow2(Tuple *t);
__int64 __cdecl our_abs64(__int64 v);
void __fastcall FMcompare(int *a, int *b, int c);
int __fastcall LinVirtualToPhysicalLine(int line);
int __fastcall SbvTestBit(void *set, int bit);
void __fastcall SbvSetBit(void *set, int bit);
int __fastcall warning(int, int);
Tuple *__fastcall SymMakeTmpVar(unsigned ty);
Tuple *__fastcall SymMakeEquiv(Tuple *sym, int a, Tuple *b, int c);
Tuple *__fastcall MakeReg(int op, Tuple *sym, int *ty);
Tuple *__fastcall LoMakeTmpVarReg(unsigned ty);
Tuple *__fastcall RegGetSubReg(void *regs, int reg, int flag);
Tuple *__fastcall MakeInstrNoSrc(int op, int *ty, Tuple *t, void *ins);
Tuple *__fastcall MakeUnary(int op, Tuple *src, int *ty, Tuple *t, void *ins);
void __fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
void __fastcall AppendDst(Tuple *t, Tuple *dst);
Tuple *__fastcall Copy(Tuple *t, int flag);
Tuple *__fastcall InsertBefore(Tuple *t);

// @ 0x1014db90 open 41% layout: skeleton of the division lowering (i64 abs/pow2 path, MapOpcode, the tmp-var/reg/make-unary sequences); the exact case split and the profile-moved block order differ 41%
int __fastcall LoDivBody(Tuple *t, Tuple **out)
{
    unsigned ty = t->field_10;
    unsigned tkind = (ty >> 12) & 0x1f;
    Tuple *arg = t->src->next;
    Tuple *op = arg;

    if (((1 << tkind) & 0x1e) != 0) {
        if (op->kind == 7) {
            if (op->field_28 != 0) {
                if (*(int *)(tls_0 + 0xdd08) != 0) {
                    __int64 v = op->field_28;
                    if (v != 0 && v != -1 && our_abs64(v) > 0) {
                        __int64 a = our_abs64(v);
                        __int64 b = our_abs64(v);
                        if (((a - 1) & b) == 0) {
                            Tuple *r = LoDivOrRemByPow2(t);
                            if (r != 0) {
                                Remove(t);
                                *out = r;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        t->opcode = MapOpcode(0x79 + ((ty & 0xfff) == 4 ? 1 : 0));
        *out = t;
        return 0;
    }
    if (op->kind == 8) {
        FMcompare((int *)&Flzero, (int *)((char *)op + 0x24), 0);
        t->opcode = MapOpcode(0xf3);
        if ((ty & 0xfff) > 1) {
            Tuple *v = LoMakeTmpVarReg(ty);
            v->field_28 = (int)RegGetSubReg((char *)tls_0 + 0x113f4 + 0x64, (ty & 0xfff) * 8, 0);
            Tuple *w = LoMakeTmpVarReg(ty);
            w->field_28 = (int)RegGetSubReg((char *)tls_0 + 0x113f4 + 0x12c, (ty & 0xfff) * 8, 0);
            Tuple *u = MakeUnary(((ty & 0xfff) == 2) ? 0x70 : 0x116, v, (int *)&g_103fa7bc, t, InsertBefore);
            AppendDst(t, w);
            ReplaceSrc(t, t->field_34, u);
            {
                Tuple *c = Copy(w, 0);
                c->next = t;
                t->field_34->next = c;
                c->field_1c |= 0x40;
            }
        }
        return 0;
    }
    t->opcode = MapOpcode(0x76);
    if (tkind == 1) {
        Tuple *v = SymMakeTmpVar(ty);
        Tuple *r = MakeReg(0x4fb, v, (int *)&g_103fa7bc);
        r->field_28 = (int)RegGetSubReg((char *)tls_0 + 0x113f4 + 0x12c, (ty & 0xfff) * 8, 0);
        Tuple *ins = MakeInstrNoSrc(0x110, (int *)&g_103fa7bc, t, InsertBefore);
        Tuple *eq = SymMakeEquiv(v, 0, arg, 1);
        Tuple *r2 = MakeReg(0x4fb, eq, (int *)&g_103fa7bc);
        r2->next = t->field_34;
        t->field_34->next = r2;
        r2->field_1c |= 0x40;
        Tuple *tmp = LoMakeTmpVarReg(ty);
        tmp->field_28 = (int)RegGetSubReg((char *)tls_0 + 0x113f4 + 0x64, (ty & 0xfff) * 8, 0);
        Tuple *u = MakeUnary(0x13b, tmp, (int *)&g_103fa7bc, t, InsertBefore);
        ReplaceSrc(t, t->field_34, u);
        (void)ins;
    }
    return 0;
}
