// @ 0x100ef530 open 51%
// partial: 2005 chain logic adapted; the 2012 EquivType guard, GCREF marking and the use-chain tail are approximate
// GCSetGCPtrRefonSDSUChainDownwards from gc.obj: from a marked instruction's destination,
// mark the symbol and follow its single use downwards. Adapted from the 2005 reference
// (c2/gc.c:176) to the 2012 offsets read off the disassembly.
class Tuple;

struct SYM {
    char field_0[8];
    int kind;                                   // +8, 3 = SK_TMP
    char field_c[0x12];
    int def;                                    // +0x18? (compared with 0)
    char field_1c[0xc];
    unsigned char fl6;                          // +0xa
};

class Tuple {
public:
    char field_0[0xc];
    int kind;                                   // +0xc
    char field_10[0x14];
    SYM *sym;                                   // +0x24
    int field_28;                               // +0x28
    char field_2c[8];
    Tuple *dst;                                 // +0x34
};

extern int g_103e7364;
int EquivType(void *, int *);
Tuple *TupFindUseSym(Tuple *, SYM *, Tuple **);

int __fastcall GCSetGCPtrRefonSDSUChainDownwards(Tuple *t)
{
    int kind;
    SYM *s;
    int n = 0;
    Tuple *dst;

    if ((dst = t->dst) == 0)
        return 0;
    kind = dst->kind;
    if (kind == 1 && dst->sym->kind == 3 && dst->sym->def != 0) {
        Tuple *u;
        Tuple *use;

        s = dst->sym;
        if (EquivType((char *)dst + 0x10, &g_103e7364))
            return 0;
        if (!(s->fl6 & 0x40)) {
            s->fl6 |= 0x40;
            n = 1;
        }
        u = TupFindUseSym(t, s, &use);
        if (!(u->field_0[0] & 0x40)) {
            u->field_0[0] |= 0x40;
            n = 1;
        }
        if (GCSetGCPtrRefonSDSUChainDownwards(u) || n)
            n = 1;
    } else if (kind == 4) {
        s = dst->sym;
        if (!(s->fl6 & 0x40)) {
            s->fl6 |= 0x40;
            n = 1;
        }
    }
    return n;
}
