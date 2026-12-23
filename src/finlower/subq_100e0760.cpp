// @ 0x100e0760 open 55%
// build: /GS /Oy
// finlower.obj: the final lowering pass over a function's tuples - run the
// remaining peephole/lowering steps over every instruction, in a big switch
// on the opcode.  Reconstructed arm by arm from the original's listing; the
// dispatch ranges and some conditions are approximate.

struct tagFUNC;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    tagBLOCK *block;              // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;      // 0x22
    int field_24;                 // 0x24
    int field_28;                 // 0x28
    int field_2c;                 // 0x2c
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    int field_38;                 // 0x38
    int field_3c;                 // 0x3c
    int field_40;                 // 0x40
    int field_44;                 // 0x44

    static void Remove(Tuple *t, int how);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static void ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static void AppendSrc(Tuple *t, Tuple *a);
    static void Init(TupleType *t, int n, int a, TupleType ty);
    unsigned long get_opcode();
    unsigned char get_kind();
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                 // 0x1c
    Tuple *last;                  // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;          // 0x08
    char field_c[0xd8];
    unsigned field_e4;            // 0xe4
};

struct tagSYM {
    char field_0[8];
    unsigned char field_8;        // 0x08
    char field_9[3];
    int field_c;                  // 0x0c
    char field_10[8];
    int field_18;                 // 0x18
    char field_1c[4];
    int field_20;                 // 0x20
    tagSYM *field_24;             // 0x24
    tagSYM *field_28;             // 0x28
    tagSYM *field_2c;             // 0x2c
};
struct RegEntry {
    char field_0[0xc];
    void *field_c;                // 0x0c
};
struct RegInfo {
    char field_0[0x20];
    int field_20;                 // 0x20
};
struct tagBV;
struct tagSBVNEXTPOS {
    int field_0;
    int field_4;
    int field_8;
};

extern unsigned long security_cookie;
extern "C" void __cdecl security_check_cookie(unsigned long);
extern __declspec(thread) int tls_index;
extern __declspec(thread) RegEntry *tls_113ec;
extern __declspec(thread) RegEntry *tls_113f4;
extern int BIT_clear_masks[];
extern int g_100011b4[];
extern TupleType g_103fa654;
extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

void __fastcall MscWrnAvxSseMixing(tagFUNC *);
int __fastcall MdmRegsEqual(tagSYM *, tagSYM *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned long __fastcall MapOpcode(unsigned long);
__int64 __fastcall FixIval(__int64, TupleType);
int __fastcall EquivType(TupleType *, TupleType *);
void __fastcall PpBitOp(Tuple *, unsigned long);
void __fastcall SzoRetypeLeaf(Tuple *, int, TupleType);
void __fastcall ChangeLeafType(Tuple *, TupleType);
tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);
int __fastcall MscIsLoadingZero(Tuple *);
bool __fastcall LoFinalTryCallRetToJmp(Tuple *, tagFUNC *);
void __fastcall LoFinalOptimizeRet(Tuple *);
void __fastcall LoTestToBitTestPeep(Tuple *);
void __fastcall LoFinalCleanupFunclet(tagFUNC *);
void __fastcall TryRemoveArgumentAreaFromStackFrame(tagFUNC *);

void __fastcall LoFinalRunAtEnd(tagFUNC *func)
{
    unsigned char changed = 0;
    unsigned mask = 0xfff;
    unsigned char marks[16] = {0};
    tagFLOWGRAPH *graph;
    Tuple *end;
    Tuple *t;

    MscWrnAvxSseMixing(func);
    graph = func->graph;
    end = graph->last->last;
    t = graph->first->first->next;
    Tuple *next;
    for (; t != end; t = next) {
        next = t->next;
        Tuple *p = t->prev;
        Tuple *d;
        while (p->opcode == 0x3eb)
            p = p->prev;
        if (!(p->flags & 1))
            continue;
        if (p->get_opcode() != 0 && p->get_opcode() < 0x4f5 && p->get_kind() != 0xe)
            changed |= (unsigned char)1;
        for (d = p->dst; d; d = d->next) {
            if (d->kind == 1 && d->field_28 != 0 && ((tagSYM *)d->field_28)->field_8 == 1) {
                RegInfo *info = (RegInfo *)((RegEntry *)((char *)tls_113ec + ((tagSYM *)d->field_28)->field_20 * 100 + 0xc))->field_c;
                int size = info->field_20;
                if (size > 0x10 || size < 1)
                    continue;
                if ((d->type.bits & 0xfff) == 4) {
                    if ((t->type.bits & 0xfff) < 0x10 && t->dst->kind == 1 && t->src->kind == 1 &&
                        MdmRegsEqual((tagSYM *)t->src->field_28, (tagSYM *)t->dst->field_28)) {
                        Tuple::Remove(t, 0);
                    }
                } else {
                    marks[size - 1] = 0;
                }
            } else if (d->kind == 0xa) {
                tagSBVNEXTPOS pos;
                pos.field_0 = 0;
                pos.field_4 = 0;
                pos.field_8 = 0;
                unsigned long bit = SbvNextEx((tagBV *)d->field_24, &pos);
                while (bit != (unsigned long)-1) {
                    RegInfo *info = (RegInfo *)((char *)tls_113f4 + bit * 100 + 0x20);
                    int size = info->field_20 - 1;
                    if (size <= 0xf)
                        marks[size] = 1;
                    bit = SbvNextEx(0, &pos);
                }
                continue;
            }
        }
        if (!(t->flags & 1)) {
            if (t->kind == 0x1a)
                LoTestToBitTestPeep(t);
            else if (t->opcode == 0x597)
                Tuple::Remove(t, 0);
            continue;
        }
        switch (t->opcode) {
        case 0x0a:
            LoFinalOptimizeRet(t);
            break;
        case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
        case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e:
        case 0x2f: case 0x30: case 0x31: {
            Tuple *src = t->src;
            Tuple *dst = t->dst;
            if ((t->type.bits & 0xfff) < 0x10 && dst->kind == 1 && src->kind == 1 &&
                MdmRegsEqual((tagSYM *)src->field_28, (tagSYM *)dst->field_28))
                Tuple::Remove(t, 0);
            break;
        }
        case 0x82:
            changed |= (unsigned char)LoFinalTryCallRetToJmp(t, func);
            break;
        case 0x83:
            if (t->kind < 0xb)
                PpBitOp(t, 0x14);
            break;
        case 0x13b:
            t->opcode = MapOpcode(0x13b);
            t->type.bits = g_103fa654.bits;
            SzoRetypeLeaf(t->dst, 0, g_103fa654);
            break;
        case 0x155:
        case 0x15a:
            t->opcode = MapOpcode(0x13d);
            break;
        case 0x15c:
            PpBitOp(t, 0x15);
            break;
        case 0x2a4:
            PpBitOp(t, 0x14);
            break;
        case 0x2b5: {
            PpBitOp(t, 0x13);
            if (t->opcode != 0x2b5)
                break;
            Tuple *dst = t->dst;
            Tuple *src = t->src;
            if ((dst->type.bits & 0xfff) == 8 && src->kind == 1 && src->next->kind == 1 &&
                MdmRegsEqual((tagSYM *)src->field_28, (tagSYM *)src->next->field_28)) {
                t->type.bits = g_103fa654.bits;
                SzoRetypeLeaf(dst, 0, g_103fa654);
                SzoRetypeLeaf(src, 0, g_103fa654);
                SzoRetypeLeaf(src->next, 0, g_103fa654);
            }
            break;
        }
        case 0x33e:
            PpBitOp(t, 0x15);
            break;
        case 0x342:
            Tuple::Remove(t, 0);
            break;
        case 0x577:
            Tuple::Remove(t, 0);
            break;
        case 0x597:
            Tuple::Remove(t, 0);
            break;
        default:
            break;
        }
        // The arms the dispatch reaches only through a range check; the
        // exact opcodes are not all known, so they hang on their neighbours.
        if (t->opcode == 0x2b5 || t->opcode == 0x577) {
            TupleType *ty;
            if (t->opcode == 0x2b5) {
                ty = &t->src->type;
                if (!EquivType(ty, &g_103e7370) && !EquivType(ty, &g_103e736c) &&
                    !EquivType(ty, &g_103e7368)) {
                    unsigned base = ty->BaseType();
                    if (base == 0xc) {
                        t->opcode = MapOpcode(0x159);
                    } else if (base == 0xd) {
                        t->opcode = MapOpcode(0x154);
                    } else if (base != 0xe || (ty->bits & 0xfff) > 0x10) {
                        continue;
                    }
                }
                ty = &t->dst->type;
                if (!EquivType(ty, &g_103e7370) && !EquivType(ty, &g_103e736c) &&
                    !EquivType(ty, &g_103e7368)) {
                    unsigned base = ty->BaseType();
                    if (base == 0xc) {
                        t->opcode = MapOpcode(0x159);
                    } else if (base == 0xd) {
                        t->opcode = MapOpcode(0x154);
                    } else if (base != 0xe || (ty->bits & 0xfff) > 0x10) {
                        continue;
                    }
                }
            } else {
                TupleType ty = g_103fa654;
                Tuple *dst = t->dst;
                if ((t->type.bits & 0xfff) == 8) {
                    __int64 old = *(const __int64 *)&t->field_28;
                    __int64 v = FixIval(old, ty);
                    if (v == old) {
                        unsigned bits = (t->type.bits & 0x1f000) | 4;
                        t->type.bits = bits;
                        dst->field_28 = (int)RegGetSubReg((tagSYM *)dst->field_28, 0x20, 0);
                        ChangeLeafType(dst, ty);
                        ChangeLeafType((Tuple *)t->field_24, ty);
                    }
                }
            }
        }
        if (t->opcode == 0x342) {
            TupleType ty = g_103fa654;
            Tuple *src = t->src;
            int base = (t->type.bits >> 0xc) & 0x1f;
            __declspec(align(8)) TupleType tmp;
            Tuple::Init(&tmp, base, 4, ty);
            t->type.bits = ty.bits;
            Tuple *dst = t->dst;
            dst->field_28 = (int)RegGetSubReg((tagSYM *)dst->field_28, 0x20, 0);
            ChangeLeafType(dst, ty);
            src->field_28 = (int)RegGetSubReg((tagSYM *)src->field_28, 0x20, 0);
            ChangeLeafType(src, ty);
        }
        if (t->opcode == 0x577) {
            if (MscIsLoadingZero(t->src)) {
                t->opcode = MapOpcode(0x1b);
                t->dst->field_28 = (int)RegGetSubReg((tagSYM *)t->dst->field_28, 0x20, 0);
            }
        }
        if (t->opcode == 0x597) {
            t->opcode = MapOpcode(0x71);
        }
        if (t->opcode == 0x597) {
            t->opcode = MapOpcode(0x71);
            t->dst->field_28 = (int)RegGetSubReg((tagSYM *)t->dst->field_28, 0x20, 0);
            t->type.bits = g_103fa654.bits;
            SzoRetypeLeaf(t->dst, 0, g_103fa654);
        }
        if (t->opcode == 0x342) {
            t->opcode = MapOpcode(0x2b7);
            Tuple::ReplaceSrc(t, t->src, t->dst);
            Tuple::AppendSrc(t, t->dst);
        }
        if (t->opcode == 0x13b) {
            if ((t->type.bits & 0xfff) == 8) {
                tagSYM *reg = (tagSYM *)p->field_28;
                int idx = reg->field_20 * 100;
                RegInfo *info = (RegInfo *)((char *)tls_113f4 + idx + 0x20);
                if (marks[info->field_20] != 0) {
                    if (t->opcode == 0x13b) {
                        TupleType ty;
                        unsigned base = (t->type.bits >> 0xc) & 0x1f;
                        ty.bits = 0;
                        Tuple::Init(&ty, base, 4, g_103fa654);
                    }
                }
            }
        }
    }
    if (changed && (func->field_e4 & 0x80000)) {
        LoFinalCleanupFunclet(func);
        TryRemoveArgumentAreaFromStackFrame(func);
    }
}
