#include <stddef.h>

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FDoingCodeGen;
void LtcgInitCodegen();
void LtcgMarkImportedSyms(unsigned __int64 *, int);

struct ILinkDataRO {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual long __stdcall GetData(unsigned __int64 **, unsigned long *) = 0;
};
struct IObjFile2;
enum __MIDL___MIDL_itf_objint_0000_0000_0002 { };
typedef __MIDL___MIDL_itf_objint_0000_0000_0002 FileKind;
struct Module {
    char field_0[0x394];
    union {
        unsigned flags;
        struct { unsigned short lowFlags; unsigned char highFlags, field_397; };
    };
    unsigned options;
};
struct CC2 {
    Module *module;
    char field_4[0x10];
    struct XObjHandler6 {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual void slot3();
        virtual void slot4();
        virtual long __stdcall IObjFileForFile(unsigned short *, unsigned short, unsigned long,
            unsigned long, unsigned __int64, FileKind, IObjFile2 **);
        virtual void slot6();
        virtual void slot7();
        virtual void slot8();
        virtual void slot9();
        virtual void slot10();
        virtual void slot11();
        virtual void slot12();
        virtual long __stdcall CodeGen2(int, unsigned short **, ILinkDataRO *, ILinkDataRO **, ILinkDataRO **);
        virtual long __stdcall CodeGen3(int, unsigned short **, ILinkDataRO *, ILinkDataRO *,
            ILinkDataRO **, ILinkDataRO **);
        virtual long __stdcall IObjFileForFile2(unsigned short *, unsigned short, unsigned long,
            unsigned long, unsigned __int64, FileKind, IObjFile2 **, unsigned long *);
    } handler;
};

// @ 0x101a7510 forced 0,2,3,1
long __stdcall CC2::XObjHandler6::CodeGen3(int count, unsigned short **names,
    ILinkDataRO *input, ILinkDataRO *imports, ILinkDataRO **output, ILinkDataRO **extra)
{
    FDoingCodeGen.value = 1;
    LtcgInitCodegen();
    unsigned __int64 *symbols;
    unsigned long size;
    if (imports->GetData(&symbols, &size) < 0)
        return 0x80004005;
    size /= sizeof(*symbols);
    LtcgMarkImportedSyms(symbols, size);
    return CodeGen2(count, names, input, output, extra);
}

// @ 0x100f7c00 forced 0,1,3,4,5,7,9,10,11,2,6,8
long __stdcall CC2::XObjHandler6::IObjFileForFile2(unsigned short *name, unsigned short mode,
    unsigned long a, unsigned long b, unsigned __int64 token, FileKind kind, IObjFile2 **file,
    unsigned long *flags)
{
    long result = IObjFileForFile(name, mode, a, b, token, kind, file);
    if (result)
        return result;
    CC2 *owner = (CC2 *)((char *)this - offsetof(CC2, handler));
    if (owner->module->options & 0x4000)
        *flags |= 1;
    else
        *flags &= ~1;
    if (owner->module->highFlags & 1)
        *flags |= 2;
    else
        *flags &= ~2;
    if (owner->module->flags & 0x20000)
        *flags |= 4;
    else
        *flags &= ~4;
    return 0;
}
