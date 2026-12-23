// @ 0x101410b0 open 68% other: switch decision tree is profile-ordered in the original; size-narrowing blocks not reconstructed
// Whether `t` leaves a known constant in a register; if so, the constant leaf and the register (mdmisc.obj).

class Tuple;

struct tagSYM {
    unsigned char field_0[0xc];
    tagSYM *field_c;                // 0x0c
    unsigned char field_10[0x18];
    long field_28;                  // 0x28
    Tuple *field_2c;                // 0x2c
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    unsigned char field_14[4];      // 0x14
    Tuple *prev;                    // 0x18
    unsigned char field_1c[8];      // 0x1c
    union { int field_24; tagSYM *sym; };
    union {
        tagSYM *reg;
        struct { int ival_lo; int ival_hi; };
        __int64 ival;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

extern __declspec(thread) Tuple *tls_11968;

// The size in bytes, read as 16 bits as the original does.
#define SIZE_OF(t) (*(unsigned short *)&(t)->type & 0xfff)

enum { KIND_REG = 1, KIND_DATAADDR = 3, KIND_ICONST = 7 };

static __forceinline Tuple *LoadedImmedCommon(Tuple *t, tagSYM **reg)
{
    Tuple *src = t->src;
    Tuple *next = t->next;
    if (src->kind == KIND_REG && next->opcode == 0xff && (next->condition & 0x1f) == 2) {
        *reg = src->reg;
        return tls_11968;
    }
    return 0;
}

// The register that holds the loaded value, narrowed to the instruction's width.
static __forceinline void SetLoadedReg(tagSYM **reg, tagSYM *r, unsigned size)
{
    if (size == 4)
        r = r->field_c;
    *reg = r;
}

Tuple *__fastcall MdmGetLoadedImmed(Tuple *t, tagSYM **reg)
{
    Tuple *src;
    Tuple *dst;
    Tuple *k;
    unsigned size;

    switch (t->opcode) {
    case 0x13b:
        dst = t->dst;
        if (dst->kind != KIND_REG)
            return 0;
        src = t->src;
        if (src->kind == KIND_ICONST) {
            SetLoadedReg(reg, dst->reg, SIZE_OF(t));
            return src;
        }
        if (src->kind != KIND_DATAADDR)
            return 0;
        SetLoadedReg(reg, dst->reg, SIZE_OF(t));
        return src;
    case 0x32:
        src = t->src;
        if (src->kind != KIND_REG)
            return 0;
        k = src->next;
        if (k->kind != KIND_ICONST)
            return 0;
        if (t->next->opcode != 0xff || (t->next->condition & 0x1f) != 2)
            return 0;
        *reg = src->reg;
        return tls_11968;
    case 3: case 0xa: case 0x75: case 0xf7: case 0x29e:
        break;
    case 0x16d:
        dst = t->dst;
        if (dst->kind != KIND_REG)
            break;
        if (t->src->next->kind != KIND_ICONST)
            break;
        if (t->src->next->ival_lo == -1 && t->src->next->ival_hi == -1) {
            size = SIZE_OF(t);
            *reg = dst->reg;
            if (size != 4)
                break;
            if (t->src->next->ival_hi != 0 || (unsigned)t->src->next->ival_lo > 0x7fffffff)
                break;
            *reg = (*reg)->field_c;
            break;
        }
        if (t->src->next->ival_lo == 0xffff && t->src->next->ival_hi == 0) {
            *reg = dst->reg;
            break;
        }
        break;
    case 0x2a4:
        src = t->src;
        if (src->kind != KIND_REG)
            return 0;
        k = src->next;
        if (k->kind != KIND_REG)
            return 0;
        if (src->reg != k->reg) {
            if (t->src->next->sym->field_2c->kind != KIND_ICONST)
                return 0;
            if ((t->src->next->sym->field_2c->ival_lo | t->src->next->sym->field_2c->ival_hi) != 0)
                return 0;
        }
        if (t->next->opcode != 0xff || (t->next->condition & 0x1f) != 2)
            return 0;
        *reg = src->reg;
        return tls_11968;
    case 0x2b5:
        src = t->src;
        if (src->kind != KIND_REG)
            break;
        k = src->next;
        if (k->kind != KIND_REG)
            break;
        if (src->reg != k->reg)
            break;
        dst = t->dst;
        SetLoadedReg(reg, dst->reg, SIZE_OF(t));
        return tls_11968;
    default:
        return 0;
    }
    return LoadedImmedCommon(t, reg);
}
