struct tagSYM {
    unsigned type;
    char field_4[8];
    tagSYM *base, *next;
    char field_14[12];
    int reg, size, offset;
    char field_2c[0x38];
};
extern unsigned g_103ea52c;
extern __declspec(thread) tagSYM *tls_113f4;

// @ 0x10066c50 forced 0,1,5,6,7,8,10,9,2,3/4
tagSYM *RegGetSubReg(tagSYM *sym, int size, int offset)
{
    const unsigned baseMask = 0x1f000;
    if ((sym->type == g_103ea52c ||
         ((sym->type & baseMask) == 0xd000 && (unsigned short)(sym->type & 0xfff) <= 16)) &&
        size <= 32)
        sym = &tls_113f4[sym->reg + 16];
    for (tagSYM *sub = sym->base; ; sub = sub->next)
        if (size == sub->size && offset == sub->offset && !((sub->type ^ sym->type) & baseMask))
            return sub;
}
