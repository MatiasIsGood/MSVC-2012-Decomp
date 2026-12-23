// build: /Zc:wchar_t-
// OptTryNeg from optimize.obj: can t be negated in place (mode 0..3 allows progressively more); does it if so.

class Tuple {
public:
    void *vtable;                                  // 0x00
    Tuple *next;                                   // 0x04
    int opcode;                                    // 0x08
    unsigned char kind;                            // 0x0c
    char pad_d[0x10 - 0xd];
    unsigned type;                                 // 0x10
    char pad_14[0x24 - 0x14];
    unsigned field_24;                             // 0x24
    __int64 ival;                                  // 0x28
    char pad_30[0x34 - 0x30];
    Tuple *src;                                    // 0x34
};

struct TlsOpt {
    char pad_0[0xf6ec];
    int changed;                                   // 0xf6ec
};
extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;
static __forceinline TlsOpt *Tls()
{
    return (TlsOpt *)((void **)__readfsdword(0x2c))[tls_index];
}

__int64 __fastcall allshl(__int64 value, int count);
__int64 __fastcall allshr(__int64 value, int count);
__int64 __fastcall aullshr(__int64 value, int count);
__int64 __fastcall FixIval(unsigned type, __int64 value);
int __fastcall MapOpcode(int op);
void __fastcall OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *__fastcall OptInsertUnary(Tuple *t, Tuple *parent, int zero);
void __fastcall OptConstFold(Tuple *t, Tuple *parent);
int __fastcall FMcompare(const void *value, int width, const void *zero);
__int64 __fastcall MinValForType(unsigned type);
Tuple *__fastcall MakeIntConst(unsigned type, __int64 value);
Tuple *AppendSrc(Tuple *t, Tuple *a);
extern unsigned short Flzero[];

// @ 0x100747c0 open 59% regalloc: opcode numbers of the 2012 switch are mapped from the dispatch by guesswork (only 0x4f7 iconst, 0x514 convert, 0x515 not, 0x516 neg are confirmed), the frame differs (original sub esp,0x10), and the original is a profiled build with cold blocks
int __fastcall OptTryNeg(Tuple *t, Tuple *parent, int mode)
{
    Tuple *l;
    __int64 v;

    for (;;) {
        switch (t->opcode) {
        case 0x4f7: { // integer constant: negate it when the mode allows it
            unsigned tt = t->type;
            unsigned c1;
            if (((tt >> 0xc) & 0x1f) != 1 && (tt & 0xfff) > 7)
                return 0;
            c1 = (tt >> 0xc) & 0x1f;
            v = t->ival;
            {
                __int64 nv = FixIval(tt, -v);
                if (mode < 3 && (mode < 2 || c1 != 1) && (mode < 1 || nv <= v)) {
                    if (mode < 0)
                        return 0;
                    if (c1 != 2)
                        return 0;
                    if (nv <= v)
                        return 0;
                }
                t->ival = nv;
            }
            Tls()->changed = 1;
            return 1;
        }
        case 0x4f9: { // float constant
            if (mode < 1 && FMcompare(&t->field_24, 4, Flzero) != 0)
                return 0;
            OptInsertUnary(t, parent, 0);
            OptConstFold(t, parent);
            Tls()->changed = 1;
            return 1;
        }
        case 0x514: { // convert: look through it
            unsigned ty = t->type;
            if (((1u << ((ty >> 0xc) & 0x1f)) & 0x1e) != 0 && (t->src->type & 0xfff) < (ty & 0xfff))
                return 0;
            if (((ty >> 0xc) & 0x1f) == 5) {
                Tuple *c = t->src;
                __int64 m;
                if ((c->type & 0xf000) == 0x2000)
                    return 0;
                if (c->kind == 0x14) {
                    if (c->ival == 0)
                        return 0;
                    m = MinValForType(ty);
                    if (c->ival == m)
                        return 0;
                }
            }
            t = t->src;
            continue;
        }
        case 0x515: // not: only mode 3 turns it into "add 1"
            if (mode != 3)
                return 0;
            t->opcode = MapOpcode(0x52c);
            AppendSrc(t, MakeIntConst(t->type, 1));
            Tls()->changed = 1;
            return 1;
        case 0x516: // neg: lift it above
            OptLiftSrc(t, parent);
            Tls()->changed = 1;
            return 1;
        default: {
            // sub / div / mul: try to negate one of the sources
            int base = t->opcode;
            if (base != 0x517 && base != 0x518 && base != 0x519)
                return 0;
            if (base == 0x517) {
                if (OptTryNeg(t->src, t, mode) == 0)
                    return 0;
                t->opcode = MapOpcode(0x52c);
                Tls()->changed = 1;
                return 1;
            }
            if (base == 0x518 && (t->type & 0xf000) == 0x2000)
                return 0;
            for (l = t->src; l != 0; l = l->next)
                if (OptTryNeg(l, t, 0) != 0)
                    return 1;
            if (mode >= 1) {
                for (l = t->src; l != 0; l = l->next)
                    if (OptTryNeg(l, t, 1) != 0)
                        return 1;
                if (mode >= 2) {
                    for (l = t->src; l != 0; l = l->next)
                        if (OptTryNeg(l, t, 2) != 0)
                            return 1;
                    if (mode >= 3) {
                        for (l = t->src; l != 0; l = l->next)
                            if (OptTryNeg(l, t, 3) != 0)
                                return 1;
                    }
                }
            }
            return 0;
        }
        }
    }
}
