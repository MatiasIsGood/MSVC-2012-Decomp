// Applies a COFF relocation fixup for a WVM operand tuple.
struct tagSYMBOL {
    char pad_00[0x20];
    unsigned int flags;    // 0x20
};

struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
};

struct tagREF {
    char pad_00[0x0c];
    tagSYM *sym;           // 0x0c
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagREF *ref;           // 0x24
    char pad_28[0x04];
    tagREF *field_2c;      // 0x2c: read like ref for kinds 5 and 6
};

struct DATABUF {
    void Fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);
};

// The mask in a local, returned by value, keeps the full-width `and eax, 0x60` of the original (docs/codegen.md).
static __forceinline int fixupMemRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100c4560 open 92% other: the hot part matches; the kind 5/6 block lacks the original's xor ecx, ecx; test eax, eax; je (sym = 0 and a second test of field_2c, folded here after the early return) and is not moved to the cold area
void __fastcall WvmCoApplyFixup(Tuple *t, long off, DATABUF *buf)
{
    tagSYMBOL *sym;
    if (fixupMemRefKindMask(t->kind)) {
        if (!t->field_2c)
            return;
        sym = 0;
        if (t->field_2c)
            sym = t->field_2c->sym->symbol;
    } else if (t->kind == 4) {
        sym = (tagSYMBOL *)t->ref;
    } else {
        sym = t->ref->sym->symbol;
    }
    if (!sym)
        return;
    unsigned short type = (sym->flags & 0x200000) ? 13 : 3;
    buf->Fixup((unsigned long)off, sym, type);
}
