// SEH-wrapped COM methods of utccom.  These are thin wrappers that call through another
// interface inside __try and return E_ABORT when ComExceptFilter reports an exception.
// build: /GS
#include <excpt.h>

struct _EXCEPTION_POINTERS;
int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);

struct ILinkDataRO { virtual void f(); };
struct ICOFFSymRO { virtual void f(); };

// The read-only symbol holds the read/write interface it delegates to at offset 4.
// SzFile is the eighth virtual of that interface (vtable slot 0x1c).
struct ICOFFSymRW {
    virtual long __stdcall QueryInterface();
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
    virtual long __stdcall CAuxSym();
    virtual long __stdcall ISection();
    virtual long __stdcall ISym();
    virtual long __stdcall StorageClass();
    virtual long __stdcall SzFile(ILinkDataRO **);
};

namespace CCOFF {
// The read-only table embeds a writer at offset 4.  Emitting the symbol table
// on that writer is its seventh virtual (vtable slot 0x18).
struct ISymTabWriter {
    virtual long __stdcall QueryInterface();
    virtual long __stdcall AddRef();
    virtual long __stdcall Release();
    virtual long __stdcall PbSym();
    virtual long __stdcall ISymNext();
    virtual long __stdcall NextCOFFSym(ICOFFSymRO *, unsigned long *);
    virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
};
struct XCOFFSymTabRW {
    virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
    virtual long __stdcall ISYMNextCOFFSymRW(ICOFFSymRW *, unsigned long *);
};
struct XCOFFSymTabRO {
    virtual long __stdcall EmitCOFFSymbolTable(unsigned char *, unsigned long);
    virtual long __stdcall ISYMNextCOFFSymRO(ICOFFSymRO *, unsigned long *);
    ISymTabWriter writer;
};
}

namespace CCOFFSym {
struct XCOFFSymRO {
    virtual long __stdcall FCOMSymbol(int *);
    virtual long __stdcall SzFile(ILinkDataRO **);
    ICOFFSymRW writable;
};
struct XCOFFSymRW {
    virtual long __stdcall SzFile(ILinkDataRO **);
};
}

namespace CCOFFAuxSym {
struct XCOFFAuxSym {
    virtual long __stdcall Length(unsigned long *);
    virtual long __stdcall CLineNo(unsigned long *);
    virtual long __stdcall CRelocs(unsigned long *);
    virtual long __stdcall ImgAuxSym(unsigned char *);
    virtual long __stdcall AuxType(unsigned char *);
    virtual long __stdcall MiscLineNo(unsigned long *);
    virtual long __stdcall NewSymCrc(unsigned long *);
    virtual long __stdcall TkFile(unsigned long long *);
    virtual long __stdcall Tocid(unsigned char *);
    virtual long __stdcall TokenDef(unsigned long *);
};
}

namespace CCOFF {
struct XEnumContrib {
    virtual long __stdcall Skip(unsigned long);
};
}

namespace CPublicSym {
struct XPublicSym {
    virtual long __stdcall TkFile(unsigned long long *);
};
}

namespace CC2 {
struct XCOFFObj {
    virtual long __stdcall SzRefForIsym(unsigned long long, ILinkDataRO **);
};
}

// The end of the original's __try body is never reached: no code leaves it, and the filter follows at once. What the
// source had there (an assertion, perhaps) is not known; __assume(0) gives the same bytes.
// @ 0x10224460 open 92% other: all bytes are the original's; the check cannot place the filter and handler labels in the scope table
long CCOFF::XCOFFSymTabRW::EmitCOFFSymbolTable(unsigned char *, unsigned long)
{
    __try {
        __assume(0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224410 open 95% other: all bytes are the original's; the check cannot place the filter and handler labels in the scope table
long CCOFF::XCOFFSymTabRO::EmitCOFFSymbolTable(unsigned char *buffer, unsigned long size)
{
    __try {
        ISymTabWriter *p = &writer;
        return p->EmitCOFFSymbolTable(buffer, size);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// The end of the original's __try body is never reached: no code leaves it, and the filter follows at once. What the
// source had there (an assertion, perhaps) is not known; __assume(0) gives the same bytes.
// @ 0x10224640 open 92% other: all bytes are the original's; the check cannot place the filter and handler labels in the scope table; folded with CLineNo, CRelocs and ImgAuxSym
long CCOFFAuxSym::XCOFFAuxSym::Length(unsigned long *)
{
    __try {
        __assume(0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x102244d0 open other: same SEH scope-table mismatch
long CCOFFSym::XCOFFSymRO::FCOMSymbol(int *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224560 open 95% other: all bytes are the original's; the check cannot place the filter and handler labels in the scope table
long CCOFF::XCOFFSymTabRO::ISYMNextCOFFSymRO(ICOFFSymRO *sym, unsigned long *pindex)
{
    __try {
        ISymTabWriter *p = &writer;
        return p->NextCOFFSym(sym, pindex);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x102245b0 open other: same SEH scope-table mismatch
long CCOFF::XCOFFSymTabRW::ISYMNextCOFFSymRW(ICOFFSymRW *, unsigned long *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224bd0 open 95% other: all bytes are the original's; the check cannot place the filter and handler labels in the scope table
long CCOFFSym::XCOFFSymRO::SzFile(ILinkDataRO **name)
{
    __try {
        ICOFFSymRW *p = &writable;
        return p->SzFile(name);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224b10 open other: same SEH scope-table mismatch
long CCOFF::XEnumContrib::Skip(unsigned long)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224db0 open other: same SEH scope-table mismatch
long CPublicSym::XPublicSym::TkFile(unsigned long long *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224230 open other: same SEH scope-table mismatch
long CCOFFAuxSym::XCOFFAuxSym::AuxType(unsigned char *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224740 open other: same SEH scope-table mismatch
long CCOFFAuxSym::XCOFFAuxSym::NewSymCrc(unsigned long *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224e10 open other: same SEH scope-table mismatch
long CCOFFAuxSym::XCOFFAuxSym::Tocid(unsigned char *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224e80 open other: same SEH scope-table mismatch
long CCOFFAuxSym::XCOFFAuxSym::TokenDef(unsigned long *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x102246d0 open other: same SEH scope-table mismatch
long CCOFFAuxSym::XCOFFAuxSym::MiscLineNo(unsigned long *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224d40 open other: same SEH scope-table mismatch
long CCOFFAuxSym::XCOFFAuxSym::TkFile(unsigned long long *)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x10224c90 open other: same SEH scope-table mismatch
long CC2::XCOFFObj::SzRefForIsym(unsigned long long, ILinkDataRO **)
{
    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}
