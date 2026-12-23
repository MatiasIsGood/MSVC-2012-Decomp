// @ 0x1016fa40 open 56%
// The operand c of t is only used under the bit mask: tighten constants, drop dead operands (optimize.obj).
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;             // +0
    Tuple *next;              // +4
    int opcode;               // +8
    unsigned char kind;       // +c
    unsigned char flags;      // +d
    unsigned char field_e;    // +e
    unsigned char condition;  // +f
    TupleType type;           // +10
    int f14;                  // +14
    Tuple *prev;              // +18
    int f1c, f20, f24;        // +1c +20 +24
    union {
        struct { int f28, f2c; };
        __int64 value;
    };
    Tuple *src;               // +30
    Tuple *dst;               // +34
};

extern __declspec(thread) char tls_0[];

unsigned __fastcall OptLog2(unsigned __int64 mask);
__int64 __fastcall FixIval(unsigned __int64 value, TupleType type);
unsigned __int64 __fastcall OptAndMask(Tuple *);

void __fastcall OptPushCstMask(Tuple *t, Tuple *c, unsigned __int64 mask)
{
    Tuple *p;
    Tuple *k;
    unsigned __int64 v;
    unsigned __int64 nv;
    unsigned __int64 m2;
    TupleType ty;
    unsigned cnt;

    for (;;) {
        if (mask == 0 && ((1u << c->kind) & 0x380) == 0)
            break;
        t = c;
        switch (c->opcode) {
        case 0x4f7:                                     // not
            c = c->src;
            continue;
        case 0x52c:                                     // add
        case 0x52d:                                     // sub
            m2 = (2ULL << OptLog2(mask)) - 1;
            for (p = c->src; p != 0; p = p->next) {
                OptPushCstMask(c, p, m2);
                if (c->src->next != 0 && c->src->next->next == 0) {
                    Tuple *kk = (p->opcode == 0x530 || p->opcode == 0x531) ? p->src->next : p;
                    if (kk->kind == 7) {
                        unsigned __int64 kv;
                        if (p->opcode == 0x531) {
                            kv = 0;
                            if ((int)(kk->value >> 32) < 1
                                && ((int)(kk->value >> 32) < 0
                                    || (unsigned)kk->value < (p->type.bits & 0xfff) * 8))
                                kv = 1ULL << (int)kk->value;
                        } else {
                            kv = kk->value;
                        }
                        mask |= kv;
                        m2 &= -(mask & -mask);
                    }
                }
            }
            return;
        case 0x52e:                                     // mul
            m2 = (2ULL << OptLog2(mask)) - 1;
            for (p = c->src; p != 0; p = p->next)
                OptPushCstMask(c, p, m2);
            return;
        case 0x530:                                     // and
        case 0x515:                                     // or
            for (p = c->src; p != 0; p = p->next)
                OptPushCstMask(c, p, mask);
            return;
        case 0x531:                                     // shl
            k = c->src->next;
            if (k->kind != 7)
                return;
            mask = (unsigned __int64)OptAndMask(c) & (mask >> (int)k->value);
            c = c->src;
            continue;
        default:                                        // iconst and everything else
            v = c->value;
            nv = v & mask;
            if (FixIval(mask & ~v, c->type) < nv)
                nv = v | FixIval(~mask, c->type);
            if (c->value != nv) {
                c->value = nv;
                *(int *)(tls_0 + 0xf6ec) = 1;
            }
            return;
        }
    }
}
