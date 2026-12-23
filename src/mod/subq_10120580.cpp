// 1 when two same-named symbols cannot merge; marks both with flag 0x2000 for an import/definition pair (mod.obj).
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                // 0x20
    char field_24[0x10];
    unsigned char kind;            // 0x34
    char field_35[6];
    unsigned flags_3b;             // 0x3b
};
#pragma pack(pop)

static __forceinline int MarkBoth(tagSYMBOL *a, tagSYMBOL *b)
{
    a->flags |= 0x2000;
    b->flags |= 0x2000;
    return 1;
}

// @ 0x10120580 open 63%
int __fastcall ModSymbolsNotCompatible(tagSYMBOL *a, tagSYMBOL *b)
{
    unsigned char c = a->kind;
    unsigned battr, aattr, imp;
    unsigned aflag;
    if (c != b->kind)
        return 1;
    if (c != 1 && c != 4)
        return 0;
    battr = b->flags_3b;
    aattr = a->flags_3b;
    imp = (battr >> 11) & 1;
    if (((imp != 0 && (aattr & 0x800) == 0) || ((aattr & 0x800) != 0 && imp == 0))
        && ((c == 1 && (aattr & 0x1e0) == 0x40 && (battr & 0x1e0) == 0x40)
            || (c == 4 && (aattr & 0x1e0) == 0x80 && (battr & 0x1e0) == 0x80)))
        return MarkBoth(a, b);
    if (c != 1) {
        aflag = a->flags & 0x200000;
        if (aflag == 0 || (aattr & 0x1e0) != 0x80) {
            if ((b->flags & 0x200000) == 0)
                return 0;
        } else if ((b->flags & 0x200000) == 0) {
            if ((battr & 0x1e0) == 0xa0)
                return MarkBoth(a, b);
            if ((b->flags & 0x200000) == 0)
                return 0;
        }
        if ((battr & 0x1e0) != 0x80)
            return 0;
        if (aflag == 0x200000)
            return 0;
        if ((aattr & 0x1e0) != 0xa0)
            return 0;
        return MarkBoth(a, b);
    }
    aflag = a->flags & 0x200000;
    if (aflag == 0 || (aattr & 0x1e0) != 0x40) {
        if ((b->flags & 0x200000) == 0)
            return 0;
    } else if ((b->flags & 0x200000) == 0) {
        unsigned bc = (battr >> 5) & 0xf;
        if (bc == 1 || bc == 3)
            return MarkBoth(a, b);
        if ((b->flags & 0x200000) == 0)
            return 0;
    }
    if ((battr & 0x1e0) != 0x40 || aflag == 0x200000)
        return 0;
    {
        unsigned ac = (aattr >> 5) & 0xf;
        if (ac != 1 && ac != 3)
            return 0;
    }
    return MarkBoth(a, b);
}
