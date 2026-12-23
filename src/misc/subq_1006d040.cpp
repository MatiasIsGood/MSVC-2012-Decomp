// @ 0x1006d040 open 64% regalloc: original keeps sym in edi, flag in ebx, the scaled index in esi and the TLS block in edx; this build spills flag to [ebp-4] and reuses edi for the walk. volatile tls_113f4 reproduces the per-test reloads, but the walk block and the shared 0x80 constant still differ.
struct TupleType { unsigned bits; };
struct tagSYM {
    TupleType field_0;              // 0x00
    char field_4[8];
    tagSYM *field_c;                // 0x0c
    tagSYM *field_10;               // 0x10
    char field_14[0xc];
    unsigned long field_20;         // 0x20
    long field_24;                  // 0x24
    long field_28;                  // 0x28
    char tail[0x64 - 0x2c];          // sizeof(tagSYM) = 0x64
};
extern __declspec(thread) tagSYM *volatile tls_113f4;
extern TupleType g_103e8184, g_103e8188, g_103e818c;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int flag)
{
    unsigned mask = 0xfff;
    tagSYM *t = sym->field_c;
    if (tls_113f4[t->field_20].field_0.bits == g_103e8184.bits) {
        if (!flag)
            return t;
        if (sym->field_28 >= 0x80)
            return t;
        while (t && t->field_24 == 0x80 && t->field_28)
            t = t->field_10;
        return t;
    }
    if (tls_113f4[t->field_20].field_0.bits == g_103e8188.bits ||
        tls_113f4[t->field_20].field_0.bits == g_103e818c.bits)
        return sym->field_24 <= 0x80 ? t : sym;
    if ((tls_113f4[t->field_20].field_0.bits & 0x1f000) == 0xc000 &&
        (tls_113f4[t->field_20].field_0.bits & mask) <= 0x10)
        return sym->field_24 <= 0x80 ? t : sym;
    if ((tls_113f4[t->field_20].field_0.bits & 0x1f000) == 0xd000 &&
        (tls_113f4[t->field_20].field_0.bits & mask) <= 0x10)
        return sym->field_24 <= 0x80 ? t : sym;
    if ((tls_113f4[t->field_20].field_0.bits & 0x1f000) == 0xe000 &&
        (tls_113f4[t->field_20].field_0.bits & mask) <= 0x10)
        return sym->field_24 <= 0x80 ? t : sym;
    return t;
}
