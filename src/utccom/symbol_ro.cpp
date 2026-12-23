// build: /GS
#include <excpt.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
struct ILinkDataRO;
struct IEnumAuxSym;

// The read-only interface is followed by the read/write interface it delegates to.
struct ICOFFSymRW {
    virtual long __stdcall QueryInterface(const struct _GUID &, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall CAuxSym(unsigned char *);
    virtual long __stdcall ISection(int *);
    virtual long __stdcall ISym(unsigned long *);
    virtual long __stdcall StorageClass(unsigned char *);
    virtual long __stdcall SzFile(ILinkDataRO **);
    virtual long __stdcall SzName(ILinkDataRO **);
    virtual long __stdcall TkFile(unsigned __int64 *);
    virtual long __stdcall Type(unsigned short *);
    virtual long __stdcall Value(unsigned long *);
    virtual long __stdcall EnumAuxSym(IEnumAuxSym **);
};

struct CCOFFSym {
    struct XCOFFSymRO {
        ICOFFSymRW writable;
        virtual long __stdcall CAuxSym(unsigned char *);
        virtual long __stdcall ISection(int *);
        virtual long __stdcall ISym(unsigned long *);
        virtual long __stdcall StorageClass(unsigned char *);
        virtual long __stdcall SzName(ILinkDataRO **);
        virtual long __stdcall TkFile(unsigned __int64 *);
        virtual long __stdcall Type(unsigned short *);
        virtual long __stdcall Value(unsigned long *);
        virtual long __stdcall EnumAuxSym(IEnumAuxSym **);
    };
};

// The pointer in a local gives the original's registers (this + 4 in ecx, the table in eax).
// The cold handlers all return E_ABORT after the shared filter accepts the exception.
#define FORWARD_SYMBOL(method, result) \
    __try { ICOFFSymRW *rw = &writable; return rw->method(result); } \
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) { \
        return 0x80004004; \
    }

// @ 0x1018a470 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::CAuxSym(unsigned char *count)
{
    FORWARD_SYMBOL(CAuxSym, count)
}

// @ 0x10188750 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::ISection(int *section)
{
    FORWARD_SYMBOL(ISection, section)
}

// @ 0x1018f4d0 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::ISym(unsigned long *index)
{
    FORWARD_SYMBOL(ISym, index)
}

// @ 0x10187cc0 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::StorageClass(unsigned char *storage)
{
    FORWARD_SYMBOL(StorageClass, storage)
}

// @ 0x100f5b70 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::SzName(ILinkDataRO **name)
{
    FORWARD_SYMBOL(SzName, name)
}

// @ 0x10189db0 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::TkFile(unsigned __int64 *token)
{
    FORWARD_SYMBOL(TkFile, token)
}

// @ 0x1018a550 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::Type(unsigned short *type)
{
    FORWARD_SYMBOL(Type, type)
}

// @ 0x1018a230 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::Value(unsigned long *value)
{
    FORWARD_SYMBOL(Value, value)
}

// @ 0x1011e380 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::EnumAuxSym(IEnumAuxSym **enumerator)
{
    FORWARD_SYMBOL(EnumAuxSym, enumerator)
}
