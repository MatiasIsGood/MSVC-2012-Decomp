// Lowering: makes the operands of a simple machine instruction legal.
struct TupleType {
    unsigned bits;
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
    char pad_1c[0x14];
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
};

struct tagSYM;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

// The thread's machine-description tables: 11 bytes per opcode. 0x09/0x0a-0x0c/0x11/0x12 are the
// destination flag, the per-source register requirements and the source/destination counts.
extern signed char g_10006909[];
extern signed char g_1000690a[], g_1000690b[], g_1000690c[];
extern signed char g_10006911[], g_10006912[];

tagSYM *__fastcall SymMakeTmpVar(TupleType type, int);
Tuple *__fastcall MakeReg(unsigned opcode, TupleType type, tagSYM *sym);
void __fastcall LoMdAddCopy(Tuple *t, Tuple *src, Tuple *where);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *dst, Tuple *with);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src, Tuple *with);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall MakeUnary(unsigned opcode, TupleType type, Tuple *src, Tuple *dst, InsertFn fn, Tuple *where);
Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *src, Tuple *with);
void __fastcall Free(Tuple *t);

// @ 0x101468c0 open 53%
void __fastcall LoMdLegalizeSimpleInstr(Tuple *t)
{
    int idx = t->opcode * 11;
    if (g_10006911[idx] == 0)
        return;
    if (g_10006909[idx] != 0) {
        Tuple *dst = t->dst;
        int ndst = g_10006912[idx];
        if (ndst >= 1) {
            Tuple *s = t->src;
            int kind = s->kind;
            int req = g_1000690a[idx + (kind != 7) * 3];
            if (kind != 1) {
                if (req == 0 || (req == 1 && t->dst->kind != 1)) {
                    Tuple *reg = MakeReg(0x4fb, s->type, SymMakeTmpVar(s->type, 0));
                    LoMdAddCopy(dst, reg, t);
                    ReplaceDst(t, dst, reg);
                    return;
                }
                if (req == 4 && ((1 << kind) & 0x18)) {
                    if (ndst < 2)
                        return;
                } else if (req != 1) {
                    return;
                }
            } else if (req == 4 && ((1 << kind) & 0x18)) {
                if (ndst < 2)
                    return;
            }
            {
                Tuple *s1 = s->next;
                int kind1 = s1->kind;
                int req1 = g_1000690b[idx + (kind1 != 7) * 3];
                if (kind1 != 1) {
                    if (req1 == 0 || (req1 == 2 && t->src->kind != 1)) {
                        Tuple *reg = MakeReg(0x4fb, s1->type, SymMakeTmpVar(s1->type, 0));
                        LoMdAddCopy(dst, reg, t);
                        ReplaceDst(t, dst, reg);
                        return;
                    }
                    if (req1 == 2) {
                        if (ndst < 3)
                            return;
                    } else {
                        return;
                    }
                } else if (req1 == 2) {
                    if (ndst < 3)
                        return;
                }
                {
                    Tuple *s2 = s1->next;
                    int kind2 = s2->kind;
                    int req2 = g_1000690c[idx + (kind2 != 7) * 3];
                    if (kind2 != 1) {
                        if (req2 == 0 || req2 == 6) {
                            if (t->src->next->kind != 1) {
                                Tuple *reg = MakeReg(0x4fb, s2->type, SymMakeTmpVar(s2->type, 0));
                                LoMdAddCopy(s2, reg, t);
                                ReplaceSrc(t, s2, reg);
                            }
                        }
                        return;
                    }
                }
            }
        }
    } else {
        Tuple *s = t->src;
        if (s->kind == 1)
            return;
        Tuple *reg = MakeReg(0x4fb, s->type, SymMakeTmpVar(s->type, 0));
        LoMdAddCopy(s, reg, t);
        ReplaceSrc(t, s, reg);
    }
}
