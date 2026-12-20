// The Next method of the external-filenames enumerator (utccom.obj).
struct CEnumExternalFilenames {
    void *inner;
    struct XEnumExternalFilenames {
        virtual long __stdcall Next(unsigned long, unsigned short **, unsigned long *);
    };
};

// @ 0x102247b0 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Next(
    unsigned long n, unsigned short **names, unsigned long *more)
{
    void **inner = (void **)((char *)this + 4);
    void *outer;
    void ***vt = (void ***)inner;
    return ((long (__stdcall *)(void *, unsigned long, void **, unsigned short **, unsigned long *))(*vt)[3])
        (inner, n, &outer, names, more);
}
