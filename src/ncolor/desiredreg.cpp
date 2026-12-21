// Find a candidate whose region overlaps and whose bit vector contains the point.
struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);

struct tagSYM {
    unsigned short bits;                            // 0x0
    char pad_2[0xa];
    tagSYM *field_c;                                // 0xc
    tagSYM *next;                                   // 0x10
    char pad_14[0xc];
    void *field_20;                                 // 0x20
    unsigned start;                                 // 0x24
    unsigned length;                                // 0x28
};

// @ 0x100c6680 forced 0,7,1,2,3,4,5,8,6
tagSYM *NColDesiredReg(tagSYM *list, unsigned value, tagBV *bv)
{
    tagSYM *s = list->field_c;
    while (s) {
        if ((s->bits & 0xfff) == value &&
            (list == s || ((int)list->length < (int)(s->start + s->length) &&
                           (int)s->length < (int)(list->start + list->length))) &&
            SbvTestBit(bv, (unsigned long)(size_t)s->field_20))
            break;
        s = s->next;
    }
    return s;
}
