// PpSsaMovIndir (ssapeepscommon.obj): SSA peephole that folds an indirect mov
// into all of its uses when every use accepts the memory operand in place of
// the register. Reconstructed from the 17.00.61030 listing.

class Tuple;
struct SsaRegister;

// One element of a value's def-use list: a pointer to the definition slot and
// the tuple that uses it.
struct SsaUse { Tuple **def; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

class Tuple {
public:
    Tuple *field_0;                  // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    unsigned char flags;             // 0x0d
    unsigned char field_e;           // 0x0e
    unsigned char field_f;           // 0x0f
    unsigned short type;             // 0x10
    unsigned short field_12;         // 0x12
    unsigned field_14;               // 0x14
    Tuple *prev;                     // 0x18
    unsigned block;                  // 0x1c
    unsigned field_20;               // 0x20
    void *field_24;                  // 0x24
    SsaRegister *reg;                // 0x28
    int field_2c;                    // 0x2c
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
    int field_38;                    // 0x38
    Tuple *field_3c;                 // 0x3c
};

struct SsaRegister {
    char field_0[8];
    unsigned char kind;              // 0x08
    char field_9[0x17];
    unsigned number;                 // 0x20
};

struct FlagByte { char pad[0x398]; unsigned char flags; };

extern __declspec(thread) FlagByte *tls_850;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) SsaDefUses *tls_114cc;

extern const unsigned long RegAttrib[];
extern const long long Opcode_dope[];
extern const long long g_10009fdc[];
extern const unsigned char Opcode_oprnum[];

int __fastcall PpDstUse(Tuple *, Tuple *);
int __fastcall PpSsaCanSwapSrcs(Tuple *, Tuple **);
int __fastcall MscOpcodeFaultsIfNot16ByteAligned(unsigned);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
int __fastcall PpSsaCanSwapFMA3Srcs(Tuple *, Tuple **);
int __fastcall log2(int);

// Operand-kind masks.  Keeping the mask in a local and returning it by value
// makes c2 emit `shl / and` instead of folding the test into `test al, mask`.
static __forceinline int KindMask6(unsigned char k)
{
    int mask = (1 << k) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int KindMask60(unsigned char k)
{
    int mask = (1 << k) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int KindMask180(unsigned char k)
{
    int mask = (1 << k) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

// An operand that is an integer register with an SSA definition.
static __forceinline bool OperandOk(Tuple *op)
{
    unsigned char k = op->kind;
    if (!KindMask6(k)) {
        if (!KindMask60(k))
            return false;
    }
    if (k == 1 && op->reg && op->reg->kind == 1 && (RegAttrib[op->reg->number] & 4))
        return false;
    if (!op->prev)
        return false;
    return true;
}

// @ 0x10078170 open 82%
int __fastcall PpSsaMovIndir(Tuple *t, unsigned phase, Tuple **out)
{
    unsigned count = 1;              // [ebp-0x24]
    unsigned need = 1;               // [ebp-0x14]
    int limit = 2;
    (void)phase;

    if (tls_850->flags & 0x40)
        limit = 4;
    if (tls_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 6 && src->kind != 2)
        return 0;

    unsigned char k = dst->kind;
    if (((1u << k) & 6) == 0) {
        if (((1u << k) & 0x60) == 0)
            return 0;
    }
    if (k == 1 && dst->reg && dst->reg->kind == 1 && (RegAttrib[dst->reg->number] & 4))
        return 0;
    if (!dst->prev)
        return 0;
    if (src->block & 0x100)
        return 0;

    int disp = 0;
    unsigned char srcKind = src->kind;
    if (srcKind == 6) {
        if (src->opcode == 0x504)
            return 0;
        if (src->src && src->src->kind == 7)
            return 0;
        disp = src->field_38;
        if ((unsigned char)(unsigned)src->field_3c >= 1)
            count = (unsigned char)(unsigned)src->field_3c;
    } else {
        count = *((unsigned char *)src->field_24 + 0x30);
    }

    if (PpDstUse(t, src))
        return 0;

    unsigned defNo = dst->field_14 >> 2;
    if (srcKind == 6 && (disp > 0x7f || src->field_2c != 0 || disp < -0x80))
        limit = 1;
    if (tls_114cc[defNo].count > (unsigned)limit)
        return 0;

    for (unsigned i = 0; i < tls_114cc[defNo].count; ) {
        SsaUse *u = &tls_114cc[defNo].list[i];
        Tuple *def = *u->def;
        Tuple *use = u->use;
        unsigned op = use->opcode;

        if (def->block & 0x80)
            return 0;
        if (op == 0x248 || op == 0x316) {
            // The type of the memory operand decides how the source register
            // attributes of the use's operands are checked.
            unsigned short cx = (unsigned short)(src->type & 0xfff);
            if (cx == 4) {
                Tuple *p = use->src->next->next;
                if (((unsigned char)p->reg) & 0xc0)
                    return 0;
            } else if (cx == 8) {
                Tuple *p = use->src->next->next;
                if (((unsigned char)p->reg) & 0x80)
                    return 0;
            } else if (((1u << src->kind) & 0x60) != 0) {
                Tuple *q = use->src->next;
                if (q->kind != 1)
                    return 0;
            }
        }
        if (((unsigned short)(def->type ^ src->type) & 0xfff) != 0)
            return 0;
        if (use->field_2c != t->field_2c)
            return 0;

        Tuple *a = use->src;
        Tuple *b = 0;
        if (a && a->next && a->kind == 1 && a->reg && a->reg->kind == 1) {
            b = a->next;
            if (b->kind == 1 && b->reg && b->reg->kind == 1) {
                if (((1u << a->kind) & 6) == 0 && ((1u << a->kind) & 0x60) == 0)
                    return 0;
                if (a->kind == 1 && (RegAttrib[a->reg->number] & 4))
                    return 0;
                if (!a->prev)
                    return 0;
                if (((1u << b->kind) & 6) == 0 && ((1u << b->kind) & 0x60) == 0)
                    return 0;
                if (b->kind == 1 && (RegAttrib[b->reg->number] & 4))
                    return 0;
                if (!b->prev)
                    return 0;
            }
        }
        if ((def == a || def == b) && a->prev == b->prev)
            return 0;

        switch (op) {
        case 0x2: case 0x3: case 0xa: case 0x16d: case 0x21b: case 0x29e:
        case 0x2b5: case 0xf5:
            // fold into the use when its destination is a plain register
            if (use->dst->kind != 1) return 0;
            if (!use->dst->reg) return 0;
            if (use->dst->reg->kind != 1) return 0;
            if (def != use->src->next) return 0;
            break;

        case 0x12:
            if (def != use->src) return 0;
            if (use->src->next->kind != 7) return 0;
            break;

        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
        case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d:
        case 0x2e: case 0x2f: case 0x30: case 0x31:
        case 0x76: case 0xf3: case 0xf4: case 0xf6: case 0x163:
        case 0x448: case 0x449: case 0x44a: case 0x44b: case 0x458: case 0x459:
            if (def != use->src) return 0;
            break;

        case 0x32: {
            Tuple *q = use->src->next;
            if (def == use->src) {
                if (q->kind == 1) {
                    if (q->reg && q->reg->kind == 1)
                        break;
                } else if (!KindMask180(q->kind)) {
                    return 0;
                }
            } else {
                if (def != q) break;
                if (q->kind != 1) return 0;
                if (!q->reg || q->reg->kind != 1) return 0;
            }
            if (def == q) break;
            if (q->kind != 1) return 0;
            if (!q->reg || q->reg->kind != 1) return 0;
            break;
        }

        case 0x2a4: {
            Tuple *q = use->src->next;
            if (def == use->src || def == q) {
                if (q->kind == 1) {
                    if (!q->reg || q->reg->kind != 1) return 0;
                } else if (!KindMask180(q->kind)) {
                    return 0;
                }
            }
            if (def != q) break;
            if (q->kind != 1) return 0;
            if (!q->reg || q->reg->kind != 1) return 0;
            break;
        }

        case 0x1e2: case 0x1e4: case 0x1e5: case 0x1e6: case 0x1e7: case 0x1e8:
        case 0x1ea: case 0x1eb: case 0x22e:
        case 0x3b1: case 0x3b3: case 0x3b4: case 0x3b5: case 0x3b6: case 0x3b7:
        case 0x3b9: case 0x3ba:
        case 0x432: case 0x433: case 0x434: case 0x435: case 0x436: case 0x437:
        case 0x438: case 0x439:
        case 0x43c: case 0x43d: case 0x43e: case 0x43f: case 0x440: case 0x441:
        case 0x442: case 0x443: case 0x444: case 0x445: case 0x446: case 0x447:
        case 0x45a: case 0x45b: case 0x45c: case 0x45d: case 0x45e: case 0x45f:
        case 0x460: case 0x461: case 0x462: case 0x463: case 0x464: case 0x465:
        case 0x466: case 0x467:
            if (def != use->src->next) return 0;
            break;

        case 0x12f: case 0x130: case 0x13a: case 0x13e: case 0x140: case 0x141:
        case 0x144: case 0x145: case 0x146: case 0x147: case 0x148: case 0x149:
        case 0x14a: case 0x14b: case 0x14c: case 0x14d: case 0x14e: case 0x14f:
        case 0x150: case 0x151: case 0x152:
        case 0x15a: case 0xaf:
        case 0x10d: case 0x155: case 0x168: case 0x1b2: case 0x1ce:
        case 0x1e3: case 0x1e9: case 0x247: case 0x249:
        case 0x250: case 0x251: case 0x252:
        case 0x2d8: case 0x2d9: case 0x2da:
        case 0x30f: case 0x310: case 0x317: case 0x319: case 0x31a: case 0x31b:
        case 0x31c: case 0x31d: case 0x328: case 0x32c: case 0x32d: case 0x32f:
        case 0x331: case 0x332: case 0x333: case 0x334: case 0x335: case 0x336:
        case 0x337: case 0x338: case 0x339: case 0x33a: case 0x33b: case 0x33c:
        case 0x33f: case 0x343: case 0x375: case 0x376: case 0x377: case 0x378:
        case 0x379: case 0x393: case 0x3b2: case 0x3b8: case 0x475: case 0x4c2:
        case 0x4cf: case 0x4d0: case 0x4d1: case 0x4d2:
            return 0;

        case 0x13b: case 0x143: case 0x154:
        case 0x301: case 0x30e: case 0x342: case 0x344: case 0x345:
        case 0x159: case 0x15e: case 0x15f:
            if (use->dst->kind != 1) return 0;
            if (!use->dst->reg) return 0;
            if (use->dst->reg->kind != 1) return 0;
            if (def != use->src->next) return 0;
            break;

        case 0x13c: case 0x13d: case 0x142:
        case 0x2fc: case 0x2fd: case 0x300: {
            unsigned bits = use->type & 0xfff;
            unsigned v = bits > 16 ? 32 : 16;
            unsigned n = (unsigned)limit;
            while ((v >>= 1) != 0)
                n++;
            need = (unsigned char)(n + 1);
            if (use->dst->kind != 1) return 0;
            if (!use->dst->reg) return 0;
            if (use->dst->reg->kind != 1) return 0;
            if (def != use->src->next) return 0;
            break;
        }

        case 0x41e: case 0x41f: case 0x422: case 0x423: case 0x424: case 0x425:
        case 0x426: case 0x427: case 0x42a: case 0x42b: case 0x42e: case 0x42f:
        case 0x43a: case 0x43b:
            // log2 of the operand size, then check the size table
            need = (unsigned char)(log2(16) + 1);
            if (tls_114cc[defNo].count > 1) return 0;
            if (def == use->src->next) {
                if (use->src->next->next->kind != 1) return 0;
            } else if (def == use->src->next->next) {
                if (use->src->next->kind != 1) return 0;
            } else {
                return 0;
            }
            break;

        case 0x420: case 0x421: case 0x428: case 0x429: case 0x42c: case 0x42d:
        case 0x430: case 0x431: {
            Tuple *n = use->src->next;
            Tuple *q;
            if (def == n) q = n->next;
            else if (def == n->next) q = n;
            else return 0;
            if (q->kind != 1) return 0;
            if (!q->reg || q->reg->kind != 1) return 0;
            break;
        }

        case 0x44c: case 0x44d: case 0x44e: case 0x44f: case 0x450: case 0x451:
        case 0x452: case 0x453: case 0x454: case 0x455: case 0x456: case 0x457: {
            if (tls_114cc[defNo].count > 1) return 0;
            if (def == use->src) {
                if (use->src->next->kind != 1) return 0;
                if (!use->src->next->reg || use->src->next->reg->kind != 1) return 0;
            } else if (def == use->src->next) {
                if (use->src->kind != 1) return 0;
                if (!use->src->reg || use->src->reg->kind != 1) return 0;
            } else {
                return 0;
            }
            break;
        }

        case 0x15b: case 0x15c: case 0x15d: case 0x160: case 0x161: case 0x162:
            break;

        default: {
            if (op == 0) return 0;
            if (op >= 0x4f5) return 0;
            if (((unsigned)Opcode_dope[op] & 0x20000) != 0) return 0;
            if (((unsigned)g_10009fdc[op] & 0x20) != 0) return 0;
            if (((unsigned)Opcode_dope[op] & 0x2000) != 0 ||
                ((unsigned)Opcode_dope[op] & 0x4000) != 0 ||
                ((unsigned)Opcode_dope[op] & 0x80000) != 0 ||
                ((unsigned)Opcode_dope[op] & 0x80000) != 0 ||
                ((unsigned)Opcode_dope[op] & 0x80000) != 0 ||
                ((unsigned)Opcode_dope[op] & 0x80000) != 0) {
                // use the operand checks below
            } else if (((unsigned)Opcode_dope[op] & 0x4000000) == 0) {
                return 0;
            }
            if (Opcode_oprnum[op] < 2) return 0;
            if (((unsigned)g_10009fdc[op] & 0x80) != 0) {
                if (def == use->src->next) break;
                if (!PpSsaCanSwapFMA3Srcs(use, u->def)) return 0;
                break;
            }
            if ((((unsigned)Opcode_dope[op] & 0x80000000) != 0) ||
                (((unsigned)Opcode_dope[op] & 0x40) != 0) ||
                Opcode_oprnum[op] >= 3) {
                if (use->src->next->kind != 7) {
                    if (def == use->src->next) break;
                    if (!PpSsaCanSwapSrcs(use, u->def)) return 0;
                    break;
                }
            }
            if (((unsigned)Opcode_dope[op] & 0x800) == 0) return 0;
            if ((use->field_12 & 0x1f000) == 0x5000 &&
                !(tls_850->flags & 0x40)) return 0;
            if (def == use->src) break;
            return 0;
        }
        }

        // after the switch
        if (MscOpcodeFaultsIfNot16ByteAligned(op)) {
            unsigned bits = log2(16) + 1;
            if (need <= bits)
                need = bits;
        }
        if (count < need)
            return 0;
        if (PpSsaDefInRange(t->next, use->prev, src))
            return 0;
        if (tls_114cc[defNo].list[i].def == u->def)
            i++;
    }

    for (unsigned j = 0; j < tls_114cc[defNo].count; ) {
        SsaUse *u = &tls_114cc[defNo].list[j];
        Tuple **saved = u->def;
        PpSsaTupReplaceSrc(u->use, *u->def, src);
        if (tls_114cc[defNo].list[j].def == saved)
            j++;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
