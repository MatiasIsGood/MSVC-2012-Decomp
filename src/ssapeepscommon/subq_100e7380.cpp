// SSA peephole: folds a mov/add of an SSA operand into one LEA tuple.

struct tagSYM;
struct SsaDefUses { unsigned count; unsigned capacity; void *list; };

struct RegSym {
    char pad_0[8];
    unsigned char kind;                 // 0x08
    char pad_9[3];
    RegSym *field_c;                    // 0x0c
    char pad_10[0x10];
    unsigned number;                    // 0x20
    char pad_24[4];
    int field_28;                       // 0x28
};

class TupleType {
public:
    unsigned value;                     // 0x00
    TupleType() : value(0) {}
    TupleType(const TupleType &o) : value(o.value) {}
    void Init(int base, int size, int align);
};

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    unsigned opcode;                    // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition;            // 0x0f
    TupleType type;                     // 0x10
    unsigned field_14;                  // 0x14
    union { Tuple *prev; Tuple *def; };  // 0x18
    void *block;                        // 0x1c
    unsigned field_20;                  // 0x20
    char field_24[4];                   // 0x24
    union { int field_28; RegSym *reg; };// 0x28
    int field_2c;                       // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};

struct ThreadState {
    char pad0[0x1073c];
    int mode;                           // 0x1073c
    char pad1[0x113f4 - 0x10740];
    char *symTable;                     // 0x113f4
    char pad2[0x114cc - 0x113f8];
    SsaDefUses *defUses;                // 0x114cc
    char pad3[0x115ac - 0x114d0];
    int field_115ac;                    // 0x115ac
};
extern __declspec(thread) ThreadState tls_state;

extern const unsigned long RegAttrib[];

Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
void __fastcall RemoveSrc(Tuple *, Tuple *);
void __fastcall RemoveDst(Tuple *, Tuple *);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
unsigned __fastcall MapOpcode(unsigned);
RegSym *__fastcall RegGetSubReg(RegSym *, unsigned, unsigned);
Tuple *__fastcall MakeEa(unsigned, tagSYM *, TupleType, long, Tuple *, Tuple *);
void __fastcall set_ssa_DefNo(Tuple *, unsigned);

int __fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall MoveAfter(Tuple *, Tuple *);

// @ 0x100e7380 open 79% regalloc: full body reconstructed from the listing, but c2 keeps the thread block and the constant 1 in registers where the original spills and reloads them, and the shared tails pick different operand shapes
int __fastcall PpSsaMovAddToLea(Tuple *t, Tuple **out)
{
    // The original reloads the thread block from the stack after every call,
    // so it is held through a volatile pointer here.
    ThreadState *volatile st = &tls_state;
    unsigned mask = 0xfff;
    unsigned char one = 1;
    Tuple *interf;

    if (st->mode == 1)
        return 0;

    if (t->opcode == 0x29e) {
        if (t->src->next->kind != 7)
            return 0;
    }

    interf = FindDstRegInterf(t, (tagSYM *)(st->symTable + 0x89e4));
    if (st->defUses[interf->field_14 >> 2].count != 0)
        return 0;

    if (t->dst->kind != 1 || !t->dst->reg || t->dst->reg->kind != 1)
        return 0;
    if (t->src->kind != 1 || !t->src->reg || t->src->reg->kind != 1)
        return 0;
    if (t->dst->reg->field_c != t->src->reg->field_c)
        return 0;
    if (t->src->next && t->src->next->kind != 7) {
        Tuple *n = t->src->next;
        if (n->kind != 1 || !n->reg || n->reg->kind != 1)
            return 0;
    }

    unsigned kind = t->src->kind;
    if (((1u << kind) & 6) == 0) {
        if (((1u << kind) & 0x60) == 0)
            return 0;
    }
    if (kind == 1 && t->src->reg && t->src->reg->kind == 1 &&
        (RegAttrib[t->src->reg->number] & 4))
        return 0;

    Tuple *def = t->src->prev;
    if (!def)
        return 0;
    Tuple *prev = (def && (def->field_14 & 3) == 2) ? def->prev : 0;
    if (!prev)
        return 0;
    if (prev->opcode != 0x13b)
        return 0;

    if (prev->dst->next)
        return 0;
    Tuple *q = prev->src;
    if (q->kind != 1 || !q->reg || q->reg->kind != 1)
        return 0;
    if (q->reg->field_28 - q->reg->field_c->field_28 != 0)
        return 0;
    if (prev->field_2c != t->field_2c)
        return 0;
    if (st->defUses[prev->dst->field_14 >> 2].count > 1)
        return 0;
    if (st->field_115ac != 0 && t->src->next && t->src->next->kind == 1) {
        RegSym *nr = t->src->next->reg;
        if (nr && nr->kind == 1) {
            unsigned n1 = q->reg->number;
            unsigned n2 = nr->number;
            if (n1 != n2 && (n1 == 0x1e || n1 == 6 || n1 == 0x16 || n1 == 0xe)) {
                if (n2 == 0x16 || n2 == 0x1e || n2 == 6 || n2 == 0xe)
                    return 0;
            }
        }
    }

    Tuple *savedNext = t->next;
    long delta = 0;
    int hi = 0;
    if (prev != t->prev) {
        if (PpSsaDefInRange(prev->next, t->prev, prev->src)) {
            Tuple *n = t->src->next;
            if (n) {
                if (n->kind != 1 || !n->reg || n->reg->kind != 1)
                    return 0;
                if (PpSsaDefInRange(prev->next, t->prev, n))
                    return 0;
            }
            MoveAfter(prev, t);
        }
    } else {
    switch (t->opcode) {
    case 3: {
        Tuple *leaf = t->src->next;
        if (leaf->kind == 7) {
            delta = leaf->field_28;
            hi = leaf->field_2c;
        } else {
            delta = 0;
            hi = 0;
        }
        break;
    }
    case 0x29e: {
        Tuple *leaf = t->src->next;
        __int64 v = -((__int64)(unsigned)leaf->field_28 |
                      ((__int64)(unsigned)leaf->field_2c << 32));
        delta = (long)v;
        hi = (int)(v >> 32);
        break;
    }
    case 0x75:
        delta = -1;
        hi = -1;
        break;
    case 0xf7:
        delta = 1;
        hi = 0;
        break;
    default:
        return 0;
    }

    if (hi < -1)
        return 0;
    if (hi > -1) {
        if (hi > 0)
            return 0;
        if ((unsigned)delta > 0x7fffffffu)
            return 0;
    } else if ((unsigned)delta < 0x80000000u) {
        return 0;
    }
    }

    SsaRemoveAllUses(t);
    unsigned type = t->type.value;
    unsigned bits = type;
    if ((type & mask) < 4) {
        TupleType tt;
        tt.Init((type >> 12) & 0x1f, 4, 4);
        bits = tt.value;
    }

    if ((prev->src->type.value & mask) != (bits & mask)) {
        prev->src->type.value = bits;
        Tuple *s = prev->src;
        s->reg = RegGetSubReg(
            (RegSym *)(st->symTable + s->reg->field_c->number * 0x64),
            (bits & mask) << 3, 0);
    }

    Tuple *ea = (Tuple *)delta;
    if (t->src->next) {
        if (t->src->next->kind == 7) {
            TupleType eaType;
            eaType.value = bits;
            ea = MakeEa(0x4fe, 0, eaType, delta, prev->src, 0);
            delta = (long)ea;
            ea->src->field_14 &= 0xfffffffc;
            set_ssa_DefNo(ea->src, 0);
            ea->src->prev = prev->src->prev;
        } else {
            if ((t->src->next->type.value & mask) != (bits & mask)) {
                t->src->next->type.value = bits;
                Tuple *n = t->src->next;
                n->reg = RegGetSubReg(
                    (RegSym *)(st->symTable + n->reg->field_c->number * 0x64),
                    (bits & mask) << 3, 0);
            }
            TupleType eaType;
            eaType.value = bits;
            ea = MakeEa(0x4ff, 0, eaType, delta, t->src->next, prev->src);
            delta = (long)ea;
            ea->src->field_14 &= 0xfffffffc;
            set_ssa_DefNo(ea->src, 0);
            ea->src->prev = t->src->next->prev;
            ea->dst->field_14 &= 0xfffffffc;
            set_ssa_DefNo(ea->dst, 0);
            ea->dst->prev = prev->src->prev;
        }
        RemoveSrc(t, t->src->next);
    }
    ReplaceSrc(t, t->src, ea);

    if ((t->dst->type.value & mask) != (bits & mask)) {
        t->dst->type.value = bits;
        Tuple *d = t->dst;
        d->reg = RegGetSubReg(
            (RegSym *)(st->symTable + d->reg->field_c->number * 0x64),
            (bits & mask) << 3, 0);
    }

    t->type.value = bits;
    RemoveDst(t, interf);
    t->opcode = MapOpcode(0x114);
    SsaAddAllUses(t);
    PpSsaTupRemove(prev);
    *out = savedNext->prev;
    return 1;
}






