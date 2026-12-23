// Whether two leafs have the same value: the same definition, or definitions of the same value (ssa_alias.obj).
struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 1 a machine register
    unsigned char field_9[0x20 - 9];
    unsigned number;                // 0x20: its attribute in RegAttrib
};

class Tuple {
public:
    unsigned char field_0[0xc];
    unsigned char kind;             // 0x0c
    unsigned char field_d[7];
    unsigned tag : 2;               // 0x14: 1 and 2 a definition with a value number
    unsigned valueNumber : 30;
    Tuple *udLink;                  // 0x18
    unsigned char field_1c[0x28 - 0x1c];
    tagSYM *reg;                    // 0x28

    static int CmpLeafs(Tuple *a, Tuple *b);
};

extern const unsigned long RegAttrib[];
Tuple *SsaDeriveLvalDef(Tuple *def);

// A leaf that can have a definition: not a machine register that has none.
static __forceinline int CanHaveDefinition(Tuple *t)
{
    if (!((1 << t->kind) & 0x66))
        return 0;
    if (t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}

// A constant can have the value number of a variable.
static __forceinline int SameValue(Tuple *a, Tuple *b)
{
    if (a->kind != b->kind && b->kind != 7 && a->kind != 7)
        return 0;
    return a->valueNumber == b->valueNumber;
}

// @ 0x1017c150 open 88%
int SsaCmpOpLeafs(Tuple *a, Tuple *b)
{
    if (!CanHaveDefinition(a) || !CanHaveDefinition(b))
        return Tuple::CmpLeafs(a, b) == 0;
    Tuple *defB = b->udLink;
    if (defB == a)
        return 1;
    Tuple *defA = a->udLink;
    if (defA == b)
        return 1;
    if (!defA || !defB) {
        if (!a->valueNumber || !b->valueNumber)
            return 0;
        return SameValue(a, b);
    }
    if (defA->tag == 1 && defB->tag == 1)
        return SameValue(defA, defB);
    if ((defA->tag == 1 || defA->tag == 2) && defB->tag == defA->tag)
        return SameValue(SsaDeriveLvalDef(defA), SsaDeriveLvalDef(defB));
    return 0;
}
