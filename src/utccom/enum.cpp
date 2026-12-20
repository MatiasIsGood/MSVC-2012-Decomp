// Enumeration helpers for external filenames.
namespace CEnumExternalFilenames {
struct EnumData {
    void *vtable;
    wchar_t *names;
    int field_14;
    int limit;
    int index;
    int field_8;
    int field_4;
    virtual void dummy();
};
struct IEnum {
    virtual long __stdcall Skip(unsigned long);
};
struct XEnumExternalFilenames2 : EnumData, IEnum {
    long __stdcall Skip(unsigned long);
};

// @ 0x10224b70 forced reg _i$1 edx
long __stdcall XEnumExternalFilenames2::Skip(unsigned long n)
{
    XEnumExternalFilenames2 *self = this;
    while (n) {
        int i = self->index;
        --n;
        if (i >= self->limit)
            break;
        wchar_t *p = self->names;
        i += 2;
        for (;;) {
            self->index = i;
            if (p[i] == 0)
                break;
            ++i;
        }
        ++self->index;
    }
    return 0;
}
}
