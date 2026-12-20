// Reference propagation through the loop tree of the global-register pass.

struct tagBV;
struct tagLOOP {
    tagLOOP *field_0;
    tagLOOP *field_4;
    tagLOOP *field_8;
    char pad_c[0x2c];
    tagBV *field_38;
};

void __fastcall SbvOr(tagBV *dst, tagBV *src);

// @ 0x1016b700 forced 0,4,5,1,3,2; frame align on
void PropagateRefsUp(tagLOOP *loop)
{
    if (!loop)
        return;
    do {
        PropagateRefsUp(loop->field_4);
        if (loop->field_8)
            SbvOr(loop->field_8->field_38, loop->field_38);
        loop = loop->field_0;
    } while (loop);
}
